#include "game.h"

/* @draft 0x00581CC0 ff7 func_00581CC0 */
void func_00581CC0(void)
{
    int local_E4o;
    int local_E0n[50];
    S_00428FFC_mC *local_18e;
    int local_14p[3];
    S_006891F6_10 *local_8g;
    S_00428FFC_mC *local_4i;

    if (D_0099F688 && !D_00BA2B08) {
        local_E4o = 12;
        local_4i = (S_00428FFC_mC *)D_008A7418;
        local_18e = D_0099F688->f4C;
        local_8g = (S_006891F6_10 *)(int)local_14p;
        func_006891D0(local_8g);
        local_8g->f00 = 0;
        local_8g->f08 = func_005DFEA7("magic/queig", (S_00428FFC_mC *)(int)local_E0n);
        func_006891F6((S_00428FFC_mC *)local_E4o, local_4i, local_8g, (int *)&D_00BA2B08, local_18e);
        func_0073F54D(D_008A6380);
    }
}

/* @draft 0x00581D61 ff7 func_00581D61 */
void func_00581D61(int arg0, int arg1)
{
    func_00581D76(arg0, arg1);
}

/* @draft 0x00581D76 ff7 func_00581D76 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00581D76(int arg0, int arg1)
{
    memset(D_00BA2800, 0, 776);
    D_00BF8110 = (int *)(func_005BEBC0((int)func_005D3571) * 32 + (int)&D_00BECDC8[0].f00);
    D_00C10118 = (S_0044246C_m50 *)func_00666D07();
    func_00581CC0();
    func_005BEBC0((int)func_00581DCD);
    D_00BA27F8 = arg0;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00581DCD ff7 func_00581DCD */
