#include "game.h"

/* @draft 0x0069A610 ff7 func_0069A610 */
void func_0069A610(int arg0, S_0069A610_C *arg1)
{
    arg1->f08 = (float)(*(int *)((char *)&arg0 + 2) & 0xff);
    arg1->f04 = (float)(*(int *)((char *)&arg0 + 1) & 0xff);
    arg1->f00 = (float)(arg0 & 0xff);
    arg1->f0C = (float)(*(int *)((char *)&arg0 + 3) & 0xff);
}

/* @draft 0x0069A66B ff7 func_0069A66B */
void func_0069A66B(S_0069A66B_8 *arg0, S_0069A66B_C *arg1)
{
    arg0->f02 = (int)arg1->f08;
    arg0->f01 = (int)arg1->f04;
    arg0->f00 = (int)arg1->f00;
    arg0->f03 = (int)arg1->f0C;
}

/* @draft 0x0069A6B2 ff7 func_0069A6B2 */
void func_0069A6B2(S_0069A6B2_8 *arg0, S_0069A6B2_C *arg1)
{
    arg0->f02 = (int)(arg1->f08 * 255.0f);
    arg0->f01 = (int)(arg1->f04 * 255.0f);
    arg0->f00 = (int)(arg1->f00 * 255.0f);
    arg0->f03 = (int)(arg1->f0C * 255.0f);
}

/* @draft 0x0069A711 ff7 func_0069A711 */
void func_0069A711(u8 arg0, S_0069A711_C *arg1)
{
    arg1->f08 = (float)(*(int *)((char *)&arg0 + 2) & 0xff);
    arg1->f04 = (float)(*(int *)((char *)&arg0 + 1) & 0xff);
    arg1->f00 = (float)arg0;
    arg1->f0C = 0x437f0000;
}

/* @draft 0x0069A762 ff7 func_0069A762 */
void func_0069A762(S_0069A762_8 *arg0, S_0069A762_C *arg1)
{
    arg0->f02 = (int)arg1->f08;
    arg0->f01 = (int)arg1->f04;
    arg0->f00 = (int)arg1->f00;
    arg0->f03 = 255;
}

/* @draft 0x0069A79F ff7 func_0069A79F */
void func_0069A79F(S_0069A79F_8 *arg0)
{
    arg0->f08 *= 0.003921569f;
    arg0->f04 *= 0.003921569f;
    arg0->f00 *= 0.003921569f;
    arg0->f0C *= 0.003921569f;
}

/* @draft 0x0069A7EA ff7 func_0069A7EA */
void func_0069A7EA(S_0069A7EA_8 *arg0, S_0069A7EA_C *arg1)
{
    arg1->f08 = arg0->f08 * 0.003921569f;
    arg1->f04 = arg0->f04 * 0.003921569f;
    arg1->f00 = arg0->f00 * 0.003921569f;
    arg1->f0C = arg0->f0C * 0.003921569f;
}

/* @draft 0x0069A835 ff7 func_0069A835 */
void func_0069A835(P_00E276DC_C *arg0)
{
    if (arg0) {
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\light.cpp", 73);
    }
}

/* @draft 0x0069A853 ff7 func_0069A853 */
S_00428FFC_mC *func_0069A853(void)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 36, "C:\\lib\\src\\graphics\\light.cpp", 81);
    return local_4i;
}

/* @draft 0x0069A874 ff7 func_0069A874 */
P_00E276DC_C *func_0069A874(int arg0, int arg1)
{
    P_00E276DC_C *local_4i;

    local_4i = (P_00E276DC_C *)func_0069A853();
    if (local_4i) {
        local_4i->f00 = 0;
        local_4i->f04 = arg0;
        *(Block12 *)((char *)local_4i + 8) = *(Block12 *)arg1;
        func_0069A610(arg0, (S_0069A610_C *)((int)local_4i + 20));
        func_0069A79F((S_0069A79F_8 *)((int)local_4i + 20));
    }
    return local_4i;
}

/* @draft 0x0069A8DA ff7 func_0069A8DA */
void func_0069A8DA(P_00E276DC_C *arg0, P_00E276DC_C *arg1, P_00E276DC_C *arg2, S_005EF440_m4 *arg3)
{
    func_0066BF60(arg3);
    if (arg0) {
        *(int *)arg3 = arg0->f08;
        *(int *)((char *)arg3 + 4) = arg0->f0C;
        *(int *)((char *)arg3 + 8) = arg0->f10;
    }
    if (arg1) {
        *(int *)((char *)arg3 + 16) = arg1->f08;
        *(int *)((char *)arg3 + 20) = arg1->f0C;
        *(int *)((char *)arg3 + 24) = arg1->f10;
    }
    if (arg2) {
        *(int *)((char *)arg3 + 32) = arg2->f08;
        *(int *)((char *)arg3 + 36) = arg2->f0C;
        *(int *)((char *)arg3 + 40) = arg2->f10;
    }
}

