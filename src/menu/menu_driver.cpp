#include "game.h"

/* @draft 0x006B56A0 ff7 func_006B56A0 */
void func_006B56A0(S_006B56A0_8 *arg0, S_006B56A0_C *arg1, S_006B56A0_10 *arg2)
{
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        arg0->f00 = arg1->f00 * D_00DB2580 + arg2->f00;
        arg0->f04 = arg1->f04 * D_00DB2580 + arg2->f04;
        arg0->f08 = arg1->f08 * D_00DB2580 + arg2->f08;
        arg0++;
        arg1++;
    }
}

/* @draft 0x006B5719 ff7 func_006B5719 */
void func_006B5719(void)
{
    S_006B5719_mCC *local_CCe;
    S_006B5719_mC8 *local_C8a;
    S_006B5719_mC4 *local_C4b;
    S_006B5719_mC0 *local_C0c;
    S_006B5719_mBC *local_BCf;
    S_006B5719_mC4 *local_B8c;
    S_006B5719_mB4 *local_B4p;
    S_006B5719_mB0 *local_B0p;
    S_006B5719_mC4 *local_ACc;
    S_006B5719_mA8 *local_A8;
    S_006B5719_mA4 *local_A4a;
    S_006B5719_mC4 *local_A0a;
    S_006B5719_m9C *local_9Cg;
    S_006B5719_m98 *local_98d;
    S_006B5719_mC4 *local_94d;
    S_006B5719_m90 *local_90e;
    S_006B5719_m8C *local_8Ch;
    S_006B5719_mC4 *local_88e;
    S_006B5719_m84 *local_84e;
    S_006B5719_m80 *local_80;
    S_006B5719_mC4 *local_7Cf;
    S_006B5719_m78 *local_78b;
    S_006B5719_m74 *local_74d;
    S_006B5719_mC4 *local_70d;
    S_006B5719_m6C *local_6Cg;
    S_006B5719_m68 *local_68a;
    S_006B5719_mC4 *local_64a;
    S_006B5719_m60 *local_60a;
    S_006B5719_m5C *local_5Ce;
    S_006B5719_mC4 *local_58b;
    S_006B5719_m54 *local_54b;
    S_006B5719_m50 *local_50;
    S_006B5719_mC4 *local_4Cb;
    S_006B5719_m48 *local_48o;
    S_006B5719_m44 *local_44;
    S_006B5719_mC4 *local_40a;
    S_006B5719_m3C *local_3Cd;
    S_006B5719_m38 *local_38p;
    S_006B5719_mC4 *local_34n;
    S_006B5719_m30 *local_30n;
    S_006B5719_m2C *local_2Ca;
    S_006B5719_mC4 *local_28o;
    int local_24o;
    int local_20o;
    int unused_1Ck;
    int local_18l;
    int local_14;
    int unused_10g;
    int local_Cl;
    int local_8i;
    int unused_4m;

    if (func_0066DC3B(14, D_00DB25A8)) {
        func_006B56A0((S_006B56A0_8 *)(int)&local_24o, (S_006B56A0_C *)D_0090B0A8, (S_006B56A0_10 *)&D_0090B098);
        local_28o = (S_006B5719_mC4 *)D_00DB25A8->f70;
        local_28o->f00 = local_24o;
        local_28o->f04 = local_20o;
        local_28o->f08 = 0x3c23d70a;
        local_28o->f0C = 0x3f800000;
        local_28o->f10 = -0x7f010000;
        local_28o->f14 = -0x1000000;
        local_2Ca = (S_006B5719_m2C *)((int)D_00DB25A8->f70 + 32);
        local_2Ca->f00 = local_18l;
        local_2Ca->f04 = local_14;
        local_2Ca->f08 = 0x3c23d70a;
        local_2Ca->f0C = 0x3f800000;
        local_2Ca->f10 = -0x7f800000;
        local_2Ca->f14 = -0x1000000;
        local_30n = (S_006B5719_m30 *)((int)D_00DB25A8->f70 + 64);
        local_30n->f00 = local_Cl;
        local_30n->f04 = local_8i;
        local_30n->f08 = 0x3c23d70a;
        local_30n->f0C = 0x3f800000;
        local_30n->f10 = -0x80000000;
        local_30n->f14 = -0x1000000;
        *(int *)((char *)D_00DB25A8 + 112) += (int)D_00DB25A8->f40;
        func_006B56A0((S_006B56A0_8 *)(int)&local_24o, (S_006B56A0_C *)D_0090B0D0, (S_006B56A0_10 *)&D_0090B098);
        local_34n = (S_006B5719_mC4 *)D_00DB25A8->f70;
        local_34n->f00 = local_24o;
        local_34n->f04 = local_20o;
        local_34n->f08 = 0x3c23d70a;
        local_34n->f0C = 0x3f800000;
        local_34n->f10 = -0x7f000001;
        local_34n->f14 = -0x1000000;
        local_38p = (S_006B5719_m38 *)((int)D_00DB25A8->f70 + 32);
        local_38p->f00 = local_18l;
        local_38p->f04 = local_14;
        local_38p->f08 = 0x3c23d70a;
        local_38p->f0C = 0x3f800000;
        local_38p->f10 = -0x7f7f7f80;
        local_38p->f14 = -0x1000000;
        local_3Cd = (S_006B5719_m3C *)((int)D_00DB25A8->f70 + 64);
        local_3Cd->f00 = local_Cl;
        local_3Cd->f04 = local_8i;
        local_3Cd->f08 = 0x3c23d70a;
        local_3Cd->f0C = 0x3f800000;
        local_3Cd->f10 = -0x80000000;
        local_3Cd->f14 = -0x1000000;
        *(int *)((char *)D_00DB25A8 + 112) += (int)D_00DB25A8->f40;
        func_006B56A0((S_006B56A0_8 *)(int)&local_24o, (S_006B56A0_C *)D_0090B0F8, (S_006B56A0_10 *)&D_0090B098);
        local_40a = (S_006B5719_mC4 *)D_00DB25A8->f70;
        local_40a->f00 = local_24o;
        local_40a->f04 = local_20o;
        local_40a->f08 = 0x3c23d70a;
        local_40a->f0C = 0x3f800000;
        local_40a->f10 = -0x80000000;
        local_40a->f14 = -0x1000000;
        local_44 = (S_006B5719_m44 *)((int)D_00DB25A8->f70 + 32);
        local_44->f00 = local_18l;
        local_44->f04 = local_14;
        local_44->f08 = 0x3c23d70a;
        local_44->f0C = 0x3f800000;
        local_44->f10 = -0x80000000;
        local_44->f14 = -0x1000000;
        local_48o = (S_006B5719_m48 *)((int)D_00DB25A8->f70 + 64);
        local_48o->f00 = local_Cl;
        local_48o->f04 = local_8i;
        local_48o->f08 = 0x3c23d70a;
        local_48o->f0C = 0x3f800000;
        local_48o->f10 = -0x80000000;
        local_48o->f14 = -0x1000000;
        *(int *)((char *)D_00DB25A8 + 112) += (int)D_00DB25A8->f40;
        func_006B56A0((S_006B56A0_8 *)(int)&local_24o, (S_006B56A0_C *)D_0090B120, (S_006B56A0_10 *)&D_0090B098);
        local_4Cb = (S_006B5719_mC4 *)D_00DB25A8->f70;
        local_4Cb->f00 = local_24o;
        local_4Cb->f04 = local_20o;
        local_4Cb->f08 = 0x3c23d70a;
        local_4Cb->f0C = 0x3f800000;
        local_4Cb->f10 = -0x80000000;
        local_4Cb->f14 = -0x1000000;
        local_50 = (S_006B5719_m50 *)((int)D_00DB25A8->f70 + 32);
        local_50->f00 = local_18l;
        local_50->f04 = local_14;
        local_50->f08 = 0x3c23d70a;
        local_50->f0C = 0x3f800000;
        local_50->f10 = -0x80000000;
        local_50->f14 = -0x1000000;
        local_54b = (S_006B5719_m54 *)((int)D_00DB25A8->f70 + 64);
        local_54b->f00 = local_Cl;
        local_54b->f04 = local_8i;
        local_54b->f08 = 0x3c23d70a;
        local_54b->f0C = 0x3f800000;
        local_54b->f10 = -0x80000000;
        local_54b->f14 = -0x1000000;
        *(int *)((char *)D_00DB25A8 + 112) += (int)D_00DB25A8->f40;
        func_006B56A0((S_006B56A0_8 *)(int)&local_24o, (S_006B56A0_C *)D_0090B148, (S_006B56A0_10 *)&D_0090B098);
        local_58b = (S_006B5719_mC4 *)D_00DB25A8->f70;
        local_58b->f00 = local_24o;
        local_58b->f04 = local_20o;
        local_58b->f08 = 0x3c23d70a;
        local_58b->f0C = 0x3f800000;
        local_58b->f10 = -0x80000000;
        local_58b->f14 = -0x1000000;
        local_5Ce = (S_006B5719_m5C *)((int)D_00DB25A8->f70 + 32);
        local_5Ce->f00 = local_18l;
        local_5Ce->f04 = local_14;
        local_5Ce->f08 = 0x3c23d70a;
        local_5Ce->f0C = 0x3f800000;
        local_5Ce->f10 = -0x80000000;
        local_5Ce->f14 = -0x1000000;
        local_60a = (S_006B5719_m60 *)((int)D_00DB25A8->f70 + 64);
        local_60a->f00 = local_Cl;
        local_60a->f04 = local_8i;
        local_60a->f08 = 0x3c23d70a;
        local_60a->f0C = 0x3f800000;
        local_60a->f10 = -0x80000000;
        local_60a->f14 = -0x1000000;
        *(int *)((char *)D_00DB25A8 + 112) += (int)D_00DB25A8->f40;
        func_006B56A0((S_006B56A0_8 *)(int)&local_24o, (S_006B56A0_C *)D_0090B170, (S_006B56A0_10 *)&D_0090B098);
        local_64a = (S_006B5719_mC4 *)D_00DB25A8->f70;
        local_64a->f00 = local_24o;
        local_64a->f04 = local_20o;
        local_64a->f08 = 0x3c23d70a;
        local_64a->f0C = 0x3f800000;
        local_64a->f10 = -0x80000000;
        local_64a->f14 = -0x1000000;
        local_68a = (S_006B5719_m68 *)((int)D_00DB25A8->f70 + 32);
        local_68a->f00 = local_18l;
        local_68a->f04 = local_14;
        local_68a->f08 = 0x3c23d70a;
        local_68a->f0C = 0x3f800000;
        local_68a->f10 = -0x80000000;
        local_68a->f14 = -0x1000000;
        local_6Cg = (S_006B5719_m6C *)((int)D_00DB25A8->f70 + 64);
        local_6Cg->f00 = local_Cl;
        local_6Cg->f04 = local_8i;
        local_6Cg->f08 = 0x3c23d70a;
        local_6Cg->f0C = 0x3f800000;
        local_6Cg->f10 = -0x80000000;
        local_6Cg->f14 = -0x1000000;
        *(int *)((char *)D_00DB25A8 + 112) += (int)D_00DB25A8->f40;
        func_006B56A0((S_006B56A0_8 *)(int)&local_24o, (S_006B56A0_C *)D_0090B198, (S_006B56A0_10 *)&D_0090B098);
        local_70d = (S_006B5719_mC4 *)D_00DB25A8->f70;
        local_70d->f00 = local_24o;
        local_70d->f04 = local_20o;
        local_70d->f08 = 0x3c23d70a;
        local_70d->f0C = 0x3f800000;
        local_70d->f10 = -0x80000000;
        local_70d->f14 = -0x1000000;
        local_74d = (S_006B5719_m74 *)((int)D_00DB25A8->f70 + 32);
        local_74d->f00 = local_18l;
        local_74d->f04 = local_14;
        local_74d->f08 = 0x3c23d70a;
        local_74d->f0C = 0x3f800000;
        local_74d->f10 = -0x80000000;
        local_74d->f14 = -0x1000000;
        local_78b = (S_006B5719_m78 *)((int)D_00DB25A8->f70 + 64);
        local_78b->f00 = local_Cl;
        local_78b->f04 = local_8i;
        local_78b->f08 = 0x3c23d70a;
        local_78b->f0C = 0x3f800000;
        local_78b->f10 = -0x80000000;
        local_78b->f14 = -0x1000000;
        *(int *)((char *)D_00DB25A8 + 112) += (int)D_00DB25A8->f40;
        func_006B56A0((S_006B56A0_8 *)(int)&local_24o, (S_006B56A0_C *)D_0090B1C0, (S_006B56A0_10 *)&D_0090B098);
        local_7Cf = (S_006B5719_mC4 *)D_00DB25A8->f70;
        local_7Cf->f00 = local_24o;
        local_7Cf->f04 = local_20o;
        local_7Cf->f08 = 0x3c23d70a;
        local_7Cf->f0C = 0x3f800000;
        local_7Cf->f10 = -0x80000000;
        local_7Cf->f14 = -0x1000000;
        local_80 = (S_006B5719_m80 *)((int)D_00DB25A8->f70 + 32);
        local_80->f00 = local_18l;
        local_80->f04 = local_14;
        local_80->f08 = 0x3c23d70a;
        local_80->f0C = 0x3f800000;
        local_80->f10 = -0x80000000;
        local_80->f14 = -0x1000000;
        local_84e = (S_006B5719_m84 *)((int)D_00DB25A8->f70 + 64);
        local_84e->f00 = local_Cl;
        local_84e->f04 = local_8i;
        local_84e->f08 = 0x3c23d70a;
        local_84e->f0C = 0x3f800000;
        local_84e->f10 = -0x80000000;
        local_84e->f14 = -0x1000000;
        *(int *)((char *)D_00DB25A8 + 112) += (int)D_00DB25A8->f40;
        func_006B56A0((S_006B56A0_8 *)(int)&local_24o, (S_006B56A0_C *)D_0090B1E8, (S_006B56A0_10 *)&D_0090B098);
        local_88e = (S_006B5719_mC4 *)D_00DB25A8->f70;
        local_88e->f00 = local_24o;
        local_88e->f04 = local_20o;
        local_88e->f08 = 0x3c23d70a;
        local_88e->f0C = 0x3f800000;
        local_88e->f10 = -0x80000000;
        local_88e->f14 = -0x1000000;
        local_8Ch = (S_006B5719_m8C *)((int)D_00DB25A8->f70 + 32);
        local_8Ch->f00 = local_18l;
        local_8Ch->f04 = local_14;
        local_8Ch->f08 = 0x3c23d70a;
        local_8Ch->f0C = 0x3f800000;
        local_8Ch->f10 = -0x80000000;
        local_8Ch->f14 = -0x1000000;
        local_90e = (S_006B5719_m90 *)((int)D_00DB25A8->f70 + 64);
        local_90e->f00 = local_Cl;
        local_90e->f04 = local_8i;
        local_90e->f08 = 0x3c23d70a;
        local_90e->f0C = 0x3f800000;
        local_90e->f10 = -0x80000000;
        local_90e->f14 = -0x1000000;
        *(int *)((char *)D_00DB25A8 + 112) += (int)D_00DB25A8->f40;
        func_006B56A0((S_006B56A0_8 *)(int)&local_24o, (S_006B56A0_C *)D_0090B210, (S_006B56A0_10 *)&D_0090B098);
        local_94d = (S_006B5719_mC4 *)D_00DB25A8->f70;
        local_94d->f00 = local_24o;
        local_94d->f04 = local_20o;
        local_94d->f08 = 0x3c23d70a;
        local_94d->f0C = 0x3f800000;
        local_94d->f10 = -0x80000000;
        local_94d->f14 = -0x1000000;
        local_98d = (S_006B5719_m98 *)((int)D_00DB25A8->f70 + 32);
        local_98d->f00 = local_18l;
        local_98d->f04 = local_14;
        local_98d->f08 = 0x3c23d70a;
        local_98d->f0C = 0x3f800000;
        local_98d->f10 = -0x80000000;
        local_98d->f14 = -0x1000000;
        local_9Cg = (S_006B5719_m9C *)((int)D_00DB25A8->f70 + 64);
        local_9Cg->f00 = local_Cl;
        local_9Cg->f04 = local_8i;
        local_9Cg->f08 = 0x3c23d70a;
        local_9Cg->f0C = 0x3f800000;
        local_9Cg->f10 = -0x80000000;
        local_9Cg->f14 = -0x1000000;
        *(int *)((char *)D_00DB25A8 + 112) += (int)D_00DB25A8->f40;
        func_006B56A0((S_006B56A0_8 *)(int)&local_24o, (S_006B56A0_C *)D_0090B238, (S_006B56A0_10 *)&D_0090B098);
        local_A0a = (S_006B5719_mC4 *)D_00DB25A8->f70;
        local_A0a->f00 = local_24o;
        local_A0a->f04 = local_20o;
        local_A0a->f08 = 0x3c23d70a;
        local_A0a->f0C = 0x3f800000;
        local_A0a->f10 = -0x80000000;
        local_A0a->f14 = -0x1000000;
        local_A4a = (S_006B5719_mA4 *)((int)D_00DB25A8->f70 + 32);
        local_A4a->f00 = local_18l;
        local_A4a->f04 = local_14;
        local_A4a->f08 = 0x3c23d70a;
        local_A4a->f0C = 0x3f800000;
        local_A4a->f10 = -0x80000000;
        local_A4a->f14 = -0x1000000;
        local_A8 = (S_006B5719_mA8 *)((int)D_00DB25A8->f70 + 64);
        local_A8->f00 = local_Cl;
        local_A8->f04 = local_8i;
        local_A8->f08 = 0x3c23d70a;
        local_A8->f0C = 0x3f800000;
        local_A8->f10 = -0x80000000;
        local_A8->f14 = -0x1000000;
        *(int *)((char *)D_00DB25A8 + 112) += (int)D_00DB25A8->f40;
        func_006B56A0((S_006B56A0_8 *)(int)&local_24o, (S_006B56A0_C *)D_0090B260, (S_006B56A0_10 *)&D_0090B098);
        local_ACc = (S_006B5719_mC4 *)D_00DB25A8->f70;
        local_ACc->f00 = local_24o;
        local_ACc->f04 = local_20o;
        local_ACc->f08 = 0x3c23d70a;
        local_ACc->f0C = 0x3f800000;
        local_ACc->f10 = -0x80000000;
        local_ACc->f14 = -0x1000000;
        local_B0p = (S_006B5719_mB0 *)((int)D_00DB25A8->f70 + 32);
        local_B0p->f00 = local_18l;
        local_B0p->f04 = local_14;
        local_B0p->f08 = 0x3c23d70a;
        local_B0p->f0C = 0x3f800000;
        local_B0p->f10 = -0x80000000;
        local_B0p->f14 = -0x1000000;
        local_B4p = (S_006B5719_mB4 *)((int)D_00DB25A8->f70 + 64);
        local_B4p->f00 = local_Cl;
        local_B4p->f04 = local_8i;
        local_B4p->f08 = 0x3c23d70a;
        local_B4p->f0C = 0x3f800000;
        local_B4p->f10 = -0x80000000;
        local_B4p->f14 = -0x1000000;
        *(int *)((char *)D_00DB25A8 + 112) += (int)D_00DB25A8->f40;
        func_006B56A0((S_006B56A0_8 *)(int)&local_24o, (S_006B56A0_C *)D_0090B288, (S_006B56A0_10 *)&D_0090B098);
        local_B8c = (S_006B5719_mC4 *)D_00DB25A8->f70;
        local_B8c->f00 = local_24o;
        local_B8c->f04 = local_20o;
        local_B8c->f08 = 0x3c23d70a;
        local_B8c->f0C = 0x3f800000;
        local_B8c->f10 = -0x80000000;
        local_B8c->f14 = -0x1000000;
        local_BCf = (S_006B5719_mBC *)((int)D_00DB25A8->f70 + 32);
        local_BCf->f00 = local_18l;
        local_BCf->f04 = local_14;
        local_BCf->f08 = 0x3c23d70a;
        local_BCf->f0C = 0x3f800000;
        local_BCf->f10 = -0x80000000;
        local_BCf->f14 = -0x1000000;
        local_C0c = (S_006B5719_mC0 *)((int)D_00DB25A8->f70 + 64);
        local_C0c->f00 = local_Cl;
        local_C0c->f04 = local_8i;
        local_C0c->f08 = 0x3c23d70a;
        local_C0c->f0C = 0x3f800000;
        local_C0c->f10 = -0x80000000;
        local_C0c->f14 = -0x1000000;
        *(int *)((char *)D_00DB25A8 + 112) += (int)D_00DB25A8->f40;
        func_006B56A0((S_006B56A0_8 *)(int)&local_24o, (S_006B56A0_C *)D_0090B2B0, (S_006B56A0_10 *)&D_0090B098);
        local_C4b = (S_006B5719_mC4 *)D_00DB25A8->f70;
        local_C4b->f00 = local_24o;
        local_C4b->f04 = local_20o;
        local_C4b->f08 = 0x3c23d70a;
        local_C4b->f0C = 0x3f800000;
        local_C4b->f10 = -0x80000000;
        local_C4b->f14 = -0x1000000;
        local_C8a = (S_006B5719_mC8 *)((int)D_00DB25A8->f70 + 32);
        local_C8a->f00 = local_18l;
        local_C8a->f04 = local_14;
        local_C8a->f08 = 0x3c23d70a;
        local_C8a->f0C = 0x3f800000;
        local_C8a->f10 = -0x80000000;
        local_C8a->f14 = -0x1000000;
        local_CCe = (S_006B5719_mCC *)((int)D_00DB25A8->f70 + 64);
        local_CCe->f00 = local_Cl;
        local_CCe->f04 = local_8i;
        local_CCe->f08 = 0x3c23d70a;
        local_CCe->f0C = 0x3f800000;
        local_CCe->f10 = -0x80000000;
        local_CCe->f14 = -0x1000000;
    }
}

