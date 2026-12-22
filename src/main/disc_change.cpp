#include "game.h"

/* @draft 0x00402EF0 ff7 func_00402EF0 */
void func_00402EF0(u8 arg0)
{
    S_00402EF0_m18 *local_18;
    S_00402EF0_m14 *local_14g;
    S_00402EF0_m10 *local_10e;
    S_00428FFC_mC *local_Cg;
    S_00428FFC_mC *local_8g;
    int local_4i[1];

    *(u8 *)local_4i = 0;
    *(u8 *)((char *)local_4i + 1) = local_4i[0];
    *(u8 *)((char *)local_4i + 2) = *(u8 *)((char *)local_4i + 1);
    *(u8 *)((char *)local_4i + 3) = arg0;
    local_8g = 0;
    if (func_0066DC3B(1, D_00991BE0)) {
        local_Cg = D_00991BE0->f70;
        local_Cg->f00 = (float)D_00991BB4;
        local_Cg->f04 = (float)D_00991BEC;
        *(int *)((char *)local_Cg + 8) = (int)local_8g;
        local_Cg->f0C = 1.0f;
        *(int *)((char *)local_Cg + 16) = local_4i[0];
        local_Cg->f14 = -1.7014118e+38f;
        local_10e = (S_00402EF0_m10 *)((int)D_00991BE0->f70 + 32);
        local_10e->f00 = (float)D_00991BB4;
        local_10e->f04 = (float)D_00991BEC + (float)D_00991BB0;
        local_10e->f08 = local_8g;
        local_10e->f0C = 0x3f800000;
        local_10e->f10 = (S_00428FFC_mC *)local_4i[0];
        local_10e->f14 = -0x1000000;
        local_14g = (S_00402EF0_m14 *)((int)D_00991BE0->f70 + 64);
        local_14g->f00 = (float)D_00991BB4 + (float)D_00991BB8;
        local_14g->f04 = (float)D_00991BEC;
        local_14g->f08 = local_8g;
        local_14g->f0C = 0x3f800000;
        local_14g->f10 = (S_00428FFC_mC *)local_4i[0];
        local_14g->f14 = -0x1000000;
        local_18 = (S_00402EF0_m18 *)((int)D_00991BE0->f70 + 96);
        local_18->f00 = (float)D_00991BB4 + (float)D_00991BB8;
        local_18->f04 = (float)D_00991BEC + (float)D_00991BB0;
        local_18->f08 = local_8g;
        local_18->f0C = 0x3f800000;
        local_18->f10 = (S_00428FFC_mC *)local_4i[0];
        local_18->f14 = -0x1000000;
    }
}