/* @draft 0x0069A968 ff7 func_0069A968 */
void func_0069A968(P_00E276DC_C *arg0, P_00E276DC_C *arg1, P_00E276DC_C *arg2, S_005EF440_m4 *arg3)
{
    func_0066BF60(arg3);
    if (arg0) {
        *(int *)arg3 = arg0->f1C;
        *(int *)((char *)arg3 + 16) = arg0->f18;
        *(int *)((char *)arg3 + 32) = arg0->f14;
    }
    if (arg1) {
        *(int *)((char *)arg3 + 4) = arg1->f1C;
        *(int *)((char *)arg3 + 20) = arg1->f18;
        *(int *)((char *)arg3 + 36) = arg1->f14;
    }
    if (arg2) {
        *(int *)((char *)arg3 + 8) = arg2->f1C;
        *(int *)((char *)arg3 + 24) = arg2->f18;
        *(int *)((char *)arg3 + 40) = arg2->f14;
    }
}

/* @draft 0x0069A9F6 ff7 func_0069A9F6 */
void func_0069A9F6(int arg0, int arg1, int arg2)
{
    func_0066BFDE(arg0, arg1, arg2);
}

/* @draft 0x0069AA0F ff7 func_0069AA0F */
void func_0069AA0F(int arg0, int arg1, S_0069AA0F_10 *arg2, S_00679C4F_10 *arg3)
{
    func_0066BFDE(arg0, arg1, (int)arg3);
    func_0067B2CE(arg3);
    arg3->f0C = arg2->f08;
    arg3->f1C = arg2->f04;
    arg3->f2C = arg2->f00;
}

/* @draft 0x0069AA57 ff7 func_0069AA57 */
void func_0069AA57(S_00679C4F_8 *arg0, S_005EF440_m4 *arg1, S_0069AA57_10 *arg2, S_00679C4F_10 *arg3)
{
    func_00679C4F(arg0, arg1, arg3);
    func_0067B2CE(arg3);
    arg3->f0C = arg2->f08;
    arg3->f1C = arg2->f04;
    arg3->f2C = arg2->f00;
}

/* @draft 0x0069AA9F ff7 func_0069AA9F */
S_00428FFC_mC *func_0069AA9F(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1)
{
    int local_34k;
    int local_30;
    int local_2Cl;
    int *local_28f;
    S_0069AA9F_m24 *local_24d;
    int local_20e;
    u16 *local_1Ce;
    int local_18c;
    S_00428FFC_mC *local_14a;
    S_00428FFC_mC *local_10n;
    S_00428FFC_mC *local_Cj;
    S_00428FFC_mC *local_8h;
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (arg1) {
        if (arg0) {
            local_10n = (S_00428FFC_mC *)*(int *)((char *)arg0 + 12);
            local_8h = (S_00428FFC_mC *)*(int *)((char *)arg0 + 4);
            local_14a = (S_00428FFC_mC *)*(int *)((char *)arg0 + 16);
            local_Cj = (S_00428FFC_mC *)*(int *)((char *)arg0 + 8);
        } else {
            local_10n = 0;
            local_8h = 0;
            local_14a = (S_00428FFC_mC *)*(int *)((char *)arg1 + 12);
            local_Cj = (S_00428FFC_mC *)*(int *)((char *)arg1 + 36);
        }
        local_4i = func_0065FA29((int)local_14a, 24, "C:\\lib\\src\\graphics\\light.cpp", 241);
        if (local_4i) {
            for (local_2Cl = 0; local_2Cl < (int)local_Cj; local_2Cl++) {
                local_1Ce = (u16 *)((int)arg1->f5C + ((int)local_8h + local_2Cl) * 24);
                for (local_18c = 0; local_18c < 3; local_18c++) {
                    local_20e = local_1Ce[local_18c + 1];
                    local_24d = (S_0069AA9F_m24 *)((int)local_4i + local_20e * 24);
                    if (arg1->f44) {
                        local_30 = local_1Ce[local_18c + 4];
                        local_34k = (int)arg1->f44 + local_30 * 12;
                        if (!local_24d->f00) {
                            local_24d->f00 = local_34k;
                            local_28f = (int *)arg1->f50[((int)local_10n + local_20e)];
                            local_24d->f14 = local_28f;
                            func_0069A610((int)local_24d->f14, (S_0069A610_C *)((int)local_24d + 4));
                        } else if (local_34k != local_24d->f00 && 0) {
                            func_006648F0("VERTEX NORMAL CONFLICT \n");
                        }
                    } else {
                        local_24d->f00 = 0;
                        local_28f = (int *)arg1->f50[((int)local_10n + local_20e)];
                        local_24d->f14 = local_28f;
                        func_0069A610((int)local_24d->f14, (S_0069A610_C *)((int)local_24d + 4));
                    }
                }
            }
        }
    }
    return local_4i;
}