/* @draft 0x006B66EC ff7 func_006B66EC */
void func_006B66EC(void)
{
    int local_4i;

    local_4i = func_00404D80();
    if (!local_4i) {
        D_00DB2644 = 0;
        D_00DB2648 = 0;
        D_00DB264C = 320;
        D_00DB2650 = 240;
        D_00DB28F4 = 1;
    } else if (local_4i == 1) {
        D_00DB2644 = 160;
        D_00DB2648 = 120;
        D_00DB264C = 320;
        D_00DB2650 = 240;
        D_00DB28F4 = 1;
    } else {
        D_00DB2644 = 0;
        D_00DB2648 = 0;
        D_00DB264C = 640;
        D_00DB2650 = 480;
        D_00DB28F4 = 0;
    }
}

/* @draft 0x006B67A2 ff7 func_006B67A2 */
void func_006B67A2(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    int local_4i;

    if (D_00DB25A0 != 1) {
        D_00DB2588 = 1;
        D_00DB25A0 = 1;
    }
    func_006B5719();
    if (D_00DB28F4 != 1) {
        func_006DDEE0((P_00DC5CF8 *)&D_0090B020, 0.1f);
        for (local_10d = 0; local_10d < 3; local_10d++) {
            func_006EBCC3(D_0090B020 + 100, D_0090B022 + local_10d * 26 + 18, (char *)(local_10d * 30 + (int)"$O"), 7, 0x3c23d70a);
        }
        local_Cf = func_006EB662(D_0090B090);
        local_4i = D_0090B020 + 100 - local_Cf / 4;
        func_006EBCC3(local_4i, D_0090B022 + 156, D_0090B090, D_00DB2588 ? 0 : 7, 0x3c23d70a);
        local_Cf = func_006EB662(D_0090B094);
        local_8f = D_0090B020 + D_0090B024 + (-100) - local_Cf / 4;
        func_006EBCC3(local_8f, D_0090B022 + 156, D_0090B094, D_00DB2588 ? 7 : 0, 0x3c23d70a);
        local_14i = D_00DB2588 ? local_8f - 50 : local_4i - 50;
        func_006E1578(local_14i, D_0090B022 + 164, 0x3a83126f);
    } else {
        func_006E3FDD((P_00DC5CF8 *)&D_0090B028, 0.1f);
        for (local_10d = 0; local_10d < 3; local_10d++) {
            func_006F0CEA(D_0090B028 + 50, D_0090B02A + local_10d * 13 + 9, (char *)(local_10d * 30 + (int)"$O"), 7, 0x3c23d70a);
        }
        local_Cf = func_006F0718(D_0090B090);
        local_4i = D_0090B028 + 50 - local_Cf / 4;
        func_006F0CEA(local_4i, D_0090B02A + 78, D_0090B090, D_00DB2588 ? 0 : 7, 0x3c23d70a);
        local_Cf = func_006F0718(D_0090B094);
        local_8f = D_0090B028 + D_0090B02C + (-50) - local_Cf / 4;
        func_006F0CEA(local_8f, D_0090B02A + 78, D_0090B094, D_00DB2588 ? 7 : 0, 0x3c23d70a);
        local_14i = D_00DB2588 ? local_8f - 25 : local_4i - 25;
        func_006E6F3D(local_14i, D_0090B02A + 82, 0x3a83126f);
    }
    if (func_006EB5B1(0x8000) || func_006EB5B1(0x2000)) {
        func_0073B9CA(1);
        D_00DB2588 ^= 1;
    }
    if (func_0041AAE4(32)) {
        func_0073B9CA(1);
        D_00DB259C = 1;
        D_00DB25A0 = 0;
    }
}