void func_00581DCD(void)
{
    S_00581DCD_m14 *local_14i;
    int local_10d;
    int local_Cf;
    P_00A21A58 *local_8f;
    int local_4i;

    local_4i = 0;
    for (local_Cf = 0; local_4i < 10; local_4i++) {
        if (D_00BA27F8 & 1 << local_4i) {
            local_Cf++;
            if (local_Cf == 1) {
                local_10d = local_4i;
            }
        }
    }
    local_14i = (S_00581DCD_m14 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_14i->f00 = 0xffff;
    local_8f = func_00660AC0(0);
    local_8f->f00 = (int)D_008A6388;
    local_8f->f04 = (int)D_008A7110;
    if (local_Cf == 1) {
        local_14i = (S_00581DCD_m14 *)(func_005BEBC0((int)func_00584BBF) * 32 + (int)&D_00BECDC8[0].f00);
        local_14i->f0C = 0;
        func_005D2D70(local_10d, D_00BD2828[local_10d].f2B, (P_00BADF18 *)((int)local_14i + 4));
        local_14i->f06 = 0;
        local_14i->f12 = D_00BD2828[local_10d].f12 + 512;
        if (local_14i->f12 > 0x76c) {
            local_14i->f12 = 0x76c;
        }
        local_8f->f14 = 11;
        local_8f->f18 = (P_00824EA0 *)8;
        func_005BFF63(32, func_005C00A2(D_00BA27F8), 88);
    } else {
        local_14i = (S_00581DCD_m14 *)(func_005BEBC0((int)func_005825C7) * 32 + (int)&D_00BECDC8[0].f00);
        local_14i->f1C = 0;
        local_14i->f0C = 0;
        func_005BFE39(D_00BA27F8, (S_005BFE39_C *)((int)local_14i + 4));
        local_14i->f12 = 0x800;
        local_8f->f14 = 11;
        local_8f->f18 = (P_00824EA0 *)16;
        func_005BFF63(33, func_005C00A2(D_00BA27F8), 0);
    }
    func_00581FB2(local_8f);
    func_00582580((int)D_008A6E08);
}

/* WHAT IT DOES: Draws a model file: its two kinds of faces, one after the other.
 * HOW: The faces stand after the points: their offset is the length word of the point table,
 *      plus 4. Each kind is drawn by its own function, which returns where the next one starts.
 * Entry: the drawing record: f00 the point table, f04 the second table.
 * Exit: nothing; f24 of the record is cleared. */
/* @implements 0x00581FB2 ff7 func_00581FB2 */
void func_00581FB2(P_00A21A58 *arg0)
{
    P_00824EA0 *local_8a;
    S_005822A8_m4 *local_4i;

    local_8a = (P_00824EA0 *)arg0->f04;
    local_4i = (S_005822A8_m4 *)(4 + arg0->f00 + *(int *)arg0->f00);
    arg0->f24 = 0;
    local_4i = func_00582010(arg0, local_8a, (int *)local_4i);
    local_4i = func_005822A8(arg0, local_8a, (int *)local_4i);
}

/* @draft 0x00582010 ff7 func_00582010 */
S_005822A8_m4 *func_00582010(P_00A21A58 *arg0, P_00824EA0 *arg1, int *arg2)
{
    int local_2C;
    P_00824EA0 *local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    int local_18b;
    S_00582010_m14 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    S_005822A8_m4 *local_4i;

    local_2C = *arg2 & 0xffff;
    local_1Ch = arg0->f24;
    local_28h = arg0->f18;
    local_4i = (S_005822A8_m4 *)((int)arg2 + 4);
    local_24f = 0x2ebae40 / arg0->f14;
    for (local_18b = 0; local_18b < local_2C; local_18b++) {
        local_14p = (S_00582010_m14 *)((int)arg1 + local_4i->f00);
        local_8h = local_14p->f00;
        local_Cj = local_14p->f02;
        local_10a = local_14p->f04;
        local_14p = (S_00582010_m14 *)((int)arg1 + local_4i->f02);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_14p = (S_00582010_m14 *)((int)arg1 + local_4i->f04);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_8h /= 3;
        local_Cj /= 3;
        local_10a /= 3;
        D_00BA1EF8[local_1Ch].f00 = local_8h;
        D_00BA1EF8[local_1Ch].f02 = local_Cj;
        D_00BA1EF8[local_1Ch].f04 = local_10a;
        local_Cj = local_Cj * local_Cj / local_24f;
        D_00BA1EF8[local_1Ch].f06 = local_Cj;
        D_00BA1EF8[local_1Ch].f0E = 0;
        D_00BA1EF8[local_1Ch].f0C = 0;
        D_00BA1EF8[local_1Ch].f0A = 0;
        D_00BA1EF8[local_1Ch].f08 = 0;
        local_20g = rand();
        if (local_20g & 0x800) {
            D_00BA1EF8[local_1Ch].f10 = (local_20g & 7) * 16;
        } else {
            D_00BA1EF8[local_1Ch].f10 = -((local_20g & 7) * 16);
        }
        D_00BA1EF8[local_1Ch].f12 = 0;
        if (local_20g & 0x204080) {
            D_00BA1EF8[local_1Ch].f14 = (local_20g >> 3 & 7) * 16;
        } else {
            D_00BA1EF8[local_1Ch].f14 = -((local_20g >> 3 & 7) * 16);
        }
        D_00BA1EF8[local_1Ch].f16 = (local_Cj + (int)local_28h) * ((local_20g & 1) + 3);
        local_1Ch++;
        local_4i += 2;
    }
    arg0->f24 = local_1Ch;
    return local_4i;
}

/* @draft 0x005822A8 ff7 func_005822A8 */
S_005822A8_m4 *func_005822A8(P_00A21A58 *arg0, P_00824EA0 *arg1, int *arg2)
{
    int local_2C;
    P_00824EA0 *local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    int local_18b;
    S_005822A8_m14 *local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    S_005822A8_m4 *local_4i;

    local_2C = *arg2 & 0xffff;
    local_1Ch = arg0->f24;
    local_28h = arg0->f18;
    local_4i = (S_005822A8_m4 *)((int)arg2 + 4);
    local_24f = (int)D_00A12BC4 / arg0->f14;
    for (local_18b = 0; local_18b < local_2C; local_18b++) {
        local_14p = (S_005822A8_m14 *)((int)arg1 + local_4i->f00);
        local_8h = local_14p->f00;
        local_Cj = local_14p->f02;
        local_10a = local_14p->f04;
        local_14p = (S_005822A8_m14 *)((int)arg1 + local_4i->f02);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_14p = (S_005822A8_m14 *)((int)arg1 + local_4i->f04);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_14p = (S_005822A8_m14 *)((int)arg1 + local_4i->f06);
        local_8h += local_14p->f00;
        local_Cj += local_14p->f02;
        local_10a += local_14p->f04;
        local_8h /= 4;
        local_Cj /= 4;
        local_10a /= 4;
        D_00BA1EF8[local_1Ch].f00 = local_8h;
        D_00BA1EF8[local_1Ch].f02 = local_Cj;
        D_00BA1EF8[local_1Ch].f04 = local_10a;
        local_Cj = local_Cj * local_Cj / local_24f;
        D_00BA1EF8[local_1Ch].f06 = local_Cj;
        D_00BA1EF8[local_1Ch].f0E = 0;
        D_00BA1EF8[local_1Ch].f0C = 0;
        D_00BA1EF8[local_1Ch].f0A = 0;
        D_00BA1EF8[local_1Ch].f08 = 0;
        local_20g = rand();
        if (local_20g & 0x800) {
            D_00BA1EF8[local_1Ch].f10 = (local_20g & 7) * 16;
        } else {
            D_00BA1EF8[local_1Ch].f10 = -((local_20g & 7) * 16);
        }
        D_00BA1EF8[local_1Ch].f12 = 0;
        if (local_20g & 0x204080) {
            D_00BA1EF8[local_1Ch].f14 = (local_20g >> 3 & 7) * 16;
        } else {
            D_00BA1EF8[local_1Ch].f14 = -((local_20g >> 3 & 7) * 16);
        }
        D_00BA1EF8[local_1Ch].f16 = (local_Cj + (int)local_28h) * ((local_20g & 1) + 3);
        local_1Ch++;
        *(int *)&local_4i += 20;
    }
    arg0->f24 = local_1Ch;
    return local_4i;
}

/* @draft 0x00582580 ff7 func_00582580 */
void func_00582580(int arg0)
{
    int local_8a;
    int local_4i;

    local_8a = (int)D_008A638C;
    for (local_4i = 0; local_4i < 97; local_4i++) {
        ((Block8 *)local_8a)[local_4i] = ((Block8 *)arg0)[local_4i];
    }
}

/* @draft 0x005825C7 ff7 func_005825C7 */
void func_005825C7(void)
{
    S_005825C7_mC *local_Cb;
    S_005825C7_m8 *local_8;
    S_005825C7_m4 *local_4i;

    if (D_00DB2454) {
    } else {
        local_8 = (S_005825C7_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        switch (local_8->f0C) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            if (local_8->f02 < D_008A7D58[local_8->f0C]) {
                break;
            }
            local_4i = (S_005825C7_m4 *)(func_005BEBC0((int)func_005849CE) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i->f0C = 0;
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8 + 4);
            local_4i->f0E = 0;
            local_4i->f10 = D_008A7D70[local_8->f0C];
            local_4i->f12 = (local_8->f12 * D_008A7D88[local_8->f0C] >> 12 << 12) / 0x9c4;
            local_4i->f14 = local_8->f0C & 3;
            local_4i->f18 = local_4i->f12 / 7;
            local_8->f0C++;
            break;
        default:
            local_8->f00 = 0xffff;
        }
        switch (local_8->f1C) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            if (local_8->f02 < D_008A7DA0[local_8->f1C]) {
            } else {
                local_4i = (S_005825C7_m4 *)(func_005BEBC0((int)func_005847FB) * 32 + (int)&D_00BECDC8[0].f00);
                local_4i->f04 = local_8->f04 + D_008A7DB0[local_8->f1C];
                local_4i->f06 = 0;
                local_4i->f08 = local_8->f08 + D_008A7DC0[local_8->f1C];
                local_8->f1C++;
            }
        }
        if (local_8->f02 == 12) {
            local_4i = (S_005825C7_m4 *)(func_005BEBC0((int)func_00582AB1) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8 + 4);
            local_4i->f12 = 0;
            local_4i->f14 = local_8->f12 / 12;
            local_4i->f16 = 0;
            local_4i->f18 = 0x400;
            func_00582A29((S_00582A29_8 *)D_008A6E08, (S_00582A29_C *)D_008A7110, (S_00582A29_10 *)D_00BA2800);
            local_Cb = (S_005825C7_mC *)(func_005BEBC0((int)func_00582894) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_Cb + 4) = *(Block8 *)((char *)local_8 + 4);
            local_Cb->f12 = local_4i->f14;
            local_Cb->f14 = local_4i->f14 + (local_4i->f14 >> 1);
        }
        local_8->f02++;
    }
}