/* @draft 0x00403073 ff7 func_00403073 */
void func_00403073(void)
{
    S_00403073_m34 *local_34k;
    S_00403073_m30 *local_30;
    S_00403073_m2C *local_2Cl;
    S_00428FFC_mC *local_28f;
    S_00403073_m24 *local_24d;
    S_00403073_m20 *local_20e;
    S_00403073_m1C *local_1Ce;
    S_00428FFC_mC *local_18c;
    float local_14a;
    float local_10n;
    float local_Cj;
    float local_8h;
    int local_4i;

    local_8h = 0.0f;
    local_Cj = 0.0f;
    local_10n = 0.78125f;
    local_14a = 0.5859375f;
    local_4i = 0x3c23d70a;
    if (func_0066DC3B(1, D_00991BD8)) {
        local_18c = D_00991BD8->f70;
        local_18c->f00 = 60.0f;
        local_18c->f04 = 8.0f;
        *(int *)((char *)local_18c + 8) = local_4i;
        local_18c->f0C = 1.0f;
        local_18c->f10 = -2.3509886e-38f;
        local_18c->f14 = -1.7014118e+38f;
        local_18c->f18 = local_8h;
        local_18c->f1C = local_Cj;
        local_1Ce = (S_00403073_m1C *)((int)D_00991BD8->f70 + 32);
        local_1Ce->f00 = 0x42700000;
        local_1Ce->f04 = 0x431e0000;
        local_1Ce->f08 = local_4i;
        local_1Ce->f0C = 0x3f800000;
        local_1Ce->f10 = -0x7f000001;
        local_1Ce->f14 = -0x1000000;
        local_1Ce->f18 = (S_00428FFC_mC *)*(int *)&local_8h;
        local_1Ce->f1C = local_Cj + local_14a;
        local_20e = (S_00403073_m20 *)((int)D_00991BD8->f70 + 64);
        local_20e->f00 = 0x43820000;
        local_20e->f04 = 0x41000000;
        local_20e->f08 = local_4i;
        local_20e->f0C = 0x3f800000;
        local_20e->f10 = -0x7f000001;
        local_20e->f14 = -0x1000000;
        local_20e->f18 = local_8h + local_10n;
        local_20e->f1C = (S_00428FFC_mC *)*(int *)&local_Cj;
        local_24d = (S_00403073_m24 *)((int)D_00991BD8->f70 + 96);
        local_24d->f00 = 0x43820000;
        local_24d->f04 = 0x431e0000;
        local_24d->f08 = local_4i;
        local_24d->f0C = 0x3f800000;
        local_24d->f10 = -0x7f000001;
        local_24d->f14 = -0x1000000;
        local_24d->f18 = local_8h + local_10n;
        local_24d->f1C = local_Cj + local_14a;
    }
    local_14a = 0.578125f;
    if (func_0066DC3B(1, D_00991BDC)) {
        local_28f = D_00991BDC->f70;
        local_28f->f00 = 60.0f;
        local_28f->f04 = 158.0f;
        *(int *)((char *)local_28f + 8) = local_4i;
        local_28f->f0C = 1.0f;
        local_28f->f10 = -2.3509886e-38f;
        local_28f->f14 = -1.7014118e+38f;
        local_28f->f18 = local_8h;
        local_28f->f1C = local_Cj;
        local_2Cl = (S_00403073_m2C *)((int)D_00991BDC->f70 + 32);
        local_2Cl->f00 = 0x42700000;
        local_2Cl->f04 = 0x43680000;
        local_2Cl->f08 = local_4i;
        local_2Cl->f0C = 0x3f800000;
        local_2Cl->f10 = -0x7f000001;
        local_2Cl->f14 = -0x1000000;
        local_2Cl->f18 = (S_00428FFC_mC *)*(int *)&local_8h;
        local_2Cl->f1C = local_Cj + local_14a;
        local_30 = (S_00403073_m30 *)((int)D_00991BDC->f70 + 64);
        local_30->f00 = 0x43820000;
        local_30->f04 = 0x431e0000;
        local_30->f08 = local_4i;
        local_30->f0C = 0x3f800000;
        local_30->f10 = -0x7f000001;
        local_30->f14 = -0x1000000;
        local_30->f18 = local_8h + local_10n;
        local_30->f1C = (S_00428FFC_mC *)*(int *)&local_Cj;
        local_34k = (S_00403073_m34 *)((int)D_00991BDC->f70 + 96);
        local_34k->f00 = 0x43820000;
        local_34k->f04 = 0x43680000;
        local_34k->f08 = local_4i;
        local_34k->f0C = 0x3f800000;
        local_34k->f10 = -0x7f000001;
        local_34k->f14 = -0x1000000;
        local_34k->f18 = local_8h + local_10n;
        local_34k->f1C = local_Cj + local_14a;
    }
}