/* @draft 0x006B6B14 ff7 func_006B6B14 */
void func_006B6B14(S_0040AA70_m8 *arg0)
{
    D_00DB258C = arg0->f848;
    D_00DB2590 = arg0->f84C;
    D_00DB2594 = arg0->f850;
    D_00DB2598 = arg0->f854;
}

/* @draft 0x006B6B54 ff7 func_006B6B54 */
void func_006B6B54(S_0040AA70_m8 *arg0)
{
    func_0066014A((int)D_00DB258C, (int)D_00DB2590, (int)D_00DB2594, (int)D_00DB2598, arg0);
}

/* @draft 0x006B6B80 ff7 func_006B6B80 */
void func_006B6B80(s8 *arg0)
{
    int local_20h;
    int local_1Ci;
    int local_18d;
    int local_14c;
    int local_10a;
    S_0040AA70_m8 *local_Cj;
    s16 local_8i[4];

    local_Cj = func_00675C8B();
    func_006B6B14(local_Cj);
    func_006B66EC();
    func_006F4425((u8 *)D_00DB2460, arg0);
    func_0068DF39((S_0068DF39_8 *)local_Cj->f300);
    func_00670912(local_Cj->f910);
    local_14c = 0;
    local_18d = 0;
    local_1Ci = 0;
    local_10a = 0x3f800000;
    func_0066022C((int)&local_1Ci, local_Cj);
    func_0066011A(1, 1, 0, local_Cj);
    if (func_00660990(0, local_Cj)) {
        if (D_00DB28F4 != 1) {
            local_20h = func_006EB662(D_00DB2460) + 20;
            func_006DDD61((S_006DDD61_8 *)(int)local_8i, 320 - local_20h / 2, 215, local_20h, 51);
            func_006DDEE0((P_00DC5CF8 *)(int)local_8i, 0.1f);
            func_006EBCC3(local_8i[0] + 12, local_8i[1] + 14, D_00DB2460, 7, 0);
        } else {
            local_20h = func_006F0718(D_00DB2460) + 10;
            func_006DDD61((S_006DDD61_8 *)(int)local_8i, 160 - local_20h / 2, 107, local_20h, 26);
            func_006E3FDD((P_00DC5CF8 *)(int)local_8i, 0.1f);
            func_006F0CEA(local_8i[0] + 6, local_8i[1] + 7, D_00DB2460, 7, 0);
        }
        func_006B6D51();
        func_006609BB(local_Cj);
    }
    func_0066006C(local_Cj);
    func_006847EB(local_Cj->f794);
    func_006B6B54(local_Cj);
}