/* @draft 0x00582894 ff7 func_00582894 */
void func_00582894(void)
{
    s16 local_50j[2];
    s16 local_4Cj;
    S_00582894_m48 *local_48h;
    int unused_44a[2];
    int local_3C;
    int local_38c;
    int local_34e[4];
    int local_24c[2];
    int local_1Cc[2];
    S_005D1B14_8 *local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_48h = (S_00582894_m48 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_50j[0] = 0;
    local_50j[1] = 0;
    local_4Cj = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_50j, (S_00663133_8 *)(int)local_34e);
    *(int *)((char *)local_24c + 2) = local_48h->f04;
    *(int *)((char *)local_24c + 6) = local_48h->f06;
    *(int *)((char *)local_1Cc + 2) = local_48h->f08;
    local_38c = local_48h->f12 * 0x800 / 0x5aa;
    local_3C = 0x1000 - local_48h->f02 * 341;
    local_10n = local_38c;
    local_Cj = local_3C;
    local_8h = local_38c;
    func_00662E50((S_005D2B8F_C *)(int)local_34e, (P_00A97BB4 *)(int)&local_10n);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34e, (S_00660E0B_8 *)(int)local_34e);
    func_00663133((S_00663133_8 *)(int)local_34e);
    func_006631C7((S_00660E0B_8 *)(int)local_34e);
    local_14a = (S_005D1B14_8 *)func_00660AC0(0);
    local_14a->f00 = func_00688905(4, D_00BA2B08);
    local_14a->f04 = 8;
    local_14a->f08 = 0;
    local_14a->f0A = 128;
    local_14a->f0C = 32;
    local_14a->f0E = 0;
    D_00C10118 = func_005D1B14(local_14a, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_48h->f02 >= 12) {
        local_48h->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_48h->f12 += local_48h->f14;
        local_48h->f02++;
    }
}

/* @draft 0x00582A29 ff7 func_00582A29 */
void func_00582A29(S_00582A29_8 *arg0, S_00582A29_C *arg1, S_00582A29_10 *arg2)
{
    int local_4i;

    for (local_4i = 0; local_4i < 97; local_4i++) {
        arg2[local_4i].f00 = arg1[local_4i].f00 - arg0[local_4i].f00;
        arg2[local_4i].f02 = arg1[local_4i].f02 - arg0[local_4i].f02;
        arg2[local_4i].f04 = arg1[local_4i].f04 - arg0[local_4i].f04;
    }
}

/* @draft 0x00582AB1 ff7 func_00582AB1 */
void func_00582AB1(void)
{
    s16 local_54i[2];
    s16 local_50j;
    S_00582AB1_m4C *local_4Cj;
    S_00582AB1_m48 *local_48h;
    int local_44e;
    int local_40g;
    S_00583964_8 *local_3Cg;
    int local_38d;
    int local_34b[4];
    int local_24c[2];
    int local_1Cc[2];
    S_00584D84_m14 *local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_4Cj = (S_00582AB1_m4C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_38d = (local_4Cj->f12 << 12) / 0x5aa;
    if (local_4Cj->f02 < 12) {
        local_40g = 16;
    } else if (local_4Cj->f02 < 16) {
        local_40g = local_38d - local_38d / 4 * (16 - local_4Cj->f02);
    } else {
        local_40g = local_38d;
    }
    if (local_4Cj->f02 < 26) {
        local_50j = 0;
        local_54i[1] = local_50j;
        local_54i[0] = local_54i[1];
        func_0066239E((P_00B3F1F0 *)(int)local_54i, (S_00663133_8 *)(int)local_34b);
        *(int *)((char *)local_24c + 2) = local_4Cj->f04;
        *(int *)((char *)local_24c + 6) = local_4Cj->f06;
        *(int *)((char *)local_1Cc + 2) = local_4Cj->f08;
        local_10n = local_38d;
        local_Cj = local_40g;
        local_8h = local_38d;
        func_00662E50((S_005D2B8F_C *)(int)local_34b, (P_00A97BB4 *)(int)&local_10n);
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34b, (S_00660E0B_8 *)(int)local_34b);
        func_00663133((S_00663133_8 *)(int)local_34b);
        func_006631C7((S_00660E0B_8 *)(int)local_34b);
        func_00666D40();
        local_14a = (S_00584D84_m14 *)func_00660AC0(0);
        local_14a->f00 = (int *)D_008A6388;
        local_14a->f04 = 0;
        local_14a->f08 = 0;
        local_14a->f0A = 128;
        local_14a->f0C = 0;
        local_14a->f0E = 0;
        func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(8, D_00BA2B08));
        func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(9, D_00BA2B08));
        func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(10, D_00BA2B08));
        func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(11, D_00BA2B08));
        D_00C10118 = func_00583037(local_14a, D_00BD27D8 + 112, 12, (int)D_00C10118);
    } else {
        local_3Cg = (S_00583964_8 *)func_00660AC0(0);
        local_3Cg->f00 = (int *)D_008A6388;
        local_3Cg->f04 = D_00BD27D8 + 112;
        local_3Cg->f08 = 12;
        local_3Cg->f0C = (S_00583964_m14 *)D_00C10118;
        local_3Cg->f28 = 3;
        *(Block30 *)((char *)local_3Cg + 44) = *(Block30 *)D_00BEE1E0;
        local_3Cg->f8E = local_38d;
        local_3Cg->f8A = local_38d;
        local_3Cg->f86 = local_38d;
        *(Block8 *)((char *)local_3Cg + 166) = *(Block8 *)((char *)local_4Cj + 4);
        func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(8, D_00BA2B08));
        func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(9, D_00BA2B08));
        func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(10, D_00BA2B08));
        func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(11, D_00BA2B08));
        D_00C10118 = func_005838EC(local_3Cg, local_4Cj->f02 - 26);
    }
    if (local_4Cj->f02 >= 45) {
        local_4Cj->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_4Cj->f02 == 26) {
            for (local_38d = 0; local_38d < 10; local_38d++) {
                if (D_00BA27F8 & 1 << local_38d) {
                    func_005C00C8(local_38d);
                }
            }
        }
        if (local_4Cj->f02 < 12) {
            local_4Cj->f12 += local_4Cj->f14;
            local_44e = rand() % 4;
            local_38d = local_4Cj->f12 >> 1;
            for (local_40g = 0; local_40g < 4; local_40g++) {
                local_48h = (S_00582AB1_m48 *)(func_005BEBC0((int)func_005846B4) * 32 + (int)&D_00BECDC8[0].f00);
                local_48h->f04 = local_4Cj->f04 + rand() % (local_38d * 2) - local_38d;
                local_48h->f06 = local_4Cj->f06 - rand() % (local_38d >> 3);
                local_48h->f08 = local_4Cj->f08 + rand() % (local_38d * 2) - local_38d;
                local_48h->f12 = (local_44e + local_40g & 3) * 32;
                local_48h->f14 = rand() % 4 * 0x555 + 0x800;
                local_48h->f16 = local_48h->f12 + local_4Cj->f02 * 2 + (-384);
                local_48h->f18 = rand() % 12 + local_4Cj->f02 + 12;
                local_48h->f12 += 128;
            }
        } else if (local_4Cj->f02 >= 15 && local_4Cj->f02 < 20) {
            func_00582580((int)D_008A6E08);
            func_00583843((S_00583843_8 *)D_008A638C, (S_00583843_C *)D_00BA2800, 97, local_4Cj->f16);
            local_4Cj->f16 += local_4Cj->f18;
            if (local_4Cj->f16 > 0x1000) {
                local_4Cj->f16 = 0x1000;
            }
        }
        local_4Cj->f02++;
    }
}

