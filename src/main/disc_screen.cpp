#include "game.h"

/* @draft 0x00404E00 ff7 func_00404E00 */
void func_00404E00(u8 arg0)
{
    S_00404E00_m18 *local_18;
    S_00404E00_m14 *local_14g;
    S_00404E00_m10 *local_10e;
    S_00428FFC_mC *local_Cg;
    S_00428FFC_mC *local_8g;
    int local_4i[1];

    *(u8 *)local_4i = 0;
    *(u8 *)((char *)local_4i + 1) = local_4i[0];
    *(u8 *)((char *)local_4i + 2) = *(u8 *)((char *)local_4i + 1);
    *(u8 *)((char *)local_4i + 3) = arg0;
    local_8g = 0;
    if (func_0066DC3B(1, D_00991C20)) {
        local_Cg = D_00991C20->f70;
        local_Cg->f00 = (float)D_00991C2C;
        local_Cg->f04 = (float)D_00991C38;
        *(int *)((char *)local_Cg + 8) = (int)local_8g;
        local_Cg->f0C = 1.0f;
        *(int *)((char *)local_Cg + 16) = local_4i[0];
        local_Cg->f14 = -1.7014118e+38f;
        local_10e = (S_00404E00_m10 *)((int)D_00991C20->f70 + 32);
        local_10e->f00 = (float)D_00991C2C;
        local_10e->f04 = (float)D_00991C38 + (float)D_00991C24;
        local_10e->f08 = local_8g;
        local_10e->f0C = 0x3f800000;
        local_10e->f10 = (S_00428FFC_mC *)local_4i[0];
        local_10e->f14 = -0x1000000;
        local_14g = (S_00404E00_m14 *)((int)D_00991C20->f70 + 64);
        local_14g->f00 = (float)D_00991C2C + (float)D_00991C30;
        local_14g->f04 = (float)D_00991C38;
        local_14g->f08 = local_8g;
        local_14g->f0C = 0x3f800000;
        local_14g->f10 = (S_00428FFC_mC *)local_4i[0];
        local_14g->f14 = -0x1000000;
        local_18 = (S_00404E00_m18 *)((int)D_00991C20->f70 + 96);
        local_18->f00 = (float)D_00991C2C + (float)D_00991C30;
        local_18->f04 = (float)D_00991C38 + (float)D_00991C24;
        local_18->f08 = local_8g;
        local_18->f0C = 0x3f800000;
        local_18->f10 = (S_00428FFC_mC *)local_4i[0];
        local_18->f14 = -0x1000000;
    }
}