/* @draft 0x006B6D47 ff7 func_006B6D47 */
void func_006B6D47(void)
{
    func_006B67A2();
}

/* @draft 0x006B6D51 ff7 func_006B6D51 */
void func_006B6D51(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_00660965(0, local_4i);
    func_0066070A(2, 0, local_4i);
    func_0066E00A(D_00DB25A8, local_4i);
    func_0066E00A(D_00DB25D8, local_4i);
    if (D_00DB28F4 != 1) {
        func_0066E00A(D_00DB25B0, local_4i);
        func_0066E00A(D_00DB25B8, local_4i);
        func_0066E00A(D_00DB25C0, local_4i);
        func_0066E00A(D_00DB25B4, local_4i);
        func_0066E00A(D_00DB25BC, local_4i);
        func_0066E00A(D_00DB25F4, local_4i);
        func_0066E00A(D_00DB25F8, local_4i);
    } else {
        func_0066E00A(D_00DB2634, local_4i);
        func_0066E00A(D_00DB25C0, local_4i);
        func_0066E00A(D_00DB2630, local_4i);
    }
    func_00660965(1, local_4i);
    func_0066070A(2, 0, local_4i);
    if (D_00DB28F4 != 1) {
        func_0066E00A(D_00DB25C4, local_4i);
    } else {
        func_0066E00A(D_00DB2638, local_4i);
    }
    func_0066014A(D_00DB2644, D_00DB2648, D_00DB264C, D_00DB2650, local_4i);
}