/* @draft 0x00583037 ff7 func_00583037 */
S_0044246C_m50 *func_00583037(S_00584D84_m14 *arg0, int arg1, int arg2, int arg3)
{
    int local_4Cl;
    S_00583037_m48 *local_48j;
    int unused_44c;
    S_00583037_m40 *local_40i;
    int local_3Ci;
    S_00583037_m38 *local_38f;
    S_00583037_m34 *local_34;
    int local_30e;
    int local_2Ch;
    S_00583037_m28 *local_28b;
    int local_24c[2];
    int local_1Cc;
    P_00A488B4 *local_18a;
    int local_14n;
    s16 local_10o;
    P_00A488B4 *local_Ck;
    int unused_8l;
    P_00A9D7E0 *local_4i;

    local_14n = (int)arg0->f00 + 4;
    local_38f = (S_00583037_m38 *)(local_14n + *arg0->f00);
    local_40i = (S_00583037_m40 *)func_00666D07();
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 2;
    local_10o = local_38f->f00 & 0x19f | arg0->f0C;
    *(int *)&local_38f += 2;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + *(s16 *)((char *)local_38f + 16));
        local_Ck = (P_00A488B4 *)(local_14n + *(s16 *)((char *)local_38f + 18));
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f14);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch > 0) {
                local_40i->f00 = 0x7000000;
                func_0066752E((int *)(int)&local_4Cl);
                local_40i->f0C = local_38f->f08;
                local_40i->f14 = local_38f->f0C;
                local_40i->f1C = *(s16 *)((char *)local_38f + 14);
                local_40i->f16 = local_10o;
                if (arg0->f04 & 0x80) {
                    local_24c[0] = local_38f->f06 & 0xff;
                    local_24c[0] = local_24c[0] << 16 | 0x24000000 | local_24c[0] * 256 | local_24c[0];
                    if (arg0->f0A) {
                        func_0066BCF7((S_0066BCF7_8 *)(int)local_24c, arg0->f0A, (P_00A76A28 *)((int)local_40i + 4));
                        *(u8 *)((char *)local_40i + 7) = 36;
                    } else {
                        local_40i->f04 = local_24c[0];
                    }
                } else {
                    local_40i->f04 = local_24c[0] << 16 | 0x24000000 | local_24c[0] * 256 | local_24c[0];
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_40i + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_40i);
            }
        }
        *(int *)&local_38f += 16;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_48j = (S_00583037_m48 *)local_40i;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f18);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_38f->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_4Cl);
                local_48j->f00 = 0x9000000;
                local_48j->f0C = local_38f->f08;
                local_48j->f14 = local_38f->f0C;
                local_48j->f1C = *(s16 *)((char *)local_38f + 14);
                local_48j->f24 = local_38f->f10;
                local_48j->f16 = local_10o;
                if (arg0->f04 & 0x80) {
                    local_24c[0] = *(s16 *)((char *)local_38f + 18) & 0xff;
                    local_24c[0] = local_24c[0] << 16 | 0x2c000000 | local_24c[0] * 256 | local_24c[0];
                    if (arg0->f0A) {
                        func_0066BCF7((S_0066BCF7_8 *)(int)local_24c, arg0->f0A, (P_00A76A28 *)((int)local_48j + 4));
                        *(u8 *)((char *)local_48j + 7) = 44;
                    } else {
                        local_48j->f04 = local_24c[0];
                    }
                } else {
                    local_24c[0] = arg0->f0A & 0xff;
                    local_48j->f04 = local_24c[0] << 16 | 0x2c000000 | local_24c[0] * 256 | local_24c[0];
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_48j + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_48j);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_28b = (S_00583037_m28 *)local_48j;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f14);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f16);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f18);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch >= 0) {
                local_28b->f00 = 0x6000000;
                func_0066752E((int *)(int)&local_4Cl);
                if (arg0->f0A) {
                    func_0066BDE1((S_0066BCF7_8 *)((int)local_38f + 8), (S_0066BCF7_8 *)((int)local_38f + 12), (S_0066BCF7_8 *)((int)local_38f + 16), arg0->f0A, (P_00A76A28 *)((int)local_28b + 4), (P_00A76A28 *)((int)local_28b + 12), (P_00A76A28 *)((int)local_28b + 20));
                } else {
                    local_28b->f04 = local_38f->f08;
                    local_28b->f0C = local_38f->f0C;
                    local_28b->f14 = local_38f->f10;
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_28b + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_28b);
            }
        }
        *(int *)&local_38f += 20;
    }
    local_1Cc = local_38f->f00;
    *(int *)&local_38f += 4;
    local_34 = (S_00583037_m34 *)local_28b;
    local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f00);
    local_Ck = (P_00A488B4 *)(local_14n + local_38f->f02);
    local_18a = (P_00A488B4 *)(local_14n + local_38f->f04);
    for (local_3Ci = 0; local_3Ci < local_1Cc; local_3Ci++) {
        func_0066749B(local_4i, local_Ck, local_18a);
        func_006674CD();
        local_4i = (P_00A9D7E0 *)(local_14n + local_38f->f18);
        local_Ck = (P_00A488B4 *)(local_14n + local_38f->f1A);
        local_18a = (P_00A488B4 *)(local_14n + local_38f->f1C);
        func_0066750E((int *)(int)&local_30e);
        if (!(local_30e & 0x60000)) {
            if (arg0->f04 & 0x20) {
                local_2Ch = 1;
            } else {
                func_00667540((int *)(int)&local_2Ch);
            }
            if (local_2Ch >= 0) {
                func_006674EE((S_006670D7_8 *)(local_14n + local_38f->f06));
                func_006674FB();
                func_0066752E((int *)(int)&local_4Cl);
                local_34->f00 = 0x8000000;
                if (arg0->f0A) {
                    func_0066BDE1((S_0066BCF7_8 *)((int)local_38f + 8), (S_0066BCF7_8 *)((int)local_38f + 12), (S_0066BCF7_8 *)((int)local_38f + 16), arg0->f0A, (P_00A76A28 *)((int)local_34 + 4), (P_00A76A28 *)((int)local_34 + 12), (P_00A76A28 *)((int)local_34 + 20));
                    func_0066BCF7((S_0066BCF7_8 *)((int)local_38f + 20), arg0->f0A, (P_00A76A28 *)((int)local_34 + 28));
                } else {
                    local_34->f04 = local_38f->f08;
                    local_34->f0C = local_38f->f0C;
                    local_34->f14 = local_38f->f10;
                    local_34->f1C = *(int *)((char *)local_38f + 20);
                }
                if (arg0->f04 & 8) {
                    *(u8 *)((char *)local_34 + 7) |= 2;
                }
                func_00669EEE((S_00669EEE_m64 *)local_34);
            }
        }
        *(int *)&local_38f += 24;
    }
    return (S_0044246C_m50 *)local_34;
}