/* @draft 0x00404F83 ff7 func_00404F83 */
void func_00404F83(void)
{
    S_00404F83_m34 *local_34k;
    S_00404F83_m30 *local_30;
    S_00404F83_m2C *local_2Cl;
    S_004052C8_m28 *local_28f;
    S_00404F83_m24 *local_24d;
    S_00404F83_m20 *local_20e;
    S_00404F83_m1C *local_1Ce;
    S_00428FFC_mC *local_18c;
    float local_14a;
    float local_10n;
    float local_Cj;
    float local_8h;
    int local_4i;

    local_8h = 0.0f;
    local_Cj = 0.0f;
    local_10n = 1.0f;
    local_14a = 0.84375f;
    local_4i = 0x3c23d70a;
    if (func_0066DC3B(1, (S_00428FFC_mC *)D_00991C18[0])) {
        local_18c = (S_00428FFC_mC *)*(int *)((char *)D_00991C18[0] + 112);
        local_18c->f00 = 16.0f;
        local_18c->f04 = 12.0f;
        *(int *)((char *)local_18c + 8) = local_4i;
        local_18c->f0C = 1.0f;
        local_18c->f10 = -2.3509886e-38f;
        local_18c->f14 = -1.7014118e+38f;
        local_18c->f18 = local_8h;
        local_18c->f1C = local_Cj;
        local_1Ce = (S_00404F83_m1C *)(*(int *)((char *)D_00991C18[0] + 112) + 32);
        local_1Ce->f00 = 0x41800000;
        local_1Ce->f04 = 0x43640000;
        local_1Ce->f08 = local_4i;
        local_1Ce->f0C = 0x3f800000;
        local_1Ce->f10 = -0x7f000001;
        local_1Ce->f14 = -0x1000000;
        local_1Ce->f18 = (S_00428FFC_mC *)*(int *)&local_8h;
        local_1Ce->f1C = local_Cj + local_14a;
        local_20e = (S_00404F83_m20 *)(*(int *)((char *)D_00991C18[0] + 112) + 64);
        local_20e->f00 = 0x43880000;
        local_20e->f04 = 0x41400000;
        local_20e->f08 = local_4i;
        local_20e->f0C = 0x3f800000;
        local_20e->f10 = -0x7f000001;
        local_20e->f14 = -0x1000000;
        local_20e->f18 = local_8h + local_10n;
        local_20e->f1C = (S_00428FFC_mC *)*(int *)&local_Cj;
        local_24d = (S_00404F83_m24 *)(*(int *)((char *)D_00991C18[0] + 112) + 96);
        local_24d->f00 = 0x43880000;
        local_24d->f04 = 0x43640000;
        local_24d->f08 = local_4i;
        local_24d->f0C = 0x3f800000;
        local_24d->f10 = -0x7f000001;
        local_24d->f14 = -0x1000000;
        local_24d->f18 = local_8h + local_10n;
        local_24d->f1C = local_Cj + local_14a;
    }
    if (func_0066DC3B(1, D_00991C1C)) {
        local_28f = (S_004052C8_m28 *)D_00991C1C->f70;
        local_28f->f00 = 0x43880000;
        local_28f->f04 = 0x41400000;
        local_28f->f08 = local_4i;
        local_28f->f0C = 0x3f800000;
        local_28f->f10 = -0x7f000001;
        local_28f->f14 = -0x1000000;
        local_28f->f18 = (S_00428FFC_mC *)*(int *)&local_8h;
        local_28f->f1C = (S_00428FFC_mC *)*(int *)&local_Cj;
        local_2Cl = (S_00404F83_m2C *)((int)D_00991C1C->f70 + 32);
        local_2Cl->f00 = 0x43880000;
        local_2Cl->f04 = 0x43640000;
        local_2Cl->f08 = local_4i;
        local_2Cl->f0C = 0x3f800000;
        local_2Cl->f10 = -0x7f000001;
        local_2Cl->f14 = -0x1000000;
        local_2Cl->f18 = (S_00428FFC_mC *)*(int *)&local_8h;
        local_2Cl->f1C = local_Cj + local_14a;
        local_30 = (S_00404F83_m30 *)((int)D_00991C1C->f70 + 64);
        local_30->f00 = 0x43980000;
        local_30->f04 = 0x41400000;
        local_30->f08 = local_4i;
        local_30->f0C = 0x3f800000;
        local_30->f10 = -0x7f000001;
        local_30->f14 = -0x1000000;
        local_30->f18 = local_8h + local_10n;
        local_30->f1C = (S_00428FFC_mC *)*(int *)&local_Cj;
        local_34k = (S_00404F83_m34 *)((int)D_00991C1C->f70 + 96);
        local_34k->f00 = 0x43980000;
        local_34k->f04 = 0x43640000;
        local_34k->f08 = local_4i;
        local_34k->f0C = 0x3f800000;
        local_34k->f10 = -0x7f000001;
        local_34k->f14 = -0x1000000;
        local_34k->f18 = local_8h + local_10n;
        local_34k->f1C = local_Cj + local_14a;
    }
}