/* @draft 0x0069AC6E ff7 func_0069AC6E */
void func_0069AC6E(S_0069AF9A_18 *arg0)
{
    P_00E276DC_C *local_Cb;
    P_00E276DC_C *local_8;
    P_00E276DC_C *local_4i;

    if (arg0) {
        local_8 = arg0->f08;
        local_4i = arg0->f0C;
        local_Cb = arg0->f10;
        func_0069A8DA(local_8, local_4i, local_Cb, (S_005EF440_m4 *)((int)arg0 + 56));
        func_0069A968(local_8, local_4i, local_Cb, (S_005EF440_m4 *)((int)arg0 + 120));
        func_0069A9F6((int)arg0 + 120, (int)arg0 + 56, (int)arg0 + 184);
    }
}

/* @draft 0x0069ACEF ff7 func_0069ACEF */
void func_0069ACEF(int arg0, int arg1)
{
    if (arg1) {
        func_0069AA0F(arg1 + 184, arg0, (S_0069AA0F_10 *)(arg1 + 36), (S_00679C4F_10 *)(arg1 + 248));
    }
}

/* @draft 0x0069AD1F ff7 func_0069AD1F */
void func_0069AD1F(S_005EF440_m4 *arg0, int arg1)
{
    if (arg1) {
        func_0069AA57((S_00679C4F_8 *)(arg1 + 184), arg0, (S_0069AA57_10 *)(arg1 + 36), (S_00679C4F_10 *)(arg1 + 248));
    }
}

/* @draft 0x0069AD4F ff7 func_0069AD4F */
void func_0069AD4F(int arg0, S_0069AF9A_18 *arg1)
{
    int local_4i;

    if (arg1) {
        if (arg0) {
            for (local_4i = 0; local_4i < arg1->f04; local_4i++) {
                func_0069A835((P_00E276DC_C *)*(int *)((char *)arg1 + local_4i * 4 + 8));
            }
        }
        func_0065F610((int)arg1, "C:\\lib\\src\\graphics\\light.cpp", 356);
    }
}

/* @draft 0x0069ADAB ff7 func_0069ADAB */
S_0069AF9A_18 *func_0069ADAB(P_00E276DC_C *arg0, P_00E276DC_C *arg1, P_00E276DC_C *arg2, int arg3)
{
    S_0069AF9A_18 *local_4i;

    local_4i = (S_0069AF9A_18 *)func_0065FA29(1, 0x5ac, "C:\\lib\\src\\graphics\\light.cpp", 364);
    if (local_4i) {
        local_4i->f00 = 9;
        local_4i->f04 = 3;
        local_4i->f08 = arg0;
        local_4i->f0C = arg1;
        local_4i->f10 = arg2;
        local_4i->f34 = arg3;
        func_0069A610(arg3, (S_0069A610_C *)((int)local_4i + 20));
        func_0069A7EA((S_0069A7EA_8 *)((int)local_4i + 20), (S_0069A7EA_C *)((int)local_4i + 36));
        func_0069AC6E(local_4i);
        local_4i->f138 = 0;
        func_0066BF60((S_005EF440_m4 *)((int)local_4i + 316));
        local_4i->f180 = -0x1000000;
    }
    return local_4i;
}

/* @draft 0x0069AE74 ff7 func_0069AE74 */
void func_0069AE74(S_0069AE74_8 *arg0, S_0068376A_m1DC *arg1)
{
    if (arg0 && arg1) {
        func_00660A8B(arg0->f04, arg1);
    }
}

/* @draft 0x0069AE98 ff7 func_0069AE98 */
void func_0069AE98(S_0069AE98_8 *arg0, S_0068376A_m1DC *arg1)
{
    int local_4i;

    if (arg0 && arg1) {
        for (local_4i = 0; local_4i < arg0->f00; local_4i++) {
            func_0069AE74((S_0069AE74_8 *)arg0->f04[local_4i], arg1);
        }
    }
}

/* @draft 0x0069AEE3 ff7 func_0069AEE3 */
void func_0069AEE3(int arg0, S_0069AEE3_C *arg1)
{
    if (arg1) {
        arg1->f19C = arg0;
    }
}

/* @draft 0x0069AEFA ff7 func_0069AEFA */
void func_0069AEFA(S_0069AF9A_18 *arg0)
{
    if (arg0) {
        arg0->f17C = 0;
        arg0->f180 = -0x1000000;
    }
}

/* @draft 0x0069AF1F ff7 func_0069AF1F */
void func_0069AF1F(int arg0, S_0069AF1F_C *arg1)
{
    if (arg1) {
        arg1->f17C = 1;
        arg1->f180 = arg0;
    }
}