/* @draft 0x004033BF ff7 func_004033BF */
void func_004033BF(void)
{
    S_004033BF_m34 *local_34k;
    S_004033BF_m30 *local_30;
    S_004033BF_m2C *local_2Cl;
    S_00428FFC_mC *local_28f;
    S_004033BF_m24 *local_24d;
    S_004033BF_m20 *local_20e;
    S_004033BF_m1C *local_1Ce;
    S_00428FFC_mC *local_18c;
    float local_14a;
    float local_10n;
    float local_Cj;
    float local_8h;
    int local_4i;

    local_8h = 0.0f;
    local_Cj = 0.0f;
    local_10n = 0.78125f;
    local_14a = 0.5859375f;
    local_4i = 0x3c23d70a;
    if (func_0066DC3B(1, D_00991BD8)) {
        local_18c = D_00991BD8->f70;
        local_18c->f00 = 220.0f;
        local_18c->f04 = 128.0f;
        *(int *)((char *)local_18c + 8) = local_4i;
        local_18c->f0C = 1.0f;
        local_18c->f10 = -2.3509886e-38f;
        local_18c->f14 = -1.7014118e+38f;
        local_18c->f18 = local_8h;
        local_18c->f1C = local_Cj;
        local_1Ce = (S_004033BF_m1C *)((int)D_00991BD8->f70 + 32);
        local_1Ce->f00 = 0x435c0000;
        local_1Ce->f04 = 0x438b0000;
        local_1Ce->f08 = local_4i;
        local_1Ce->f0C = 0x3f800000;
        local_1Ce->f10 = -0x7f000001;
        local_1Ce->f14 = -0x1000000;
        local_1Ce->f18 = (S_00428FFC_mC *)*(int *)&local_8h;
        local_1Ce->f1C = local_Cj + local_14a;
        local_20e = (S_004033BF_m20 *)((int)D_00991BD8->f70 + 64);
        local_20e->f00 = 0x43d20000;
        local_20e->f04 = 0x43000000;
        local_20e->f08 = local_4i;
        local_20e->f0C = 0x3f800000;
        local_20e->f10 = -0x7f000001;
        local_20e->f14 = -0x1000000;
        local_20e->f18 = local_8h + local_10n;
        local_20e->f1C = (S_00428FFC_mC *)*(int *)&local_Cj;
        local_24d = (S_004033BF_m24 *)((int)D_00991BD8->f70 + 96);
        local_24d->f00 = 0x43d20000;
        local_24d->f04 = 0x438b0000;
        local_24d->f08 = local_4i;
        local_24d->f0C = 0x3f800000;
        local_24d->f10 = -0x7f000001;
        local_24d->f14 = -0x1000000;
        local_24d->f18 = local_8h + local_10n;
        local_24d->f1C = local_Cj + local_14a;
    }
    local_14a = 0.578125f;
    if (func_0066DC3B(1, D_00991BDC)) {
        local_28f = D_00991BDC->f70;
        local_28f->f00 = 220.0f;
        local_28f->f04 = 278.0f;
        *(int *)((char *)local_28f + 8) = local_4i;
        local_28f->f0C = 1.0f;
        local_28f->f10 = -2.3509886e-38f;
        local_28f->f14 = -1.7014118e+38f;
        local_28f->f18 = local_8h;
        local_28f->f1C = local_Cj;
        local_2Cl = (S_004033BF_m2C *)((int)D_00991BDC->f70 + 32);
        local_2Cl->f00 = 0x435c0000;
        local_2Cl->f04 = 0x43b00000;
        local_2Cl->f08 = local_4i;
        local_2Cl->f0C = 0x3f800000;
        local_2Cl->f10 = -0x7f000001;
        local_2Cl->f14 = -0x1000000;
        local_2Cl->f18 = (S_00428FFC_mC *)*(int *)&local_8h;
        local_2Cl->f1C = local_Cj + local_14a;
        local_30 = (S_004033BF_m30 *)((int)D_00991BDC->f70 + 64);
        local_30->f00 = 0x43d20000;
        local_30->f04 = 0x438b0000;
        local_30->f08 = local_4i;
        local_30->f0C = 0x3f800000;
        local_30->f10 = -0x7f000001;
        local_30->f14 = -0x1000000;
        local_30->f18 = local_8h + local_10n;
        local_30->f1C = (S_00428FFC_mC *)*(int *)&local_Cj;
        local_34k = (S_004033BF_m34 *)((int)D_00991BDC->f70 + 96);
        local_34k->f00 = 0x43d20000;
        local_34k->f04 = 0x43b00000;
        local_34k->f08 = local_4i;
        local_34k->f0C = 0x3f800000;
        local_34k->f10 = -0x7f000001;
        local_34k->f14 = -0x1000000;
        local_34k->f18 = local_8h + local_10n;
        local_34k->f1C = local_Cj + local_14a;
    }
}