/* @draft 0x00583843 ff7 func_00583843 */
void func_00583843(S_00583843_8 *arg0, S_00583843_C *arg1, int arg2, int arg3)
{
    int local_4i;

    for (local_4i = 0; local_4i < arg2; local_4i++) {
        arg0[local_4i].f00 += arg1[local_4i].f00 * arg3 >> 12;
        arg0[local_4i].f02 += arg1[local_4i].f02 * arg3 >> 12;
        arg0[local_4i].f04 += arg1[local_4i].f04 * arg3 >> 12;
    }
}

/* @draft 0x005838EC ff7 func_005838EC */
S_0044246C_m50 *func_005838EC(S_00583964_8 *arg0, int arg1)
{
    int local_8a;
    int *local_4i;

    local_8a = (int)arg0->f00 + 4;
    local_4i = (int *)(local_8a + *arg0->f00);
    arg0->f10 = *local_4i & ~0xffff;
    arg0->f24 = 0;
    local_4i = func_00583964(arg0, local_8a, local_4i, arg1);
    local_4i = func_00584124(arg0, local_8a, local_4i, arg1);
    return (S_0044246C_m50 *)arg0->f0C;
}

/* @draft 0x00583964 ff7 func_00583964 */
int *func_00583964(S_00583964_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_28k;
    int local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    S_00583964_m14 *local_14c;
    int local_10a;
    S_00583964_mC *local_Ci;
    int local_8h;
    int local_4i;

    local_28k = *arg2 & 0xffff;
    local_20f = arg0->f24;
    local_24i = 0;
    local_8h = 14 - arg0->f08;
    local_4i = 0x24808080;
    local_18e = arg0->f86;
    local_10a = arg0->f28;
    local_Ci = (S_00583964_mC *)((int)arg2 + 4);
    local_14c = (S_00583964_m14 *)func_00666D07();
    for (local_1Cg = 0; local_1Cg < local_28k; local_1Cg++, local_20f++, local_Ci++) {
        if (D_00BA1EF8[local_20f].f0E >= local_10a && (local_24i = (D_00BA1EF8[local_20f].f0E - local_10a) * 0xa0a0a) > (int)D_00808080) {
            continue;
        }
        *(Block8 *)((char *)arg0 + 206) = *(Block8 *)((char *)D_00BA1EF8 + local_20f * 24);
        *(Block8 *)((char *)arg0 + 174) = *(Block8 *)((char *)arg1 + local_Ci->f00);
        arg0->fAE -= arg0->fCE;
        arg0->fB0 -= arg0->fD0;
        arg0->fB2 -= arg0->fD2;
        *(Block8 *)((char *)arg0 + 182) = *(Block8 *)((char *)arg1 + local_Ci->f02);
        arg0->fB6 -= arg0->fCE;
        arg0->fB8 -= arg0->fD0;
        arg0->fBA -= arg0->fD2;
        *(Block8 *)((char *)arg0 + 190) = *(Block8 *)((char *)arg1 + local_Ci->f04);
        arg0->fBE -= arg0->fCE;
        arg0->fC0 -= arg0->fD0;
        arg0->fC2 -= arg0->fD2;
        arg0->f5C = (arg0->fCE * local_18e >> 12) + arg0->fA6;
        arg0->f60 = (arg0->fD0 * local_18e >> 12) + arg0->fA8;
        arg0->f64 = (arg0->fD2 * local_18e >> 12) + arg0->fAA;
        if (D_00BA1EF8[local_20f].f06 < arg3) {
            arg0->f60 += D_00BA1EF8[local_20f].f12;
            if (!D_00DB2454) {
                D_00BA1EF8[local_20f].f08 += D_00BA1EF8[local_20f].f10;
                D_00BA1EF8[local_20f].f0C += D_00BA1EF8[local_20f].f14;
                D_00BA1EF8[local_20f].f12 += D_00BA1EF8[local_20f].f16;
                D_00BA1EF8[local_20f].f0E++;
            }
        }
        func_00583E53((S_00583E53_8 *)(local_20f * 24 + (int)&D_00BA1EF8[0].f08), (S_00583E53_C *)((int)arg0 + 74), (S_00583E53_10 *)((int)arg0 + 134));
        func_00661945((S_005D2B8F_C *)((int)arg0 + 44), (char *)((int)arg0 + 74), (S_00660E0B_8 *)((int)arg0 + 74));
        func_00663133((S_00663133_8 *)((int)arg0 + 74));
        func_006631C7((S_00660E0B_8 *)((int)arg0 + 74));
        func_00666D40();
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 174), (P_00A488B4 *)((int)arg0 + 182), (P_00A488B4 *)((int)arg0 + 190));
        func_006674CD();
        local_14c->f00 = local_14c->f00 & 0xffffff | 0x7000000;
        *(u8 *)((char *)local_14c + 7) = 36;
        if (D_00BA1EF8[local_20f].f0E < local_10a) {
            local_14c->f04 = local_4i;
        } else {
            local_14c->f04 = local_4i - local_24i | 0x26000000;
        }
        local_14c->f14 = local_Ci->f0C | arg0->f10;
        local_14c->f0C = local_Ci->f08;
        local_14c->f1C = local_Ci->f0E;
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_0066752E((int *)((int)arg0 + 28));
            func_00669EEE((S_00669EEE_m64 *)local_14c);
        }
    }
    arg0->f24 = local_20f;
    arg0->f0C = local_14c;
    return (int *)local_Ci;
}

/* @draft 0x00583E53 ff7 func_00583E53 */
void func_00583E53(S_00583E53_8 *arg0, S_00583E53_C *arg1, S_00583E53_10 *arg2)
{
    int local_24k;
    int local_20i;
    int local_1Cj;
    int local_18e;
    int local_14b;
    int local_10;
    int local_Ci;
    int local_8h;
    int local_4i;

    local_4i = func_00584099(arg0->f00);
    local_Ci = func_00584099(arg0->f02);
    local_14b = func_00584099(arg0->f04);
    local_8h = func_0058400B(arg0->f00);
    local_10 = -func_0058400B(arg0->f02);
    local_18e = func_0058400B(arg0->f04);
    local_1Cj = arg2->f00;
    local_20i = arg2->f04;
    local_24k = arg2->f08;
    arg1->f00 = (local_14b * local_Ci >> 12) * local_1Cj >> 12;
    arg1->f06 = ((local_18e * local_4i >> 12) - ((local_14b * local_10 >> 12) * local_8h >> 12)) * local_1Cj >> 12;
    arg1->f0C = ((local_18e * local_8h >> 12) + ((local_14b * local_10 >> 12) * local_4i >> 12)) * local_1Cj >> 12;
    arg1->f02 = (-local_18e * local_Ci >> 12) * local_20i >> 12;
    arg1->f08 = ((local_14b * local_4i >> 12) + ((local_18e * local_10 >> 12) * local_8h >> 12)) * local_20i >> 12;
    arg1->f0E = ((local_14b * local_8h >> 12) - ((local_18e * local_10 >> 12) * local_4i >> 12)) * local_20i >> 12;
    arg1->f04 = -local_10 * local_24k >> 12;
    arg1->f0A = (-local_Ci * local_8h >> 12) * local_24k >> 12;
    arg1->f10 = (local_Ci * local_4i >> 12) * local_24k >> 12;
}