/* @draft 0x004052C8 ff7 func_004052C8 */
void func_004052C8(void)
{
    S_004052C8_m34 *local_34k;
    S_004052C8_m30 *local_30;
    S_004052C8_m2C *local_2Cl;
    S_004052C8_m28 *local_28f;
    S_004052C8_m24 *local_24d;
    S_004052C8_m20 *local_20e;
    S_004052C8_m1C *local_1Ce;
    S_00428FFC_mC *local_18c;
    float local_14a;
    float local_10n;
    float local_Cj;
    float local_8h;
    int local_4i;

    local_8h = 0.0f;
    local_Cj = 0.0f;
    local_10n = 1.0f;
    local_14a = 0.84375f;
    local_4i = 0x3c23d70a;
    if (func_0066DC3B(1, (S_00428FFC_mC *)D_00991C18[0])) {
        local_18c = (S_00428FFC_mC *)*(int *)((char *)D_00991C18[0] + 112);
        local_18c->f00 = 176.0f;
        local_18c->f04 = 132.0f;
        *(int *)((char *)local_18c + 8) = local_4i;
        local_18c->f0C = 1.0f;
        local_18c->f10 = -2.3509886e-38f;
        local_18c->f14 = -1.7014118e+38f;
        local_18c->f18 = local_8h;
        local_18c->f1C = local_Cj;
        local_1Ce = (S_004052C8_m1C *)(*(int *)((char *)D_00991C18[0] + 112) + 32);
        local_1Ce->f00 = 0x43300000;
        local_1Ce->f04 = 0x43ae0000;
        local_1Ce->f08 = local_4i;
        local_1Ce->f0C = 0x3f800000;
        local_1Ce->f10 = -0x7f000001;
        local_1Ce->f14 = -0x1000000;
        local_1Ce->f18 = (S_00428FFC_mC *)*(int *)&local_8h;
        local_1Ce->f1C = local_Cj + local_14a;
        local_20e = (S_004052C8_m20 *)(*(int *)((char *)D_00991C18[0] + 112) + 64);
        local_20e->f00 = 0x43d80000;
        local_20e->f04 = 0x43040000;
        local_20e->f08 = local_4i;
        local_20e->f0C = 0x3f800000;
        local_20e->f10 = -0x7f000001;
        local_20e->f14 = -0x1000000;
        local_20e->f18 = local_8h + local_10n;
        local_20e->f1C = (S_00428FFC_mC *)*(int *)&local_Cj;
        local_24d = (S_004052C8_m24 *)(*(int *)((char *)D_00991C18[0] + 112) + 96);
        local_24d->f00 = 0x43d80000;
        local_24d->f04 = 0x43ae0000;
        local_24d->f08 = local_4i;
        local_24d->f0C = 0x3f800000;
        local_24d->f10 = -0x7f000001;
        local_24d->f14 = -0x1000000;
        local_24d->f18 = local_8h + local_10n;
        local_24d->f1C = local_Cj + local_14a;
    }
    if (func_0066DC3B(1, D_00991C1C)) {
        local_28f = (S_004052C8_m28 *)D_00991C1C->f70;
        local_28f->f00 = 0x43d80000;
        local_28f->f04 = 0x43040000;
        local_28f->f08 = local_4i;
        local_28f->f0C = 0x3f800000;
        local_28f->f10 = -0x7f000001;
        local_28f->f14 = -0x1000000;
        local_28f->f18 = (S_00428FFC_mC *)*(int *)&local_8h;
        local_28f->f1C = (S_00428FFC_mC *)*(int *)&local_Cj;
        local_2Cl = (S_004052C8_m2C *)((int)D_00991C1C->f70 + 32);
        local_2Cl->f00 = 0x43d80000;
        local_2Cl->f04 = 0x43ae0000;
        local_2Cl->f08 = local_4i;
        local_2Cl->f0C = 0x3f800000;
        local_2Cl->f10 = -0x7f000001;
        local_2Cl->f14 = -0x1000000;
        local_2Cl->f18 = (S_00428FFC_mC *)*(int *)&local_8h;
        local_2Cl->f1C = local_Cj + local_14a;
        local_30 = (S_004052C8_m30 *)((int)D_00991C1C->f70 + 64);
        local_30->f00 = 0x43e80000;
        local_30->f04 = 0x43040000;
        local_30->f08 = local_4i;
        local_30->f0C = 0x3f800000;
        local_30->f10 = -0x7f000001;
        local_30->f14 = -0x1000000;
        local_30->f18 = local_8h + local_10n;
        local_30->f1C = (S_00428FFC_mC *)*(int *)&local_Cj;
        local_34k = (S_004052C8_m34 *)((int)D_00991C1C->f70 + 96);
        local_34k->f00 = 0x43e80000;
        local_34k->f04 = 0x43ae0000;
        local_34k->f08 = local_4i;
        local_34k->f0C = 0x3f800000;
        local_34k->f10 = -0x7f000001;
        local_34k->f14 = -0x1000000;
        local_34k->f18 = local_8h + local_10n;
        local_34k->f1C = local_Cj + local_14a;
    }
}