/* @draft 0x0040370B ff7 func_0040370B */
void func_0040370B(void)
{
    S_0040370B_m78 *local_78h;
    S_0040370B_m74 *local_74j;
    S_0040370B_m70 *local_70j;
    S_00428FFC_mC *local_6Cj;
    S_0040370B_m68 *local_68g;
    S_0040370B_m64 *local_64h;
    S_0040370B_m60 *local_60h;
    S_00428FFC_mC *local_5Ch;
    S_0040370B_m58 *local_58e;
    S_0040370B_m54 *local_54f;
    S_0040370B_m50 *local_50f;
    S_00428FFC_mC *local_4Cf;
    S_0040370B_m48 *local_48c;
    S_0040370B_m44 *local_44d;
    S_0040370B_m40 *local_40e;
    S_00428FFC_mC *local_3Ce;
    S_0040370B_m38 *local_38b;
    S_0040370B_m34 *local_34c;
    S_0040370B_m30 *local_30p;
    S_00428FFC_mC *local_2Cc;
    S_0040370B_m28 *local_28a;
    S_0040370B_m24 *local_24a;
    S_0040370B_m20 *local_20n;
    S_00428FFC_mC *local_1Ca;
    float local_18o;
    float local_14o;
    float local_10l;
    float local_Ck;
    int local_8i;
    int local_4i;

    local_4i = 24;
    local_Ck = 0.0f;
    local_10l = 0.0f;
    local_14o = 1.0f;
    local_18o = 1.0f;
    local_8i = 0x3c23d70a;
    if (func_0066DC3B(1, D_00991BC0)) {
        local_1Ca = D_00991BC0->f70;
        local_1Ca->f00 = 120.0f;
        local_1Ca->f04 = (float)local_4i;
        *(int *)((char *)local_1Ca + 8) = local_8i;
        local_1Ca->f0C = 1.0f;
        local_1Ca->f10 = -2.3509886e-38f;
        local_1Ca->f14 = -1.7014118e+38f;
        local_1Ca->f18 = local_Ck;
        local_1Ca->f1C = local_10l;
        local_20n = (S_0040370B_m20 *)((int)D_00991BC0->f70 + 32);
        local_20n->f00 = 0x42f00000;
        local_20n->f04 = (float)local_4i + 256.0f;
        local_20n->f08 = local_8i;
        local_20n->f0C = 0x3f800000;
        local_20n->f10 = -0x7f000001;
        local_20n->f14 = -0x1000000;
        local_20n->f18 = (S_00428FFC_mC *)*(int *)&local_Ck;
        local_20n->f1C = local_10l + local_18o;
        local_24a = (S_0040370B_m24 *)((int)D_00991BC0->f70 + 64);
        local_24a->f00 = 0x43bc0000;
        local_24a->f04 = (float)local_4i;
        local_24a->f08 = local_8i;
        local_24a->f0C = 0x3f800000;
        local_24a->f10 = -0x7f000001;
        local_24a->f14 = -0x1000000;
        local_24a->f18 = local_Ck + local_14o;
        local_24a->f1C = (S_00428FFC_mC *)*(int *)&local_10l;
        local_28a = (S_0040370B_m28 *)((int)D_00991BC0->f70 + 96);
        local_28a->f00 = 0x43bc0000;
        local_28a->f04 = (float)local_4i + 256.0f;
        local_28a->f08 = local_8i;
        local_28a->f0C = 0x3f800000;
        local_28a->f10 = -0x7f000001;
        local_28a->f14 = -0x1000000;
        local_28a->f18 = local_Ck + local_14o;
        local_28a->f1C = local_10l + local_18o;
    }
    local_14o = 0.5625f;
    if (func_0066DC3B(1, D_00991BC4)) {
        local_2Cc = D_00991BC4->f70;
        local_2Cc->f00 = 376.0f;
        local_2Cc->f04 = (float)local_4i;
        *(int *)((char *)local_2Cc + 8) = local_8i;
        local_2Cc->f0C = 1.0f;
        local_2Cc->f10 = -2.3509886e-38f;
        local_2Cc->f14 = -1.7014118e+38f;
        local_2Cc->f18 = local_Ck;
        local_2Cc->f1C = local_10l;
        local_30p = (S_0040370B_m30 *)((int)D_00991BC4->f70 + 32);
        local_30p->f00 = 0x43bc0000;
        local_30p->f04 = (float)local_4i + 256.0f;
        local_30p->f08 = local_8i;
        local_30p->f0C = 0x3f800000;
        local_30p->f10 = -0x7f000001;
        local_30p->f14 = -0x1000000;
        local_30p->f18 = (S_00428FFC_mC *)*(int *)&local_Ck;
        local_30p->f1C = local_10l + local_18o;
        local_34c = (S_0040370B_m34 *)((int)D_00991BC4->f70 + 64);
        local_34c->f00 = 0x44020000;
        local_34c->f04 = (float)local_4i;
        local_34c->f08 = local_8i;
        local_34c->f0C = 0x3f800000;
        local_34c->f10 = -0x7f000001;
        local_34c->f14 = -0x1000000;
        local_34c->f18 = local_Ck + local_14o;
        local_34c->f1C = (S_00428FFC_mC *)*(int *)&local_10l;
        local_38b = (S_0040370B_m38 *)((int)D_00991BC4->f70 + 96);
        local_38b->f00 = 0x44020000;
        local_38b->f04 = (float)local_4i + 256.0f;
        local_38b->f08 = local_8i;
        local_38b->f0C = 0x3f800000;
        local_38b->f10 = -0x7f000001;
        local_38b->f14 = -0x1000000;
        local_38b->f18 = local_Ck + local_14o;
        local_38b->f1C = local_10l + local_18o;
    }
    local_18o = 0.6875f;
    local_14o = 1.0f;
    if (func_0066DC3B(1, D_00991BC8)) {
        local_3Ce = D_00991BC8->f70;
        local_3Ce->f00 = 120.0f;
        local_3Ce->f04 = (float)local_4i + 256.0f;
        *(int *)((char *)local_3Ce + 8) = local_8i;
        local_3Ce->f0C = 1.0f;
        local_3Ce->f10 = -2.3509886e-38f;
        local_3Ce->f14 = -1.7014118e+38f;
        local_3Ce->f18 = local_Ck;
        local_3Ce->f1C = local_10l;
        local_40e = (S_0040370B_m40 *)((int)D_00991BC8->f70 + 32);
        local_40e->f00 = 0x42f00000;
        local_40e->f04 = (float)local_4i + 256.0f + 44.0f;
        local_40e->f08 = local_8i;
        local_40e->f0C = 0x3f800000;
        local_40e->f10 = -0x7f000001;
        local_40e->f14 = -0x1000000;
        local_40e->f18 = (S_00428FFC_mC *)*(int *)&local_Ck;
        local_40e->f1C = local_10l + local_18o;
        local_44d = (S_0040370B_m44 *)((int)D_00991BC8->f70 + 64);
        local_44d->f00 = 0x43bc0000;
        local_44d->f04 = (float)local_4i + 256.0f;
        local_44d->f08 = local_8i;
        local_44d->f0C = 0x3f800000;
        local_44d->f10 = -0x7f000001;
        local_44d->f14 = -0x1000000;
        local_44d->f18 = local_Ck + local_14o;
        local_44d->f1C = (S_00428FFC_mC *)*(int *)&local_10l;
        local_48c = (S_0040370B_m48 *)((int)D_00991BC8->f70 + 96);
        local_48c->f00 = 0x43bc0000;
        local_48c->f04 = (float)local_4i + 256.0f + 44.0f;
        local_48c->f08 = local_8i;
        local_48c->f0C = 0x3f800000;
        local_48c->f10 = -0x7f000001;
        local_48c->f14 = -0x1000000;
        local_48c->f18 = local_Ck + local_14o;
        local_48c->f1C = local_10l + local_18o;
    }
    local_14o = 0.5625f;
    if (func_0066DC3B(1, D_00991BCC)) {
        local_4Cf = D_00991BCC->f70;
        local_4Cf->f00 = 376.0f;
        local_4Cf->f04 = (float)local_4i + 256.0f;
        *(int *)((char *)local_4Cf + 8) = local_8i;
        local_4Cf->f0C = 1.0f;
        local_4Cf->f10 = -2.3509886e-38f;
        local_4Cf->f14 = -1.7014118e+38f;
        local_4Cf->f18 = local_Ck;
        local_4Cf->f1C = local_10l;
        local_50f = (S_0040370B_m50 *)((int)D_00991BCC->f70 + 32);
        local_50f->f00 = 0x43bc0000;
        local_50f->f04 = (float)local_4i + 256.0f + 44.0f;
        local_50f->f08 = local_8i;
        local_50f->f0C = 0x3f800000;
        local_50f->f10 = -0x7f000001;
        local_50f->f14 = -0x1000000;
        local_50f->f18 = (S_00428FFC_mC *)*(int *)&local_Ck;
        local_50f->f1C = local_10l + local_18o;
        local_54f = (S_0040370B_m54 *)((int)D_00991BCC->f70 + 64);
        local_54f->f00 = 0x44020000;
        local_54f->f04 = (float)local_4i + 256.0f;
        local_54f->f08 = local_8i;
        local_54f->f0C = 0x3f800000;
        local_54f->f10 = -0x7f000001;
        local_54f->f14 = -0x1000000;
        local_54f->f18 = local_Ck + local_14o;
        local_54f->f1C = (S_00428FFC_mC *)*(int *)&local_10l;
        local_58e = (S_0040370B_m58 *)((int)D_00991BCC->f70 + 96);
        local_58e->f00 = 0x44020000;
        local_58e->f04 = (float)local_4i + 256.0f + 44.0f;
        local_58e->f08 = local_8i;
        local_58e->f0C = 0x3f800000;
        local_58e->f10 = -0x7f000001;
        local_58e->f14 = -0x1000000;
        local_58e->f18 = local_Ck + local_14o;
        local_58e->f1C = local_10l + local_18o;
    }
    local_18o = 0.578125f;
    local_14o = 1.0f;
    if (func_0066DC3B(1, D_00991BD0)) {
        local_5Ch = D_00991BD0->f70;
        local_5Ch->f00 = 120.0f;
        local_5Ch->f04 = (float)local_4i + 300.0f;
        *(int *)((char *)local_5Ch + 8) = local_8i;
        local_5Ch->f0C = 1.0f;
        local_5Ch->f10 = -2.3509886e-38f;
        local_5Ch->f14 = -1.7014118e+38f;
        local_5Ch->f18 = local_Ck;
        local_5Ch->f1C = local_10l;
        local_60h = (S_0040370B_m60 *)((int)D_00991BD0->f70 + 32);
        local_60h->f00 = 0x42f00000;
        local_60h->f04 = (float)local_4i + 300.0f + 148.0f;
        local_60h->f08 = local_8i;
        local_60h->f0C = 0x3f800000;
        local_60h->f10 = -0x7f000001;
        local_60h->f14 = -0x1000000;
        local_60h->f18 = (S_00428FFC_mC *)*(int *)&local_Ck;
        local_60h->f1C = local_10l + local_18o;
        local_64h = (S_0040370B_m64 *)((int)D_00991BD0->f70 + 64);
        local_64h->f00 = 0x43bc0000;
        local_64h->f04 = (float)local_4i + 300.0f;
        local_64h->f08 = local_8i;
        local_64h->f0C = 0x3f800000;
        local_64h->f10 = -0x7f000001;
        local_64h->f14 = -0x1000000;
        local_64h->f18 = local_Ck + local_14o;
        local_64h->f1C = (S_00428FFC_mC *)*(int *)&local_10l;
        local_68g = (S_0040370B_m68 *)((int)D_00991BD0->f70 + 96);
        local_68g->f00 = 0x43bc0000;
        local_68g->f04 = (float)local_4i + 300.0f + 148.0f;
        local_68g->f08 = local_8i;
        local_68g->f0C = 0x3f800000;
        local_68g->f10 = -0x7f000001;
        local_68g->f14 = -0x1000000;
        local_68g->f18 = local_Ck + local_14o;
        local_68g->f1C = local_10l + local_18o;
    }
    local_14o = 0.5625f;
    if (func_0066DC3B(1, D_00991BD4)) {
        local_6Cj = D_00991BD4->f70;
        local_6Cj->f00 = 376.0f;
        local_6Cj->f04 = (float)local_4i + 300.0f;
        *(int *)((char *)local_6Cj + 8) = local_8i;
        local_6Cj->f0C = 1.0f;
        local_6Cj->f10 = -2.3509886e-38f;
        local_6Cj->f14 = -1.7014118e+38f;
        local_6Cj->f18 = local_Ck;
        local_6Cj->f1C = local_10l;
        local_70j = (S_0040370B_m70 *)((int)D_00991BD4->f70 + 32);
        local_70j->f00 = 0x43bc0000;
        local_70j->f04 = (float)local_4i + 300.0f + 148.0f;
        local_70j->f08 = local_8i;
        local_70j->f0C = 0x3f800000;
        local_70j->f10 = -0x7f000001;
        local_70j->f14 = -0x1000000;
        local_70j->f18 = (S_00428FFC_mC *)*(int *)&local_Ck;
        local_70j->f1C = local_10l + local_18o;
        local_74j = (S_0040370B_m74 *)((int)D_00991BD4->f70 + 64);
        local_74j->f00 = 0x44020000;
        local_74j->f04 = (float)local_4i + 300.0f;
        local_74j->f08 = local_8i;
        local_74j->f0C = 0x3f800000;
        local_74j->f10 = -0x7f000001;
        local_74j->f14 = -0x1000000;
        local_74j->f18 = local_Ck + local_14o;
        local_74j->f1C = (S_00428FFC_mC *)*(int *)&local_10l;
        local_78h = (S_0040370B_m78 *)((int)D_00991BD4->f70 + 96);
        local_78h->f00 = 0x44020000;
        local_78h->f04 = (float)local_4i + 300.0f + 148.0f;
        local_78h->f08 = local_8i;
        local_78h->f0C = 0x3f800000;
        local_78h->f10 = -0x7f000001;
        local_78h->f14 = -0x1000000;
        local_78h->f18 = local_Ck + local_14o;
        local_78h->f1C = local_10l + local_18o;
    }
}