/* @draft 0x0058400B ff7 func_0058400B */
int func_0058400B(int arg0)
{
    arg0 &= 0xfff;
    return arg0 < 0x800 ? (s16)(arg0 < 0x400 ? D_008A7508[arg0] : D_008A7508[0x800 - arg0]) : arg0 < 0xc00 ? -D_008A6508[arg0] : -D_008A7508[0x1000 - arg0];
}

/* @draft 0x00584099 ff7 func_00584099 */
int func_00584099(int arg0)
{
    arg0 &= 0xfff;
    return arg0 < 0x800 ? arg0 < 0x400 ? D_008A7508[0x400 - arg0] : -D_008A6D08[arg0] : arg0 < 0xc00 ? -D_008A7508[0xc00 - arg0] : D_008A5D08[arg0];
}

/* @draft 0x00584124 ff7 func_00584124 */
int *func_00584124(S_00583964_8 *arg0, int arg1, int *arg2, int arg3)
{
    int local_28k;
    int local_24i;
    int local_20f;
    int local_1Cg;
    int local_18e;
    S_00584124_m14 *local_14c;
    int local_10a;
    S_00584124_mC *local_Ci;
    int local_8h;
    int local_4i;

    local_28k = *arg2 & 0xffff;
    local_20f = arg0->f24;
    local_24i = 0;
    local_8h = 14 - arg0->f08;
    local_4i = 0x2c808080;
    local_18e = arg0->f86;
    local_10a = arg0->f28;
    local_Ci = (S_00584124_mC *)((int)arg2 + 4);
    local_14c = (S_00584124_m14 *)func_00666D07();
    for (local_1Cg = 0; local_1Cg < local_28k; local_1Cg++, local_20f++, local_Ci++) {
        if (D_00BA1EF8[local_20f].f0E >= local_10a && (local_24i = (D_00BA1EF8[local_20f].f0E - local_10a) * 0xa0a0a) > (int)D_00808080) {
            continue;
        }
        *(Block8 *)((char *)arg0 + 206) = *(Block8 *)((char *)D_00BA1EF8 + local_20f * 24);
        *(Block8 *)((char *)arg0 + 174) = *(Block8 *)((char *)arg1 + local_Ci->f00);
        arg0->fAE -= arg0->fCE;
        arg0->fB0 -= arg0->fD0;
        arg0->fB2 -= arg0->fD2;
        *(Block8 *)((char *)arg0 + 182) = *(Block8 *)((char *)arg1 + local_Ci->f02);
        arg0->fB6 -= arg0->fCE;
        arg0->fB8 -= arg0->fD0;
        arg0->fBA -= arg0->fD2;
        *(Block8 *)((char *)arg0 + 190) = *(Block8 *)((char *)arg1 + local_Ci->f04);
        arg0->fBE -= arg0->fCE;
        arg0->fC0 -= arg0->fD0;
        arg0->fC2 -= arg0->fD2;
        *(Block8 *)((char *)arg0 + 198) = *(Block8 *)((char *)arg1 + local_Ci->f06);
        arg0->fC6 -= arg0->fCE;
        arg0->fC8 -= arg0->fD0;
        arg0->fCA -= arg0->fD2;
        arg0->f5C = (arg0->fCE * local_18e >> 12) + arg0->fA6;
        arg0->f60 = (arg0->fD0 * local_18e >> 12) + arg0->fA8;
        arg0->f64 = (arg0->fD2 * local_18e >> 12) + arg0->fAA;
        if (D_00BA1EF8[local_20f].f06 < arg3) {
            arg0->f60 += D_00BA1EF8[local_20f].f12;
            if (!D_00DB2454) {
                D_00BA1EF8[local_20f].f08 += D_00BA1EF8[local_20f].f10;
                D_00BA1EF8[local_20f].f0C += D_00BA1EF8[local_20f].f14;
                D_00BA1EF8[local_20f].f12 += D_00BA1EF8[local_20f].f16;
                D_00BA1EF8[local_20f].f0E++;
            }
        }
        func_00583E53((S_00583E53_8 *)(local_20f * 24 + (int)&D_00BA1EF8[0].f08), (S_00583E53_C *)((int)arg0 + 74), (S_00583E53_10 *)((int)arg0 + 134));
        func_00661945((S_005D2B8F_C *)((int)arg0 + 44), (char *)((int)arg0 + 74), (S_00660E0B_8 *)((int)arg0 + 74));
        func_00663133((S_00663133_8 *)((int)arg0 + 74));
        func_006631C7((S_00660E0B_8 *)((int)arg0 + 74));
        func_00666D40();
        func_0066749B((P_00A9D7E0 *)((int)arg0 + 174), (P_00A488B4 *)((int)arg0 + 182), (P_00A488B4 *)((int)arg0 + 190));
        func_006674CD();
        local_14c->f00 = local_14c->f00 & 0xffffff | 0x9000000;
        *(u8 *)((char *)local_14c + 7) = 44;
        if (D_00BA1EF8[local_20f].f0E < local_10a) {
            local_14c->f04 = local_4i;
        } else {
            local_14c->f04 = local_4i - local_24i | 0x2e000000;
        }
        local_14c->f14 = local_Ci->f0C | arg0->f10;
        local_14c->f0C = local_Ci->f08;
        local_14c->f1C = local_Ci->f0E;
        local_14c->f24 = local_Ci->f10;
        func_00667540((int *)((int)arg0 + 20));
        if (arg0->f14 > 0) {
            func_006674EE((S_006670D7_8 *)((int)arg0 + 198));
            func_006674FB();
            func_0066752E((int *)((int)arg0 + 28));
            func_00669EEE((S_00669EEE_m64 *)local_14c);
        }
    }
    arg0->f24 = local_20f;
    arg0->f0C = (S_00583964_m14 *)local_14c;
    return (int *)local_Ci;
}