/* @draft 0x006B6EE3 ff7 func_006B6EE3 */
void func_006B6EE3(void)
{
    int local_78c[29];
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_00673D06(4, (S_00673C7E_8 *)(int)local_78c);
    func_00673D79(4, (S_00673C7E_8 *)(int)local_78c);
    D_00DB25A8 = func_00670A6F(1, 2, (S_00673C7E_8 *)(int)local_78c, 0, local_4i->f910);
}

/* @draft 0x006B6F32 ff7 func_006B6F32 */
void func_006B6F32(void)
{
    if (D_00DB25A8) {
        func_00670A45((int *)&D_00DB25A8);
    }
}

/* WHAT IT DOES: Sets the start values for the loop of func_006B6FED.
 * HOW: Calls two setup functions, sets D_00DB2580 to 3 or 1.5 and a position for the 640 by 480 or the
 *      320 by 240 screen, and clears the flag that ends the loop.
 * Entry: nothing. Exit: nothing; D_00DB2580, D_0090B098, D_0090B09C, D_0090B0A0, D_00DB259C and
 *      D_00DB25A0 are set. */
/* @implements 0x006B6F4D ff7 func_006B6F4D */
void func_006B6F4D(void)
{
    func_006B66EC();
    func_006B6EE3();
    D_00DB2580 = D_00DB28F4 ? 1.5f : 3.0f;
    if (D_00DB28F4 != 1) {
        D_0090B098 = 170.0f;
        D_0090B09C = 190.0f;
        D_0090B0A0 = 0;
    } else {
        D_0090B098 = (float)D_00DB2644 + 85.0f;
        D_0090B09C = (float)D_00DB2648 + 95.0f;
        D_0090B0A0 = 0;
    }
    D_00DB259C = 0;
    D_00DB25A0 = D_00DB259C;
}

/* @draft 0x006B6FED ff7 func_006B6FED */
void func_006B6FED(S_0040AA70_m8 *arg0)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    func_006B6B14(arg0);
    func_006B6F4D();
    do {
        func_0041A18E(0);
        func_0068DF39((S_0068DF39_8 *)arg0->f300);
        func_00670912(arg0->f910);
        local_8e = 0;
        local_Cd = 0;
        local_10i = 0;
        local_4i = 0x3f800000;
        func_0066022C((int)&local_10i, arg0);
        func_0066011A(1, 1, 0, arg0);
        if (func_00660990(0, arg0)) {
            func_006B6D47();
            func_006B6D51();
            func_006609BB(arg0);
        }
        func_0066006C(arg0);
        func_006847EB(arg0->f794);
        func_0073ACD3();
    } while (!D_00DB259C);
    if (!D_00DB2588) {
        SendMessageA(arg0->f5C, 16, arg0->f60, 0);
    }
    func_006B6F32();
    func_0041A18E(0);
    Sleep(250);
    func_006B6B54(arg0);
}