/* @draft 0x0040414A ff7 func_0040414A */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0040414A(void)
{
    int local_288k;
    int local_284l;
    u32 local_280i;
    int local_27Cm[9];
    int local_258g;
    int unused_254l[7];
    int local_238;
    int local_234g;
    int local_230d;
    int local_22Ci;
    int local_228;
    int unused_224c[6];
    int local_20Cd;
    int local_208b;
    S_0040AA70_m8 *local_204o;
    int local_200p[64];
    int local_100a[64];

    local_204o = func_00675C8B();
    local_288k = func_00404D80();
    local_280i = func_0040AC44();
    local_208b = local_280i % 9;
    strcpy((char *)(int)local_100a, (char *)func_0040762A());
    strcat((char *)(int)local_100a, "cd/disc_us.lgp");
    if (!func_00674C31((char *)(int)local_100a, 16)) {
        sprintf((int)local_200p, (int)"Failed to load: %s\n", (int)local_100a);
        func_006648F0((char *)(int)local_200p);
    }
    func_00673C5A(0);
    func_00673D06(4, (S_00673C7E_8 *)(int)local_27Cm);
    local_238 = 1;
    local_234g = 16;
    local_230d = 0;
    local_258g = (int)D_00991BF8;
    if (local_288k == 2) {
        local_208b *= 4;
        func_00673D79(4, (S_00673C7E_8 *)(int)local_27Cm);
        local_284l = D_007B02A8[local_208b];
        local_208b++;
        D_00991BC0 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_27Cm, (char *)local_284l, local_204o->f910);
        local_284l = D_007B02A8[local_208b];
        local_208b++;
        D_00991BC4 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_27Cm, (char *)local_284l, local_204o->f910);
        local_284l = D_007B02A8[local_208b];
        local_208b++;
        D_00991BC8 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_27Cm, (char *)local_284l, local_204o->f910);
        local_284l = D_007B02A8[local_208b];
        local_208b++;
        D_00991BCC = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_27Cm, (char *)local_284l, local_204o->f910);
        local_22Ci |= 1;
        local_228 = -0xebebec;
        if (D_00DB21C4 == 1) {
            local_284l = D_007B0280;
            D_00991BD0 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_27Cm, (char *)local_284l, local_204o->f910);
            local_284l = D_007B0284;
            D_00991BD4 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_27Cm, (char *)local_284l, local_204o->f910);
        } else if (D_00DB21C4 == 2) {
            local_284l = D_007B0288;
            D_00991BD0 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_27Cm, (char *)local_284l, local_204o->f910);
            local_284l = D_007B028C;
            D_00991BD4 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_27Cm, (char *)local_284l, local_204o->f910);
        } else if (D_00DB21C4 == 3) {
            local_284l = D_007B0290;
            D_00991BD0 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_27Cm, (char *)local_284l, local_204o->f910);
            local_284l = D_007B0294;
            D_00991BD4 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_27Cm, (char *)local_284l, local_204o->f910);
        }
    } else {
        func_00673D79(4, (S_00673C7E_8 *)(int)local_27Cm);
        local_284l = D_007B0338[local_208b];
        D_00991BD8 = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_27Cm, (char *)local_284l, local_204o->f910);
        if (D_00DB21C4 == 1) {
            local_284l = D_007B0298;
        } else if (D_00DB21C4 == 2) {
            local_284l = D_007B029C;
        } else if (D_00DB21C4 == 3) {
            local_284l = D_007B02A0;
        }
        D_00991BDC = func_00670A6F(1, 12, (S_00673C7E_8 *)(int)local_27Cm, (char *)local_284l, local_204o->f910);
    }
    local_20Cd |= 0x4000;
    func_00673D79(0, (S_00673C7E_8 *)(int)local_27Cm);
    D_00991BE0 = func_00670A6F(0, 8, (S_00673C7E_8 *)(int)local_27Cm, 0, local_204o->f910);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00404688 ff7 func_00404688 */