/* @draft 0x005846B4 ff7 func_005846B4 */
void func_005846B4(void)
{
    S_005846B4_m8 *local_8a;
    int local_4i;

    local_8a = (S_005846B4_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    D_008A7D14 = local_8a->f12;
    D_008A7D28 = local_8a->f14;
    D_008A7D30 = local_8a->f14;
    func_005D2A15((P_009E5084 *)((int)local_8a + 4), -(local_8a->f14 >> 4), (S_005D2B8F_C *)&D_008A7D28);
    func_00663133((S_00663133_8 *)&D_008A7D28);
    func_006631C7((S_00660E0B_8 *)&D_008A7D28);
    if (local_8a->f02 > 3) {
        local_4i = 0x2e808080;
        local_4i -= (local_8a->f02 - 4) * 0x202020;
        D_008A7D18 = local_4i;
    }
    D_008A7D20 = func_00688945(5, D_00BA2B08);
    D_00C10118 = func_005D2532((S_005D2532_8 *)D_008A7D10, D_00BD27D8 + 112, 12, D_00C10118);
    if (!D_00DB2454) {
        local_8a->f06 += local_8a->f16;
        local_8a->f16 += local_8a->f18;
        local_8a->f02++;
        if (local_8a->f02 > 7) {
            local_8a->f00 = 0xffff;
        }
    }
}

/* @draft 0x005847FB ff7 func_005847FB */
void func_005847FB(void)
{
    s16 local_74i[2];
    s16 local_70j;
    int local_6Cj;
    S_005847FB_m68 *local_68h;
    s16 local_64e[2];
    s16 local_60f;
    int unused_5C;
    s16 local_58c[2];
    s16 local_54d;
    s16 local_50a[2];
    s16 local_4C;
    S_005847FB_m48 *local_48o;
    s16 local_44[2];
    s16 local_40a;
    int local_3Ca[4];
    int local_2Cb[2];
    int local_24l[2];
    int local_1Cp;
    int local_18m[6];

    local_68h = (S_005847FB_m68 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_74i[0] = 0;
    local_74i[1] = 0;
    local_70j = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_74i, (S_00663133_8 *)(int)local_3Ca);
    *(int *)((char *)local_2Cb + 2) = local_68h->f04;
    *(int *)((char *)local_2Cb + 6) = local_68h->f06;
    *(int *)((char *)local_24l + 2) = local_68h->f08;
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_3Ca, (S_00660E0B_8 *)(int)local_3Ca);
    func_00663133((S_00663133_8 *)(int)local_3Ca);
    func_006631C7((S_00660E0B_8 *)(int)local_3Ca);
    func_00666D40();
    local_48o = (S_005847FB_m48 *)D_00C10118;
    local_44[0] = 0xf600;
    local_44[1] = 0;
    local_40a = 0xa00;
    local_50a[0] = 0xa00;
    local_50a[1] = 0;
    local_4C = 0xa00;
    local_58c[0] = 0xf600;
    local_58c[1] = 0;
    local_54d = 0xf600;
    local_64e[0] = 0xa00;
    local_64e[1] = 0;
    local_60f = 0xf600;
    local_1Cp = func_006677B9((P_00A2AB88 *)(int)local_44, (S_006672BF_C *)(int)local_50a, (S_006672BF_10 *)(int)local_58c, (S_006672BF_14 *)(int)local_64e, (int *)((int)local_48o + 8), (int *)((int)local_48o + 16), (int *)((int)local_48o + 24), (int *)((int)local_48o + 32), (int)local_18m, (int *)(int)&local_6Cj);
    local_48o->f00 = local_48o->f00 & 0xffffff | 0x9000000;
    *(u8 *)((char *)local_48o + 7) = 44;
    local_48o->f04 = 0x2e808080;
    local_48o->f16 = 45;
    local_48o->f0E = 0x7a88;
    local_48o->f0C = 0x8000;
    local_48o->f14 = 0x8080;
    local_48o->f1C = 0xff00;
    local_48o->f24 = 0xff80;
    func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(6, D_00BA2B08));
    func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(7, D_00BA2B08));
    func_00669EEE((S_00669EEE_m64 *)local_48o);
    D_00C10118 = (S_0044246C_m50 *)local_48o;
    local_68h->f00 = 0xffff;
}

/* @draft 0x005849CE ff7 func_005849CE */
void func_005849CE(void)
{
    s16 local_4Cm[2];
    s16 local_48g;
    S_005849CE_m44 *local_44h;
    int unused_40a[2];
    int local_38c;
    int local_34e[4];
    int local_24b[2];
    int local_1Cf[2];
    S_005D1B14_8 *local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_44h = (S_005849CE_m44 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_4Cm[0] = 0;
    local_4Cm[1] = local_44h->f0E + local_44h->f10;
    local_48g = 0;
    func_0066239E((P_00B3F1F0 *)(int)local_4Cm, (S_00663133_8 *)(int)local_34e);
    *(int *)((char *)local_24b + 2) = local_44h->f04;
    *(int *)((char *)local_24b + 6) = local_44h->f06;
    *(int *)((char *)local_1Cf + 2) = local_44h->f08;
    if (local_44h->f02 < 7) {
        local_38c = local_44h->f12 - local_44h->f18 * (7 - local_44h->f02);
    } else if (local_44h->f02 < 9) {
        local_38c = local_44h->f12;
    } else {
        local_38c = local_44h->f12 - local_44h->f18 * (local_44h->f02 - 9);
    }
    local_10n = local_38c;
    local_Cj = 0x1000;
    local_8h = local_44h->f12;
    func_00662E50((S_005D2B8F_C *)(int)local_34e, (P_00A97BB4 *)(int)&local_10n);
    func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34e, (S_00660E0B_8 *)(int)local_34e);
    func_00663133((S_00663133_8 *)(int)local_34e);
    func_006631C7((S_00660E0B_8 *)(int)local_34e);
    local_14a = (S_005D1B14_8 *)func_00660AC0(0);
    local_14a->f00 = func_00688905(D_008A7D48[local_44h->f14], D_00BA2B08);
    local_14a->f04 = 8;
    local_14a->f08 = 0;
    local_14a->f0A = 128;
    local_14a->f0C = 32;
    local_14a->f0E = 0;
    D_00C10118 = func_005D1B14(local_14a, D_00BD27D8 + 112, 12, D_00C10118);
    if (local_44h->f02 >= 16) {
        local_44h->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        local_44h->f0E -= 64;
        local_44h->f02++;
    }
}