/* @draft 0x0040560D ff7 func_0040560D */
void func_0040560D(void)
{
    S_0040560D_m7C *local_7Cl;
    S_0040560D_m78 *local_78i;
    S_0040560D_m74 *local_74j;
    S_0040560D_m70 *local_70;
    S_0040560D_m6C *local_6Cj;
    S_0040560D_m68 *local_68h;
    S_0040560D_m64 *local_64h;
    S_0040560D_m60 *local_60e;
    S_0040560D_m5C *local_5Ch;
    S_0040560D_m58 *local_58f;
    S_0040560D_m54 *local_54f;
    S_0040560D_m50 *local_50c;
    S_0040560D_m4C *local_4Cf;
    S_0040560D_m48 *local_48d;
    S_0040560D_m44 *local_44d;
    S_0040560D_m40 *local_40b;
    S_0040560D_m3C *local_3Ce;
    S_0040560D_m38 *local_38b;
    S_0040560D_m34 *local_34c;
    S_0040560D_m30 *local_30p;
    S_0040560D_m2C *local_2Cc;
    S_0040560D_m28 *local_28a;
    S_0040560D_m24 *local_24a;
    S_00428FFC_mC *local_20n;
    float local_1Ca;
    float local_18o;
    float local_14o;
    float local_10l;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_8i = 24;
    local_4i = 32;
    local_10l = 0.0f;
    local_14o = 0.0f;
    local_18o = 1.0f;
    local_1Ca = 1.0f;
    local_Ck = 0x3c23d70a;
    if (func_0066DC3B(1, (S_00428FFC_mC *)D_00991C00[0])) {
        local_20n = (S_00428FFC_mC *)*(int *)((char *)D_00991C00[0] + 112);
        local_20n->f00 = (float)local_4i;
        local_20n->f04 = (float)local_8i;
        *(int *)((char *)local_20n + 8) = local_Ck;
        local_20n->f0C = 1.0f;
        local_20n->f10 = -2.3509886e-38f;
        local_20n->f14 = -1.7014118e+38f;
        local_20n->f18 = local_10l;
        local_20n->f1C = local_14o;
        local_24a = (S_0040560D_m24 *)(*(int *)((char *)D_00991C00[0] + 112) + 32);
        local_24a->f00 = (float)local_4i;
        local_24a->f04 = (float)local_8i + 256.0f;
        local_24a->f08 = local_Ck;
        local_24a->f0C = 0x3f800000;
        local_24a->f10 = -0x7f000001;
        local_24a->f14 = -0x1000000;
        local_24a->f18 = (S_00428FFC_mC *)*(int *)&local_10l;
        local_24a->f1C = local_14o + local_1Ca;
        local_28a = (S_0040560D_m28 *)(*(int *)((char *)D_00991C00[0] + 112) + 64);
        local_28a->f00 = (float)local_4i + 256.0f;
        local_28a->f04 = (float)local_8i;
        local_28a->f08 = local_Ck;
        local_28a->f0C = 0x3f800000;
        local_28a->f10 = -0x7f000001;
        local_28a->f14 = -0x1000000;
        local_28a->f18 = local_10l + local_18o;
        local_28a->f1C = (S_00428FFC_mC *)*(int *)&local_14o;
        local_2Cc = (S_0040560D_m2C *)(*(int *)((char *)D_00991C00[0] + 112) + 96);
        local_2Cc->f00 = (float)local_4i + 256.0f;
        local_2Cc->f04 = (float)local_8i + 256.0f;
        local_2Cc->f08 = local_Ck;
        local_2Cc->f0C = 0x3f800000;
        local_2Cc->f10 = -0x7f000001;
        local_2Cc->f14 = -0x1000000;
        local_2Cc->f18 = local_10l + local_18o;
        local_2Cc->f1C = local_14o + local_1Ca;
    }
    if (func_0066DC3B(1, D_00991C04)) {
        local_30p = (S_0040560D_m30 *)D_00991C04->f70;
        local_30p->f00 = (float)local_4i + 256.0f;
        local_30p->f04 = (float)local_8i;
        local_30p->f08 = local_Ck;
        local_30p->f0C = 0x3f800000;
        local_30p->f10 = -0x7f000001;
        local_30p->f14 = -0x1000000;
        local_30p->f18 = (S_00428FFC_mC *)*(int *)&local_10l;
        local_30p->f1C = (S_00428FFC_mC *)*(int *)&local_14o;
        local_34c = (S_0040560D_m34 *)((int)D_00991C04->f70 + 32);
        local_34c->f00 = (float)local_4i + 256.0f;
        local_34c->f04 = (float)local_8i + 256.0f;
        local_34c->f08 = local_Ck;
        local_34c->f0C = 0x3f800000;
        local_34c->f10 = -0x7f000001;
        local_34c->f14 = -0x1000000;
        local_34c->f18 = (S_00428FFC_mC *)*(int *)&local_10l;
        local_34c->f1C = local_14o + local_1Ca;
        local_38b = (S_0040560D_m38 *)((int)D_00991C04->f70 + 64);
        local_38b->f00 = (float)local_4i + 256.0f + 256.0f;
        local_38b->f04 = (float)local_8i;
        local_38b->f08 = local_Ck;
        local_38b->f0C = 0x3f800000;
        local_38b->f10 = -0x7f000001;
        local_38b->f14 = -0x1000000;
        local_38b->f18 = local_10l + local_18o;
        local_38b->f1C = (S_00428FFC_mC *)*(int *)&local_14o;
        local_3Ce = (S_0040560D_m3C *)((int)D_00991C04->f70 + 96);
        local_3Ce->f00 = (float)local_4i + 256.0f + 256.0f;
        local_3Ce->f04 = (float)local_8i + 256.0f;
        local_3Ce->f08 = local_Ck;
        local_3Ce->f0C = 0x3f800000;
        local_3Ce->f10 = -0x7f000001;
        local_3Ce->f14 = -0x1000000;
        local_3Ce->f18 = local_10l + local_18o;
        local_3Ce->f1C = local_14o + local_1Ca;
    }
    if (func_0066DC3B(1, D_00991C08)) {
        local_40b = (S_0040560D_m40 *)D_00991C08->f70;
        local_40b->f00 = (float)local_4i + 256.0f + 256.0f;
        local_40b->f04 = (float)local_8i;
        local_40b->f08 = local_Ck;
        local_40b->f0C = 0x3f800000;
        local_40b->f10 = -0x7f000001;
        local_40b->f14 = -0x1000000;
        local_40b->f18 = (S_00428FFC_mC *)*(int *)&local_10l;
        local_40b->f1C = (S_00428FFC_mC *)*(int *)&local_14o;
        local_44d = (S_0040560D_m44 *)((int)D_00991C08->f70 + 32);
        local_44d->f00 = (float)local_4i + 256.0f + 256.0f;
        local_44d->f04 = (float)local_8i + 256.0f;
        local_44d->f08 = local_Ck;
        local_44d->f0C = 0x3f800000;
        local_44d->f10 = -0x7f000001;
        local_44d->f14 = -0x1000000;
        local_44d->f18 = (S_00428FFC_mC *)*(int *)&local_10l;
        local_44d->f1C = local_14o + local_1Ca;
        local_48d = (S_0040560D_m48 *)((int)D_00991C08->f70 + 64);
        local_48d->f00 = (float)local_4i + 256.0f + 256.0f + 64.0f;
        local_48d->f04 = (float)local_8i;
        local_48d->f08 = local_Ck;
        local_48d->f0C = 0x3f800000;
        local_48d->f10 = -0x7f000001;
        local_48d->f14 = -0x1000000;
        local_48d->f18 = local_10l + local_18o;
        local_48d->f1C = (S_00428FFC_mC *)*(int *)&local_14o;
        local_4Cf = (S_0040560D_m4C *)((int)D_00991C08->f70 + 96);
        local_4Cf->f00 = (float)local_4i + 256.0f + 256.0f + 64.0f;
        local_4Cf->f04 = (float)local_8i + 256.0f;
        local_4Cf->f08 = local_Ck;
        local_4Cf->f0C = 0x3f800000;
        local_4Cf->f10 = -0x7f000001;
        local_4Cf->f14 = -0x1000000;
        local_4Cf->f18 = local_10l + local_18o;
        local_4Cf->f1C = local_14o + local_1Ca;
    }
    local_1Ca = 0.6875f;
    if (func_0066DC3B(1, D_00991C0C)) {
        local_50c = (S_0040560D_m50 *)D_00991C0C->f70;
        local_50c->f00 = (float)local_4i;
        local_50c->f04 = (float)local_8i + 256.0f;
        local_50c->f08 = local_Ck;
        local_50c->f0C = 0x3f800000;
        local_50c->f10 = -0x7f000001;
        local_50c->f14 = -0x1000000;
        local_50c->f18 = (S_00428FFC_mC *)*(int *)&local_10l;
        local_50c->f1C = (S_00428FFC_mC *)*(int *)&local_14o;
        local_54f = (S_0040560D_m54 *)((int)D_00991C0C->f70 + 32);
        local_54f->f00 = (float)local_4i;
        local_54f->f04 = (float)local_8i + 256.0f + 176.0f;
        local_54f->f08 = local_Ck;
        local_54f->f0C = 0x3f800000;
        local_54f->f10 = -0x7f000001;
        local_54f->f14 = -0x1000000;
        local_54f->f18 = (S_00428FFC_mC *)*(int *)&local_10l;
        local_54f->f1C = local_14o + local_1Ca;
        local_58f = (S_0040560D_m58 *)((int)D_00991C0C->f70 + 64);
        local_58f->f00 = (float)local_4i + 256.0f;
        local_58f->f04 = (float)local_8i + 256.0f;
        local_58f->f08 = local_Ck;
        local_58f->f0C = 0x3f800000;
        local_58f->f10 = -0x7f000001;
        local_58f->f14 = -0x1000000;
        local_58f->f18 = local_10l + local_18o;
        local_58f->f1C = (S_00428FFC_mC *)*(int *)&local_14o;
        local_5Ch = (S_0040560D_m5C *)((int)D_00991C0C->f70 + 96);
        local_5Ch->f00 = (float)local_4i + 256.0f;
        local_5Ch->f04 = (float)local_8i + 256.0f + 176.0f;
        local_5Ch->f08 = local_Ck;
        local_5Ch->f0C = 0x3f800000;
        local_5Ch->f10 = -0x7f000001;
        local_5Ch->f14 = -0x1000000;
        local_5Ch->f18 = local_10l + local_18o;
        local_5Ch->f1C = local_14o + local_1Ca;
    }
    if (func_0066DC3B(1, D_00991C10)) {
        local_60e = (S_0040560D_m60 *)D_00991C10->f70;
        local_60e->f00 = (float)local_4i + 256.0f;
        local_60e->f04 = (float)local_8i + 256.0f;
        local_60e->f08 = local_Ck;
        local_60e->f0C = 0x3f800000;
        local_60e->f10 = -0x7f000001;
        local_60e->f14 = -0x1000000;
        local_60e->f18 = (S_00428FFC_mC *)*(int *)&local_10l;
        local_60e->f1C = (S_00428FFC_mC *)*(int *)&local_14o;
        local_64h = (S_0040560D_m64 *)((int)D_00991C10->f70 + 32);
        local_64h->f00 = (float)local_4i + 256.0f;
        local_64h->f04 = (float)local_8i + 256.0f + 176.0f;
        local_64h->f08 = local_Ck;
        local_64h->f0C = 0x3f800000;
        local_64h->f10 = -0x7f000001;
        local_64h->f14 = -0x1000000;
        local_64h->f18 = (S_00428FFC_mC *)*(int *)&local_10l;
        local_64h->f1C = local_14o + local_1Ca;
        local_68h = (S_0040560D_m68 *)((int)D_00991C10->f70 + 64);
        local_68h->f00 = (float)local_4i + 256.0f + 256.0f;
        local_68h->f04 = (float)local_8i + 256.0f;
        local_68h->f08 = local_Ck;
        local_68h->f0C = 0x3f800000;
        local_68h->f10 = -0x7f000001;
        local_68h->f14 = -0x1000000;
        local_68h->f18 = local_10l + local_18o;
        local_68h->f1C = (S_00428FFC_mC *)*(int *)&local_14o;
        local_6Cj = (S_0040560D_m6C *)((int)D_00991C10->f70 + 96);
        local_6Cj->f00 = (float)local_4i + 256.0f + 256.0f;
        local_6Cj->f04 = (float)local_8i + 256.0f + 176.0f;
        local_6Cj->f08 = local_Ck;
        local_6Cj->f0C = 0x3f800000;
        local_6Cj->f10 = -0x7f000001;
        local_6Cj->f14 = -0x1000000;
        local_6Cj->f18 = local_10l + local_18o;
        local_6Cj->f1C = local_14o + local_1Ca;
    }
    if (func_0066DC3B(1, D_00991C14)) {
        local_70 = (S_0040560D_m70 *)D_00991C14->f70;
        local_70->f00 = (float)local_4i + 256.0f + 256.0f;
        local_70->f04 = (float)local_8i + 256.0f;
        local_70->f08 = local_Ck;
        local_70->f0C = 0x3f800000;
        local_70->f10 = -0x7f000001;
        local_70->f14 = -0x1000000;
        local_70->f18 = (S_00428FFC_mC *)*(int *)&local_10l;
        local_70->f1C = (S_00428FFC_mC *)*(int *)&local_14o;
        local_74j = (S_0040560D_m74 *)((int)D_00991C14->f70 + 32);
        local_74j->f00 = (float)local_4i + 256.0f + 256.0f;
        local_74j->f04 = (float)local_8i + 256.0f + 176.0f;
        local_74j->f08 = local_Ck;
        local_74j->f0C = 0x3f800000;
        local_74j->f10 = -0x7f000001;
        local_74j->f14 = -0x1000000;
        local_74j->f18 = (S_00428FFC_mC *)*(int *)&local_10l;
        local_74j->f1C = local_14o + local_1Ca;
        local_78i = (S_0040560D_m78 *)((int)D_00991C14->f70 + 64);
        local_78i->f00 = (float)local_4i + 256.0f + 256.0f + 64.0f;
        local_78i->f04 = (float)local_8i + 256.0f;
        local_78i->f08 = local_Ck;
        local_78i->f0C = 0x3f800000;
        local_78i->f10 = -0x7f000001;
        local_78i->f14 = -0x1000000;
        local_78i->f18 = local_10l + local_18o;
        local_78i->f1C = (S_00428FFC_mC *)*(int *)&local_14o;
        local_7Cl = (S_0040560D_m7C *)((int)D_00991C14->f70 + 96);
        local_7Cl->f00 = (float)local_4i + 256.0f + 256.0f + 64.0f;
        local_7Cl->f04 = (float)local_8i + 256.0f + 176.0f;
        local_7Cl->f08 = local_Ck;
        local_7Cl->f0C = 0x3f800000;
        local_7Cl->f10 = -0x7f000001;
        local_7Cl->f14 = -0x1000000;
        local_7Cl->f18 = local_10l + local_18o;
        local_7Cl->f1C = local_14o + local_1Ca;
    }
}