void func_00404688(void)
{
    int local_4i;

    local_4i = func_00404D80();
    strncpy((int)D_00991BA8, (int)D_00991D70, 2);
    D_00991BF0 = 1;
    D_00991BE4 = 1;
    D_00991BAC = 1;
    D_00991BF4 = 0;
    D_007B0278 = 255;
    if (!local_4i) {
        D_00991BB4 = 0;
        D_00991BEC = 0;
        D_00991BB8 = 320;
        D_00991BB0 = 240;
    } else if (local_4i == 1) {
        D_00991BB4 = 160;
        D_00991BEC = 120;
        D_00991BB8 = 320;
        D_00991BB0 = 240;
    } else {
        D_00991BB4 = 0;
        D_00991BEC = 0;
        D_00991BB8 = 640;
        D_00991BB0 = 480;
    }
    func_0040414A();
}

/* @draft 0x0040476C ff7 func_0040476C */
void func_0040476C(void)
{
    int local_4i;

    func_004081FF();
    for (local_4i = 0; local_4i < 6; local_4i++) {
        func_00670A45((int *)((int)&D_00991BC0 + local_4i * 4));
    }
    func_00670A45((int *)&D_00991BD8);
    func_00670A45((int *)&D_00991BDC);
    func_00670A45((int *)&D_00991BE0);
    D_00CB108C = D_00CB2434;
    D_00CB2434 = 12;
    func_0067563D(16);
    D_00991BAC = 0;
}