/* @draft 0x00584BBF ff7 func_00584BBF */
void func_00584BBF(void)
{
    S_00584BBF_m8 *local_8a;
    S_00584BBF_m4 *local_4i;

    if (D_00DB2454) {
    } else {
        local_8a = (S_00584BBF_m8 *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
        switch (local_8a->f0C) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (local_8a->f02 < D_008A7DD0[local_8a->f0C]) {
                break;
            }
            local_4i = (S_00584BBF_m4 *)(func_005BEBC0((int)func_005849CE) * 32 + (int)&D_00BECDC8[0].f00);
            local_4i->f0C = 0;
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
            local_4i->f0E = 0;
            local_4i->f10 = D_008A7DE0[local_8a->f0C];
            local_4i->f12 = (local_8a->f12 * D_008A7DF0[local_8a->f0C] >> 12 << 12) / 0x9c4;
            local_4i->f14 = local_8a->f0C & 3;
            local_4i->f18 = local_4i->f12 / 7;
            local_8a->f0C++;
            break;
        default:
            local_8a->f00 = 0xffff;
        }
        if (local_8a->f02 == 8) {
            local_4i = (S_00584BBF_m4 *)(func_005BEBC0((int)func_00584D84) * 32 + (int)&D_00BECDC8[0].f00);
            *(Block8 *)((char *)local_4i + 4) = *(Block8 *)((char *)local_8a + 4);
            local_4i->f12 = 0;
            local_4i->f14 = local_8a->f12 / 12;
            local_4i->f16 = 0;
            local_4i->f18 = 0x400;
            func_00582A29((S_00582A29_8 *)D_008A6E08, (S_00582A29_C *)D_008A7110, (S_00582A29_10 *)D_00BA2800);
        }
        local_8a->f02++;
    }
}

/* @draft 0x00584D84 ff7 func_00584D84 */
void func_00584D84(void)
{
    s16 local_54i[2];
    s16 local_50j;
    S_00584D84_m4C *local_4Cj;
    S_00584D84_m48 *local_48h;
    int local_44e;
    int local_40g;
    S_00583964_8 *local_3Cg;
    int local_38d;
    int local_34b[4];
    int local_24c[2];
    int local_1Cc[2];
    S_00584D84_m14 *local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_4Cj = (S_00584D84_m4C *)(D_00BE3A68 * 32 + (int)&D_00BECDC8[0].f00);
    local_38d = (local_4Cj->f12 << 12) / 0x5aa;
    if (local_4Cj->f02 < 12) {
        local_40g = 16;
    } else if (local_4Cj->f02 < 16) {
        local_40g = local_38d - local_38d / 4 * (16 - local_4Cj->f02);
    } else {
        local_40g = local_38d;
    }
    if (local_4Cj->f02 < 24) {
        local_50j = 0;
        local_54i[1] = local_50j;
        local_54i[0] = local_54i[1];
        func_0066239E((P_00B3F1F0 *)(int)local_54i, (S_00663133_8 *)(int)local_34b);
        *(int *)((char *)local_24c + 2) = local_4Cj->f04;
        *(int *)((char *)local_24c + 6) = local_4Cj->f06;
        *(int *)((char *)local_1Cc + 2) = local_4Cj->f08;
        local_10n = local_38d;
        local_Cj = local_40g;
        local_8h = local_38d;
        func_00662E50((S_005D2B8F_C *)(int)local_34b, (P_00A97BB4 *)(int)&local_10n);
        func_00661945((S_005D2B8F_C *)D_00BEE1E0, (char *)(int)local_34b, (S_00660E0B_8 *)(int)local_34b);
        func_00663133((S_00663133_8 *)(int)local_34b);
        func_006631C7((S_00660E0B_8 *)(int)local_34b);
        func_00666D40();
        local_14a = (S_00584D84_m14 *)func_00660AC0(0);
        local_14a->f00 = (int *)D_008A6388;
        local_14a->f04 = 0;
        local_14a->f08 = 0;
        local_14a->f0A = 128;
        local_14a->f0C = 0;
        local_14a->f0E = 0;
        func_00666D6A(9, 4, (S_00428FFC_mC *)func_00688945(8, D_00BA2B08));
        func_00666D6A(9, 1, (S_00428FFC_mC *)func_00688945(9, D_00BA2B08));
        func_00666D6A(11, 4, (S_00428FFC_mC *)func_00688945(10, D_00BA2B08));
        func_00666D6A(11, 1, (S_00428FFC_mC *)func_00688945(11, D_00BA2B08));
        D_00C10118 = func_00583037(local_14a, D_00BD27D8 + 112, 12, (int)D_00C10118);
    } else {
        local_3Cg = (S_00583964_8 *)func_00660AC0(0);
        local_3Cg->f00 = (int *)D_008A6388;
        local_3Cg->f04 = D_00BD27D8 + 112;
        local_3Cg->f08 = 12;
        local_3Cg->f0C = (S_00583964_m14 *)D_00C10118;
        local_3Cg->f28 = 3;
        *(Block30 *)((char *)local_3Cg + 44) = *(Block30 *)D_00BEE1E0;
        local_3Cg->f8E = local_38d;
        local_3Cg->f8A = local_38d;
        local_3Cg->f86 = local_38d;
        *(Block8 *)((char *)local_3Cg + 166) = *(Block8 *)((char *)local_4Cj + 4);
        D_00C10118 = func_005838EC(local_3Cg, local_4Cj->f02 - 24);
    }
    if (local_4Cj->f02 >= 43) {
        local_4Cj->f00 = 0xffff;
    }
    if (D_00DB2454) {
    } else {
        if (local_4Cj->f02 == 24) {
            for (local_38d = 0; local_38d < 10; local_38d++) {
                if (D_00BA27F8 & 1 << local_38d) {
                    func_005C00C8(local_38d);
                }
            }
        }
        if (local_4Cj->f02 < 12) {
            local_4Cj->f12 += local_4Cj->f14;
            local_44e = rand() % 4;
            for (local_40g = 0; local_40g < 3; local_40g++) {
                local_48h = (S_00584D84_m48 *)(func_005BEBC0((int)func_005846B4) * 32 + (int)&D_00BECDC8[0].f00);
                local_38d = local_4Cj->f12 >> 1;
                local_48h->f04 = local_4Cj->f04 + rand() % (local_38d * 2) - local_38d;
                local_48h->f06 = local_4Cj->f06 - rand() % (local_38d >> 3);
                local_48h->f08 = local_4Cj->f08 + rand() % (local_38d * 2) - local_38d;
                local_48h->f12 = (local_44e + local_40g & 3) * 32;
                local_48h->f14 = rand() % 4 * 0x555 + 0x400;
                local_48h->f16 = local_48h->f12 + local_4Cj->f02 * 2 + (-384);
                local_48h->f18 = rand() % 12 + local_4Cj->f02 + 12;
                local_48h->f12 += 128;
            }
        } else if (local_4Cj->f02 >= 15 && local_4Cj->f02 < 20) {
            func_00582580((int)D_008A6E08);
            func_00583843((S_00583843_8 *)D_008A638C, (S_00583843_C *)D_00BA2800, 97, local_4Cj->f16);
            local_4Cj->f16 += local_4Cj->f18;
            if (local_4Cj->f16 > 0x1000) {
                local_4Cj->f16 = 0x1000;
            }
        }
        local_4Cj->f02++;
    }
}