/* @draft 0x004060D1 ff7 func_004060D1 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_004060D1(void)
{
    int local_284k;
    int local_280l;
    int local_27Cl[9];
    int local_258j;
    int unused_254k[7];
    int local_238i;
    int local_234f;
    int local_230g;
    int local_22Ch;
    int local_228e;
    int unused_224[6];
    int local_20Cg;
    u32 local_208a;
    S_0040AA70_m8 *local_204b;
    int local_200o[64];
    int local_100a[64];

    local_204b = func_00675C8B();
    local_284k = func_00404D80();
    strcpy((char *)(int)local_100a, (char *)func_0040762A());
    strcat((char *)(int)local_100a, "cd/disc_us.lgp");
    if (!func_00674C31((char *)(int)local_100a, 16)) {
        sprintf((int)local_200o, (int)"Failed to load: %s\n", (int)local_100a);
        func_006648F0((char *)(int)local_200o);
    }
    func_00673C5A(0);
    func_00673D06(4, (S_00673C7E_8 *)(int)local_27Cl);
    local_238i = 1;
    local_234f = 16;
    local_230g = 0;
    local_258j = (int)D_00991C44;
    if (local_284k == 2) {
        local_22Ch |= 1;
        local_228e = -0xebebec;
        func_00673D79(4, (S_00673C7E_8 *)(int)local_27Cl);
        for (local_208a = 0; local_208a < 6; local_208a++) {
            local_280l = D_007B0670[local_208a];
            D_00991C00[local_208a] = (int)func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_27Cl, (char *)local_280l, local_204b->f910);
        }
    } else {
        local_22Ch |= 1;
        local_228e = -0xebebec;
        func_00673D79(4, (S_00673C7E_8 *)(int)local_27Cl);
        for (local_208a = 0; local_208a < 2; local_208a++) {
            local_280l = D_007B0688[local_208a];
            D_00991C18[local_208a] = (int)func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_27Cl, (char *)local_280l, local_204b->f910);
        }
    }
    local_20Cg |= 0x4000;
    func_00673D79(0, (S_00673C7E_8 *)(int)local_27Cl);
    D_00991C20 = func_00670A6F(0, 8, (S_00673C7E_8 *)(int)local_27Cl, 0, local_204b->f910);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00406367 ff7 func_00406367 */