/* @draft 0x004047F6 ff7 func_004047F6 */
void func_004047F6(S_0040AA70_m8 *arg0)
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
            func_0040370B();
            func_0066E00A(D_00991BC0, arg0);
            func_0066E00A(D_00991BC4, arg0);
            func_0066E00A(D_00991BC8, arg0);
            func_0066E00A(D_00991BCC, arg0);
            func_0066E00A(D_00991BD0, arg0);
            func_0066E00A(D_00991BD4, arg0);
        } else if (!local_24d) {
            func_00403073();
            func_0066E00A(D_00991BD8, arg0);
            func_0066E00A(D_00991BDC, arg0);
        } else if (local_24d == 1) {
            func_004033BF();
            func_0066E00A(D_00991BD8, arg0);
            func_0066E00A(D_00991BDC, arg0);
        }
        if (func_00404A7D() == D_00DB21C4 && D_00991BE4) {
            func_00402EF0(D_00991BF4);
            func_00660965(1, arg0);
            func_0066E00A(D_00991BE0, arg0);
            D_00991BF4 += 51;
            if (D_00991BF4 > 255) {
                D_00991BE4 = 0;
                local_14p = (int)func_00408EE6;
                local_Cj = (int)func_00409026;
                local_8h = (int)func_00409D31;
                local_4i = (int)func_00409D79;
                local_10a = (int)func_00409007;
                func_006667B2((int)local_1Cf, arg0);
            }
        }
        if (D_00991BF0) {
            func_00402EF0(D_007B0278);
            func_00660965(1, arg0);
            func_0066E00A(D_00991BE0, arg0);
            D_007B0278 -= 51;
            if (D_007B0278 <= 0) {
                D_00991BF0 = 0;
            }
        }
        func_006609BB(arg0);
    }
}