/* @draft 0x0069AF43 ff7 func_0069AF43 */
void func_0069AF43(int arg0, S_0069AF43_C *arg1)
{
    if (arg1) {
        arg1->f184 = arg0;
    }
}

/* @draft 0x0069AF5A ff7 func_0069AF5A */
void func_0069AF5A(int arg0, int arg1, int arg2, S_0067B8F1_C *arg3, int arg4, S_0069AF9A_18 *arg5)
{
    if (arg5) {
        func_0069AF9A(arg1, arg2, arg3, arg4, arg5);
        arg5->f17C = 2;
        arg5->f184 = arg0;
    }
}

/* @draft 0x0069AF9A ff7 func_0069AF9A */
void func_0069AF9A(int arg0, int arg1, S_0067B8F1_C *arg2, int arg3, S_0069AF9A_18 *arg4)
{
    int local_Cb;
    S_0069AF9A_m8 *local_8;
    float local_4i;

    if (arg4) {
        arg4->f17C = 3;
        arg4->f180 = arg3;
        *(int *)((char *)arg4 + 396) = arg0;
        *(int *)((char *)arg4 + 400) = arg1;
        arg4->f194 = arg4->f190 - arg4->f18C;
        arg4->f198 = 1.0f / arg4->f194;
        arg4->f19C = arg2;
        local_8 = (S_0069AF9A_m8 *)((int)arg4 + 420);
        for (local_Cb = 0; local_Cb < 256; local_Cb++) {
            local_4i = (float)local_Cb / 255.0f;
            local_8->f02 = (int)((float)(*(int *)((char *)&arg3 + 2) & 0xff) * local_4i);
            local_8->f01 = (int)((float)(*(int *)((char *)&arg3 + 1) & 0xff) * local_4i);
            local_8->f00 = (int)((float)(arg3 & 0xff) * local_4i);
            local_8->f03 = 255;
            local_8++;
        }
        arg4->f1A0 = 255.0f / arg4->f194;
    }
}

/* @draft 0x0069B0D3 ff7 func_0069B0D3 */
S_0069AF9A_18 *func_0069B0D3(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6)
{
    S_0069AF9A_18 *local_10i;
    P_00E276DC_C *local_Cd;
    P_00E276DC_C *local_8e;
    P_00E276DC_C *local_4i;

    local_8e = func_0069A874(arg3, arg0);
    local_4i = func_0069A874(arg4, arg1);
    local_Cd = func_0069A874(arg5, arg2);
    local_10i = func_0069ADAB(local_8e, local_4i, local_Cd, arg6);
    if (local_10i) {
        func_0069AEFA(local_10i);
    }
    return local_10i;
}

/* @draft 0x0069B146 ff7 func_0069B146 */
S_0069AF9A_18 *func_0069B146(void)
{
    S_0040AA70_m8 *local_40j;
    int local_3Cn;
    int local_38g;
    int local_34i;
    int local_30f;
    int local_2Cj;
    int local_28;
    int local_24e;
    S_0069AF9A_18 *local_20b;
    int local_1Cf;
    int local_18p;
    int local_14a;
    int local_10n[1];
    u8 local_Cj[4];
    int local_8h[1];
    int local_4i[1];

    local_1Cf = 0x3e9b4000;
    local_18p = 0x3ea90000;
    local_14a = 0x3f657000;
    local_38g = 0x3dc00000;
    local_34i = 0x3e8ca000;
    local_30f = -0x408ab000;
    local_2Cj = -0x40c76000;
    local_28 = -0x41492000;
    local_24e = -0x40e67000;
    local_10n[0] = -1;
    local_4i[0] = -1;
    local_8h[0] = -1;
    *(u8 *)((char *)local_10n + 2) = 171;
    *(u8 *)((char *)local_10n + 1) = 112;
    *(u8 *)local_10n = 113;
    *(u8 *)((char *)local_4i + 2) = 110;
    *(u8 *)((char *)local_4i + 1) = 57;
    *(u8 *)local_4i = 59;
    *(u8 *)((char *)local_8h + 2) = 77;
    *(u8 *)((char *)local_8h + 1) = 77;
    *(u8 *)local_8h = 77;
    local_Cj[2] = 116;
    local_Cj[1] = 115;
    local_Cj[0] = 114;
    local_Cj[3] = 255;
    local_20b = func_0069B0D3((int)&local_1Cf, (int)&local_38g, (int)&local_2Cj, local_10n[0], local_4i[0], local_8h[0], *(int *)local_Cj);
    if (local_20b) {
        local_40j = func_00675C8B();
        local_3Cn = -0x7f7f80;
        func_0069AF9A(local_40j->f9A0, *(int *)((char *)local_40j + 0x9a4), local_40j->f2FC, local_3Cn, local_20b);
    }
    return local_20b;
}