void func_00406367(void)
{
    int local_4i;

    local_4i = func_00404D80();
    D_00991C3C = 1;
    D_00991C34 = 1;
    D_00991C28 = 0;
    D_00991C40 = 0;
    D_007B0668 = 255;
    if (!local_4i) {
        D_00991C2C = 0;
        D_00991C38 = 0;
        D_00991C30 = 320;
        D_00991C24 = 240;
    } else if (local_4i == 1) {
        D_00991C2C = 160;
        D_00991C38 = 120;
        D_00991C30 = 320;
        D_00991C24 = 240;
    } else {
        D_00991C2C = 0;
        D_00991C38 = 0;
        D_00991C30 = 640;
        D_00991C24 = 480;
    }
    func_004060D1();
}

/* @draft 0x00406436 ff7 func_00406436 */
void func_00406436(void)
{
    int local_4i;

    func_00736F40(193, 60, 0, 0, 0, 0, 0, 0, 0);
    func_006B7471();
    for (local_4i = 0; local_4i < 6; local_4i++) {
        func_00670A45((int *)((int)&D_00991C00[0] + local_4i * 4));
    }
    func_00670A45(&D_00991C18[0]);
    func_00670A45((int *)&D_00991C1C);
    func_00670A45((int *)&D_00991C20);
    D_00CB2439 = 0;
    D_00CB108C = 27;
    D_00CB2434 = 26;
    func_0067563D(16);
}