/* @draft 0x00404A73 ff7 func_00404A73 */
void func_00404A73(void)
{
}

/* @draft 0x00404A78 ff7 func_00404A78 */
void func_00404A78(void)
{
}

/* @draft 0x00404A7D ff7 func_00404A7D */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00404A7D(void)
{
    int unused_304m[64];
    int local_204c[128];
    int local_4i;

    D_00991BE8 = 0;
    strncpy((int)D_00991BA8, (int)D_00991D70, 2);
    SetErrorMode(1);
    local_4i = GetVolumeInformationA((int)D_00991D70, (int)local_204c, 256, 0, 0, 0, 0, 0);
    if (local_4i) {
        if (!strcmp((char *)(int)local_204c, "FF7DISC1")) {
            D_00991BE8 = 1;
        } else if (!strcmp((char *)(int)local_204c, "FF7DISC2")) {
            D_00991BE8 = 2;
        } else if (!strcmp((char *)(int)local_204c, "FF7DISC3")) {
            D_00991BE8 = 3;
        }
    }
    return D_00991BE8;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00404B4A ff7 func_00404B4A */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00404B4A(int arg0, int arg1)
{
    int local_270k;
    int local_26C;
    int local_268i;
    int local_264j;
    int local_260k;
    int unused_25Cn[8];
    int local_23Cl;
    s16 local_238[2];
    int local_234f;
    int unused_230o[3];
    int local_224d;
    int local_220f;
    int local_21Ci;
    s16 local_218b[2];
    int unused_214c;
    int local_210a[64];
    int local_110b;
    int local_10Cf;
    int local_108p;
    int local_104a;
    int local_100a[64];

    if (D_00991BAC || arg0 == 0x8000) {
    } else if (arg0 == 0x8004) {
        local_268i = 0;
        memset((char *)(int)&local_264j, 0, 64);
        local_110b = 0;
        memset((char *)(int)&local_10Cf, 0, 12);
        local_224d = 1;
        local_21Ci = D_007B062C;
        local_218b[0] = D_007B0630;
        *(u8 *)((char *)local_218b + 2) = D_007B0632;
        D_00991BAC = 0;
        sprintf((int)local_210a, (int)"Please insert Disc %i to continue.", D_00DB21C4);
        func_006B6B80((s8 *)(int)local_210a);
        local_220f = RegOpenKeyExA(-0x7ffffffe, (int)D_007AC2F8, 0, 0x20006, (int)&local_270k);
        if (!local_220f) {
            local_224d = 1;
            local_26C = D_00DB21C4;
            local_220f = RegSetValueExA(local_270k, (int)&local_21Ci, 0, 4, (int)&local_26C, 4);
            if (!local_220f) {
                local_224d = 0;
            }
            local_220f = RegCloseKey(local_270k);
        }
        local_268i = 68;
        local_264j = 0;
        local_234f = 0;
        local_238[1] = 0;
        local_260k = 0;
        local_23Cl = 0;
        strcpy((char *)(int)local_100a, (char *)D_00991D48);
        strcat((char *)(int)local_100a, "cdcheck.exe");
        CreateProcessA(0, (int)local_100a, 0, 0, 1, 32, 0, 0, (int)&local_268i, (int)&local_110b);
        WaitForSingleObject(local_110b, -1);
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