/* @draft 0x004064D7 ff7 func_004064D7 */
void func_004064D7(S_0040AA70_m8 *arg0)
{
    int local_34k;
    int local_30;
    int local_2Cl;
    int local_28g;
    int local_24d;
    int local_20e;
    int local_1Cf[2];
    int local_14p;
    int local_10a;
    int local_Cj;
    int local_8h;
    int local_4i;

    local_24d = func_00404D80();
    func_00666863(arg0);
    func_00666880(arg0);
    local_2Cl = 0;
    local_30 = 0;
    local_34k = 0;
    local_28g = 0x3f800000;
    func_0066022C((int)&local_34k, arg0);
    func_006600F6(arg0);
    local_20e = 0;
    func_0066070A(2, 0, arg0);
    if (func_00660990(local_20e, arg0)) {
        if (local_24d == 2) {
            func_0040560D();
            func_0066E00A((S_00428FFC_mC *)D_00991C00[0], arg0);
            func_0066E00A(D_00991C04, arg0);
            func_0066E00A(D_00991C08, arg0);
            func_0066E00A(D_00991C0C, arg0);
            func_0066E00A(D_00991C10, arg0);
            func_0066E00A(D_00991C14, arg0);
        } else if (!local_24d) {
            func_00404F83();
            func_0066E00A((S_00428FFC_mC *)D_00991C18[0], arg0);
            func_0066E00A(D_00991C1C, arg0);
        } else if (local_24d == 1) {
            func_004052C8();
            func_0066E00A((S_00428FFC_mC *)D_00991C18[0], arg0);
            func_0066E00A(D_00991C1C, arg0);
        }
        func_0041A18E(0);
        if (func_0041AAE4(-1)) {
            D_00991C28 = 1;
        }
        if (D_00991C28 && D_00991C34) {
            func_00404E00(D_00991C40);
            func_00660965(1, arg0);
            func_0066E00A(D_00991C20, arg0);
            D_00991C40 += 51;
            if (D_00991C40 > 255) {
                D_00991C34 = 0;
                local_14p = (int)func_00408EE6;
                local_Cj = (int)func_00409026;
                local_8h = (int)func_00409D31;
                local_4i = (int)func_00409D79;
                local_10a = (int)func_00409007;
                func_006667B2((int)local_1Cf, arg0);
            }
        }
        if (D_00991C3C) {
            func_00404E00(D_007B0668);
            func_00660965(1, arg0);
            func_0066E00A(D_00991C20, arg0);
            D_007B0668 -= 51;
            if (D_007B0668 <= 51) {
                D_00991C3C = 0;
            }
        }
        func_006609BB(arg0);
    }
}

/* WHAT IT DOES: Takes a typed character while the disc screen is up, and does nothing with it.
 * HOW: Only message 258 (a character) is looked at. The byte goes through a switch that has a
 *      label but no code. That it has one shows in the code, as the switch keeps the byte as a
 *      byte. The value of the label does not show: 27 stands in for it.
 * Entry: the message number, the byte.
 * Exit: nothing. */
/* @implements 0x00406770 ff7 func_00406770 */
void func_00406770(int arg0, u8 arg1)
{
    u8 local_4i;

    switch (arg0) {
    case 258:
        local_4i = arg1;
        switch (local_4i) {
        case 27:
            break;
        }
    }
}

/* @draft 0x00406797 ff7 func_00406797 */
void func_00406797(void)
{
}
