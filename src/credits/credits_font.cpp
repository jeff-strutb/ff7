#include "game.h"

/* @draft 0x007A0900 ff7 func_007A0900 */
void func_007A0900(int arg0, int arg1, int arg2, int arg3)
{
    D_00F40B88 = arg0;
    D_00F40B8C = arg1;
    D_00F40B90 = arg0 + arg2;
    D_00F40B94 = arg1 + arg3;
}

/* @draft 0x007A092D ff7 func_007A092D */
void func_007A092D(int arg0)
{
    D_00F4106C = -arg0;
    D_00F41068 = 255;
    D_00F41074 = 1;
}

/* @draft 0x007A0950 ff7 func_007A0950 */
void func_007A0950(int arg0)
{
    D_00F4106C = arg0;
    D_00F41068 = 0;
    D_00F41074 = 1;
}

/* @draft 0x007A0971 ff7 func_007A0971 */
int func_007A0971(void)
{
    return D_00F41074;
}

/* @draft 0x007A097B ff7 func_007A097B */
void func_007A097B(void)
{
    S_007A097B_m14 *local_14i;
    S_007A097B_m10 *local_10d;
    S_007A097B_mC *local_Cf;
    S_007A097B_m8 *local_8f;
    int local_4i[1];

    if (D_00F41074) {
        *(u8 *)local_4i = 0;
        *(u8 *)((char *)local_4i + 1) = local_4i[0];
        *(u8 *)((char *)local_4i + 2) = *(u8 *)((char *)local_4i + 1);
        D_00F41068 += D_00F4106C;
        if (D_00F41068 < 0) {
            D_00F41074 = 0;
            *(u8 *)((char *)local_4i + 3) = 0;
        } else if (D_00F41068 > 255) {
            D_00F41074 = 0;
            *(u8 *)((char *)local_4i + 3) = 255;
        } else {
            *(u8 *)((char *)local_4i + 3) = D_00F41068;
        }
        if (func_0066DC3B(1, D_00F40930)) {
            local_8f = (S_007A097B_m8 *)D_00F40930->f70;
            local_8f->f00 = (float)D_00F40B88;
            local_8f->f04 = (float)D_00F40B8C;
            local_8f->f08 = 0;
            local_8f->f0C = 0x3f800000;
            local_8f->f10 = local_4i[0];
            local_8f->f14 = -0x1000000;
            local_Cf = (S_007A097B_mC *)((int)D_00F40930->f70 + 32);
            local_Cf->f00 = (float)D_00F40B88;
            local_Cf->f04 = (float)D_00F40B94;
            local_Cf->f08 = 0;
            local_Cf->f0C = 0x3f800000;
            local_Cf->f10 = local_4i[0];
            local_Cf->f14 = -0x1000000;
            local_10d = (S_007A097B_m10 *)((int)D_00F40930->f70 + 64);
            local_10d->f00 = (float)D_00F40B90;
            local_10d->f04 = (float)D_00F40B8C;
            local_10d->f08 = 0;
            local_10d->f0C = 0x3f800000;
            local_10d->f10 = local_4i[0];
            local_10d->f14 = -0x1000000;
            local_14i = (S_007A097B_m14 *)((int)D_00F40930->f70 + 96);
            local_14i->f00 = (float)D_00F40B90;
            local_14i->f04 = (float)D_00F40B94;
            local_14i->f08 = 0;
            local_14i->f0C = 0x3f800000;
            local_14i->f10 = local_4i[0];
            local_14i->f14 = -0x1000000;
        }
    }
}

/* @draft 0x007A0B3B ff7 func_007A0B3B */
void func_007A0B3B(void)
{
    S_007A0B3B_m74 *local_74i;
    S_007A0B3B_m70 *local_70j;
    S_007A0B3B_m6C *local_6C;
    S_007A0B3B_m68 *local_68g;
    S_007A0B3B_m64 *local_64;
    S_007A0B3B_m60 *local_60h;
    S_007A0B3B_m5C *local_5Ck;
    S_007A0B3B_m58 *local_58e;
    S_007A0B3B_m54 *local_54e;
    S_007A0B3B_m50 *local_50f;
    S_007A0B3B_m4C *local_4Cf;
    S_007A0B3B_m48 *local_48c;
    S_007A0B3B_m44 *local_44d;
    S_007A0B3B_m40 *local_40e;
    S_007A0B3B_m3C *local_3Ce;
    S_007A0B3B_m38 *local_38a;
    S_007A0B3B_m34 *local_34c;
    S_007A0B3B_m30 *local_30c;
    S_007A0B3B_m2C *local_2Cc;
    S_007A1549_m30 *local_28a;
    S_007A0B3B_m24 *local_24a;
    S_007A0B3B_m20 *local_20n;
    S_007A0B3B_m1C *local_1Ca;
    S_007A0B3B_m18 *local_18o;
    float local_14o;
    float local_10l;
    int local_Ck;
    float local_8i;
    float local_4i;

    local_Ck = 0x3e4ccccd;
    local_8i = 0.0f;
    local_4i = local_8i;
    local_14o = 1.0f;
    local_10l = local_14o;
    if (func_0066DC3B(1, (S_00428FFC_mC *)D_00F40934[0])) {
        local_18o = (S_007A0B3B_m18 *)*(int *)((char *)D_00F40934[0] + 112);
        local_18o->f00 = 0;
        local_18o->f04 = 0;
        local_18o->f08 = local_Ck;
        local_18o->f0C = 0x3f800000;
        local_18o->f10 = -0x7f000001;
        local_18o->f14 = -0x1000000;
        local_18o->f18 = *(int *)&local_4i;
        local_18o->f1C = *(int *)&local_8i;
        local_1Ca = (S_007A0B3B_m1C *)(*(int *)((char *)D_00F40934[0] + 112) + 32);
        local_1Ca->f00 = 0;
        local_1Ca->f04 = 0x43800000;
        local_1Ca->f08 = local_Ck;
        local_1Ca->f0C = 0x3f800000;
        local_1Ca->f10 = -0x7f000001;
        local_1Ca->f14 = -0x1000000;
        local_1Ca->f18 = *(int *)&local_4i;
        local_1Ca->f1C = local_8i + local_14o;
        local_20n = (S_007A0B3B_m20 *)(*(int *)((char *)D_00F40934[0] + 112) + 64);
        local_20n->f00 = 0x43800000;
        local_20n->f04 = 0;
        local_20n->f08 = local_Ck;
        local_20n->f0C = 0x3f800000;
        local_20n->f10 = -0x7f000001;
        local_20n->f14 = -0x1000000;
        local_20n->f18 = local_4i + local_10l;
        local_20n->f1C = *(int *)&local_8i;
        local_24a = (S_007A0B3B_m24 *)(*(int *)((char *)D_00F40934[0] + 112) + 96);
        local_24a->f00 = 0x43800000;
        local_24a->f04 = 0x43800000;
        local_24a->f08 = local_Ck;
        local_24a->f0C = 0x3f800000;
        local_24a->f10 = -0x7f000001;
        local_24a->f14 = -0x1000000;
        local_24a->f18 = local_4i + local_10l;
        local_24a->f1C = local_8i + local_14o;
        *(u8 *)*(int *)((char *)D_00F40934[0] + 120) = 0;
        *(int *)((char *)D_00F40934[0] + 124) = 0;
    }
    if (func_0066DC3B(1, D_00F40938)) {
        local_28a = (S_007A1549_m30 *)D_00F40938->f70;
        local_28a->f00 = 256.0f;
        local_28a->f04 = 0.0f;
        local_28a->f08 = local_Ck;
        local_28a->f0C = 0x3f800000;
        local_28a->f10 = -0x7f000001;
        local_28a->f14 = -0x1000000;
        local_28a->f18 = *(int *)&local_4i;
        local_28a->f1C = *(int *)&local_8i;
        local_2Cc = (S_007A0B3B_m2C *)((int)D_00F40938->f70 + 32);
        local_2Cc->f00 = 0x43800000;
        local_2Cc->f04 = 0x43800000;
        local_2Cc->f08 = local_Ck;
        local_2Cc->f0C = 0x3f800000;
        local_2Cc->f10 = -0x7f000001;
        local_2Cc->f14 = -0x1000000;
        local_2Cc->f18 = *(int *)&local_4i;
        local_2Cc->f1C = local_8i + local_14o;
        local_30c = (S_007A0B3B_m30 *)((int)D_00F40938->f70 + 64);
        local_30c->f00 = 0x44000000;
        local_30c->f04 = 0;
        local_30c->f08 = local_Ck;
        local_30c->f0C = 0x3f800000;
        local_30c->f10 = -0x7f000001;
        local_30c->f14 = -0x1000000;
        local_30c->f18 = local_4i + local_10l;
        local_30c->f1C = *(int *)&local_8i;
        local_34c = (S_007A0B3B_m34 *)((int)D_00F40938->f70 + 96);
        local_34c->f00 = 0x44000000;
        local_34c->f04 = 0x43800000;
        local_34c->f08 = local_Ck;
        local_34c->f0C = 0x3f800000;
        local_34c->f10 = -0x7f000001;
        local_34c->f14 = -0x1000000;
        local_34c->f18 = local_4i + local_10l;
        local_34c->f1C = local_8i + local_14o;
        *D_00F40938->f78 = 0;
        D_00F40938->f7C = 0;
    }
    if (func_0066DC3B(1, D_00F4093C)) {
        local_38a = (S_007A0B3B_m38 *)D_00F4093C->f70;
        local_38a->f00 = 0x44000000;
        local_38a->f04 = 0;
        local_38a->f08 = local_Ck;
        local_38a->f0C = 0x3f800000;
        local_38a->f10 = -0x7f000001;
        local_38a->f14 = -0x1000000;
        local_38a->f18 = *(int *)&local_4i;
        local_38a->f1C = *(int *)&local_8i;
        local_3Ce = (S_007A0B3B_m3C *)((int)D_00F4093C->f70 + 32);
        local_3Ce->f00 = 0x44000000;
        local_3Ce->f04 = 0x43800000;
        local_3Ce->f08 = local_Ck;
        local_3Ce->f0C = 0x3f800000;
        local_3Ce->f10 = -0x7f000001;
        local_3Ce->f14 = -0x1000000;
        local_3Ce->f18 = *(int *)&local_4i;
        local_3Ce->f1C = local_8i + local_14o;
        local_40e = (S_007A0B3B_m40 *)((int)D_00F4093C->f70 + 64);
        local_40e->f00 = 0x44200000;
        local_40e->f04 = 0;
        local_40e->f08 = local_Ck;
        local_40e->f0C = 0x3f800000;
        local_40e->f10 = -0x7f000001;
        local_40e->f14 = -0x1000000;
        local_40e->f18 = local_4i + local_10l;
        local_40e->f1C = *(int *)&local_8i;
        local_44d = (S_007A0B3B_m44 *)((int)D_00F4093C->f70 + 96);
        local_44d->f00 = 0x44200000;
        local_44d->f04 = 0x43800000;
        local_44d->f08 = local_Ck;
        local_44d->f0C = 0x3f800000;
        local_44d->f10 = -0x7f000001;
        local_44d->f14 = -0x1000000;
        local_44d->f18 = local_4i + local_10l;
        local_44d->f1C = local_8i + local_14o;
        *D_00F4093C->f78 = 0;
        D_00F4093C->f7C = 0;
    }
    local_14o = 0.875f;
    if (func_0066DC3B(1, D_00F40940)) {
        local_48c = (S_007A0B3B_m48 *)D_00F40940->f70;
        local_48c->f00 = 0;
        local_48c->f04 = 0x43800000;
        local_48c->f08 = local_Ck;
        local_48c->f0C = 0x3f800000;
        local_48c->f10 = -0x7f000001;
        local_48c->f14 = -0x1000000;
        local_48c->f18 = *(int *)&local_4i;
        local_48c->f1C = *(int *)&local_8i;
        local_4Cf = (S_007A0B3B_m4C *)((int)D_00F40940->f70 + 32);
        local_4Cf->f00 = 0;
        local_4Cf->f04 = 0x43f00000;
        local_4Cf->f08 = local_Ck;
        local_4Cf->f0C = 0x3f800000;
        local_4Cf->f10 = -0x7f000001;
        local_4Cf->f14 = -0x1000000;
        local_4Cf->f18 = *(int *)&local_4i;
        local_4Cf->f1C = local_8i + local_14o;
        local_50f = (S_007A0B3B_m50 *)((int)D_00F40940->f70 + 64);
        local_50f->f00 = 0x43800000;
        local_50f->f04 = 0x43800000;
        local_50f->f08 = local_Ck;
        local_50f->f0C = 0x3f800000;
        local_50f->f10 = -0x7f000001;
        local_50f->f14 = -0x1000000;
        local_50f->f18 = local_4i + local_10l;
        local_50f->f1C = *(int *)&local_8i;
        local_54e = (S_007A0B3B_m54 *)((int)D_00F40940->f70 + 96);
        local_54e->f00 = 0x43800000;
        local_54e->f04 = 0x43f00000;
        local_54e->f08 = local_Ck;
        local_54e->f0C = 0x3f800000;
        local_54e->f10 = -0x7f000001;
        local_54e->f14 = -0x1000000;
        local_54e->f18 = local_4i + local_10l;
        local_54e->f1C = local_8i + local_14o;
        *D_00F40940->f78 = 0;
        D_00F40940->f7C = 0;
    }
    if (func_0066DC3B(1, D_00F40944)) {
        local_58e = (S_007A0B3B_m58 *)D_00F40944->f70;
        local_58e->f00 = 0x43800000;
        local_58e->f04 = 0x43800000;
        local_58e->f08 = local_Ck;
        local_58e->f0C = 0x3f800000;
        local_58e->f10 = -0x7f000001;
        local_58e->f14 = -0x1000000;
        local_58e->f18 = *(int *)&local_4i;
        local_58e->f1C = *(int *)&local_8i;
        local_5Ck = (S_007A0B3B_m5C *)((int)D_00F40944->f70 + 32);
        local_5Ck->f00 = 0x43800000;
        local_5Ck->f04 = 0x43f00000;
        local_5Ck->f08 = local_Ck;
        local_5Ck->f0C = 0x3f800000;
        local_5Ck->f10 = -0x7f000001;
        local_5Ck->f14 = -0x1000000;
        local_5Ck->f18 = *(int *)&local_4i;
        local_5Ck->f1C = local_8i + local_14o;
        local_60h = (S_007A0B3B_m60 *)((int)D_00F40944->f70 + 64);
        local_60h->f00 = 0x44000000;
        local_60h->f04 = 0x43800000;
        local_60h->f08 = local_Ck;
        local_60h->f0C = 0x3f800000;
        local_60h->f10 = -0x7f000001;
        local_60h->f14 = -0x1000000;
        local_60h->f18 = local_4i + local_10l;
        local_60h->f1C = *(int *)&local_8i;
        local_64 = (S_007A0B3B_m64 *)((int)D_00F40944->f70 + 96);
        local_64->f00 = 0x44000000;
        local_64->f04 = 0x43f00000;
        local_64->f08 = local_Ck;
        local_64->f0C = 0x3f800000;
        local_64->f10 = -0x7f000001;
        local_64->f14 = -0x1000000;
        local_64->f18 = local_4i + local_10l;
        local_64->f1C = local_8i + local_14o;
        *D_00F40944->f78 = 0;
        D_00F40944->f7C = 0;
    }
    if (func_0066DC3B(1, D_00F40948)) {
        local_68g = (S_007A0B3B_m68 *)D_00F40948->f70;
        local_68g->f00 = 0x44000000;
        local_68g->f04 = 0x43800000;
        local_68g->f08 = local_Ck;
        local_68g->f0C = 0x3f800000;
        local_68g->f10 = -0x7f000001;
        local_68g->f14 = -0x1000000;
        local_68g->f18 = *(int *)&local_4i;
        local_68g->f1C = *(int *)&local_8i;
        local_6C = (S_007A0B3B_m6C *)((int)D_00F40948->f70 + 32);
        local_6C->f00 = 0x44000000;
        local_6C->f04 = 0x43f00000;
        local_6C->f08 = local_Ck;
        local_6C->f0C = 0x3f800000;
        local_6C->f10 = -0x7f000001;
        local_6C->f14 = -0x1000000;
        local_6C->f18 = *(int *)&local_4i;
        local_6C->f1C = local_8i + local_14o;
        local_70j = (S_007A0B3B_m70 *)((int)D_00F40948->f70 + 64);
        local_70j->f00 = 0x44200000;
        local_70j->f04 = 0x43800000;
        local_70j->f08 = local_Ck;
        local_70j->f0C = 0x3f800000;
        local_70j->f10 = -0x7f000001;
        local_70j->f14 = -0x1000000;
        local_70j->f18 = local_4i + local_10l;
        local_70j->f1C = *(int *)&local_8i;
        local_74i = (S_007A0B3B_m74 *)((int)D_00F40948->f70 + 96);
        local_74i->f00 = 0x44200000;
        local_74i->f04 = 0x43f00000;
        local_74i->f08 = local_Ck;
        local_74i->f0C = 0x3f800000;
        local_74i->f10 = -0x7f000001;
        local_74i->f14 = -0x1000000;
        local_74i->f18 = local_4i + local_10l;
        local_74i->f1C = local_8i + local_14o;
        *D_00F40948->f78 = 0;
        D_00F40948->f7C = 0;
    }
}

/* @draft 0x007A1549 ff7 func_007A1549 */
void func_007A1549(void)
{
    S_007A1549_m3C *local_3Cn;
    S_007A1549_m38 *local_38g;
    S_007A1549_m34 *local_34i;
    S_007A1549_m30 *local_30f;
    S_007A1549_m2C *local_2Cj;
    S_007A1549_m28 *local_28;
    S_007A1549_m24 *local_24e;
    S_007A1549_m20 *local_20b;
    float local_1Cf;
    float local_18p;
    int local_14a;
    int local_10n;
    int local_Cj;
    float local_8h;
    float local_4i;

    local_14a = 0x3e4ccccd;
    local_Cj = D_00F40A00;
    local_10n = D_00F40A04;
    local_8h = 0.0f;
    local_4i = local_8h;
    local_18p = 1.0f;
    local_1Cf = 0.9375f;
    if (func_0066DC3B(1, (S_00428FFC_mC *)D_00F40934[0])) {
        local_20b = (S_007A1549_m20 *)*(int *)((char *)D_00F40934[0] + 112);
        local_20b->f00 = (float)local_Cj;
        local_20b->f04 = (float)local_10n;
        local_20b->f08 = local_14a;
        local_20b->f0C = 0x3f800000;
        local_20b->f10 = -0x7f000001;
        local_20b->f14 = -0x1000000;
        local_20b->f18 = *(int *)&local_4i;
        local_20b->f1C = *(int *)&local_8h;
        local_24e = (S_007A1549_m24 *)(*(int *)((char *)D_00F40934[0] + 112) + 32);
        local_24e->f00 = (float)local_Cj;
        local_24e->f04 = (float)local_10n + 240.0f;
        local_24e->f08 = local_14a;
        local_24e->f0C = 0x3f800000;
        local_24e->f10 = -0x7f000001;
        local_24e->f14 = -0x1000000;
        local_24e->f18 = *(int *)&local_4i;
        local_24e->f1C = local_8h + local_1Cf;
        local_28 = (S_007A1549_m28 *)(*(int *)((char *)D_00F40934[0] + 112) + 64);
        local_28->f00 = (float)local_Cj + 256.0f;
        local_28->f04 = (float)local_10n;
        local_28->f08 = local_14a;
        local_28->f0C = 0x3f800000;
        local_28->f10 = -0x7f000001;
        local_28->f14 = -0x1000000;
        local_28->f18 = local_4i + local_18p;
        local_28->f1C = *(int *)&local_8h;
        local_2Cj = (S_007A1549_m2C *)(*(int *)((char *)D_00F40934[0] + 112) + 96);
        local_2Cj->f00 = (float)local_Cj + 256.0f;
        local_2Cj->f04 = (float)local_10n + 240.0f;
        local_2Cj->f08 = local_14a;
        local_2Cj->f0C = 0x3f800000;
        local_2Cj->f10 = -0x7f000001;
        local_2Cj->f14 = -0x1000000;
        local_2Cj->f18 = local_4i + local_18p;
        local_2Cj->f1C = local_8h + local_1Cf;
        *(u8 *)*(int *)((char *)D_00F40934[0] + 120) = 0;
        *(int *)((char *)D_00F40934[0] + 124) = 0;
    }
    local_Cj += 256;
    if (func_0066DC3B(1, D_00F40938)) {
        local_30f = (S_007A1549_m30 *)D_00F40938->f70;
        local_30f->f00 = (float)local_Cj;
        local_30f->f04 = (float)local_10n;
        local_30f->f08 = local_14a;
        local_30f->f0C = 0x3f800000;
        local_30f->f10 = -0x7f000001;
        local_30f->f14 = -0x1000000;
        local_30f->f18 = *(int *)&local_4i;
        local_30f->f1C = *(int *)&local_8h;
        local_34i = (S_007A1549_m34 *)((int)D_00F40938->f70 + 32);
        local_34i->f00 = (float)local_Cj;
        local_34i->f04 = (float)local_10n + 240.0f;
        local_34i->f08 = local_14a;
        local_34i->f0C = 0x3f800000;
        local_34i->f10 = -0x7f000001;
        local_34i->f14 = -0x1000000;
        local_34i->f18 = *(int *)&local_4i;
        local_34i->f1C = local_8h + local_1Cf;
        local_38g = (S_007A1549_m38 *)((int)D_00F40938->f70 + 64);
        local_38g->f00 = (float)local_Cj + 64.0f;
        local_38g->f04 = (float)local_10n;
        local_38g->f08 = local_14a;
        local_38g->f0C = 0x3f800000;
        local_38g->f10 = -0x7f000001;
        local_38g->f14 = -0x1000000;
        local_38g->f18 = local_4i + local_18p;
        local_38g->f1C = *(int *)&local_8h;
        local_3Cn = (S_007A1549_m3C *)((int)D_00F40938->f70 + 96);
        local_3Cn->f00 = (float)local_Cj + 64.0f;
        local_3Cn->f04 = (float)local_10n + 240.0f;
        local_3Cn->f08 = local_14a;
        local_3Cn->f0C = 0x3f800000;
        local_3Cn->f10 = -0x7f000001;
        local_3Cn->f14 = -0x1000000;
        local_3Cn->f18 = local_4i + local_18p;
        local_3Cn->f1C = local_8h + local_1Cf;
        *D_00F40938->f78 = 0;
        D_00F40938->f7C = 0;
    }
}

/* @draft 0x007A18FC ff7 func_007A18FC */
void func_007A18FC(u8 arg0)
{
    S_007A18FC_m68 *local_68i;
    S_007A18FC_m64 *local_64j;
    S_007A18FC_m60 *local_60j;
    S_007A27D8_m28 *local_5Cj;
    S_007A18FC_m58 *local_58h;
    S_007A18FC_m54 *local_54h;
    S_007A18FC_m50 *local_50e;
    S_007A27D8_m18 *local_4Ch;
    S_007A18FC_m48 *local_48f;
    S_007A18FC_m44 *local_44c;
    S_007A18FC_m40 *local_40;
    S_007A27D8_m18 *local_3Ch;
    S_007A18FC_m38 *local_38d;
    S_007A18FC_m34 *local_34b;
    S_007A18FC_m30 *local_30c;
    S_007A18FC_m2C *local_2Cf;
    S_007A18FC_m28 *local_28p;
    S_007A18FC_m24 *local_24a;
    S_007A18FC_m20 *local_20a;
    S_007A18FC_m1C *local_1Ca;
    float local_18n;
    int local_14o[1];
    float local_10l;
    int local_Ck;
    float local_8i;
    float local_4i;

    local_Ck = 0x3dcccccd;
    local_8i = 0.0f;
    local_4i = local_8i;
    local_18n = 1.0f;
    local_10l = local_18n;
    local_14o[0] = -1;
    *(u8 *)((char *)local_14o + 3) = arg0;
    if (func_0066DC3B(1, (S_00428FFC_mC *)D_00F409CC[0])) {
        local_1Ca = (S_007A18FC_m1C *)*(int *)((char *)D_00F409CC[0] + 112);
        local_1Ca->f00 = 0;
        local_1Ca->f04 = 0x41a00000;
        local_1Ca->f08 = local_Ck;
        local_1Ca->f0C = 0x3f800000;
        local_1Ca->f10 = local_14o[0];
        local_1Ca->f14 = -0x1000000;
        local_1Ca->f18 = *(int *)&local_4i;
        local_1Ca->f1C = *(int *)&local_8i;
        local_20a = (S_007A18FC_m20 *)(*(int *)((char *)D_00F409CC[0] + 112) + 32);
        local_20a->f00 = 0;
        local_20a->f04 = 0x438a0000;
        local_20a->f08 = local_Ck;
        local_20a->f0C = 0x3f800000;
        local_20a->f10 = local_14o[0];
        local_20a->f14 = -0x1000000;
        local_20a->f18 = *(int *)&local_4i;
        local_20a->f1C = local_8i + local_18n;
        local_24a = (S_007A18FC_m24 *)(*(int *)((char *)D_00F409CC[0] + 112) + 64);
        local_24a->f00 = 0x43800000;
        local_24a->f04 = 0x41a00000;
        local_24a->f08 = local_Ck;
        local_24a->f0C = 0x3f800000;
        local_24a->f10 = local_14o[0];
        local_24a->f14 = -0x1000000;
        local_24a->f18 = local_4i + local_10l;
        local_24a->f1C = *(int *)&local_8i;
        local_28p = (S_007A18FC_m28 *)(*(int *)((char *)D_00F409CC[0] + 112) + 96);
        local_28p->f00 = 0x43800000;
        local_28p->f04 = 0x438a0000;
        local_28p->f08 = local_Ck;
        local_28p->f0C = 0x3f800000;
        local_28p->f10 = local_14o[0];
        local_28p->f14 = -0x1000000;
        local_28p->f18 = local_4i + local_10l;
        local_28p->f1C = local_8i + local_18n;
        *(u8 *)*(int *)((char *)D_00F409CC[0] + 120) = 0;
        *(int *)((char *)D_00F409CC[0] + 124) = 0;
    }
    if (func_0066DC3B(1, D_00F409D0)) {
        local_2Cf = (S_007A18FC_m2C *)D_00F409D0->f70;
        local_2Cf->f00 = 0x43800000;
        local_2Cf->f04 = 0x41a00000;
        local_2Cf->f08 = local_Ck;
        local_2Cf->f0C = 0x3f800000;
        local_2Cf->f10 = local_14o[0];
        local_2Cf->f14 = -0x1000000;
        local_2Cf->f18 = *(int *)&local_4i;
        local_2Cf->f1C = *(int *)&local_8i;
        local_30c = (S_007A18FC_m30 *)((int)D_00F409D0->f70 + 32);
        local_30c->f00 = 0x43800000;
        local_30c->f04 = 0x438a0000;
        local_30c->f08 = local_Ck;
        local_30c->f0C = 0x3f800000;
        local_30c->f10 = local_14o[0];
        local_30c->f14 = -0x1000000;
        local_30c->f18 = *(int *)&local_4i;
        local_30c->f1C = local_8i + local_18n;
        local_34b = (S_007A18FC_m34 *)((int)D_00F409D0->f70 + 64);
        local_34b->f00 = 0x44000000;
        local_34b->f04 = 0x41a00000;
        local_34b->f08 = local_Ck;
        local_34b->f0C = 0x3f800000;
        local_34b->f10 = local_14o[0];
        local_34b->f14 = -0x1000000;
        local_34b->f18 = local_4i + local_10l;
        local_34b->f1C = *(int *)&local_8i;
        local_38d = (S_007A18FC_m38 *)((int)D_00F409D0->f70 + 96);
        local_38d->f00 = 0x44000000;
        local_38d->f04 = 0x438a0000;
        local_38d->f08 = local_Ck;
        local_38d->f0C = 0x3f800000;
        local_38d->f10 = local_14o[0];
        local_38d->f14 = -0x1000000;
        local_38d->f18 = local_4i + local_10l;
        local_38d->f1C = local_8i + local_18n;
        *D_00F409D0->f78 = 0;
        D_00F409D0->f7C = 0;
    }
    if (func_0066DC3B(2, D_00F409D4)) {
        local_10l = 0.5f;
        local_3Ch = (S_007A27D8_m18 *)D_00F409D4->f70;
        local_3Ch->f00 = 0x44000000;
        local_3Ch->f04 = 0x41a00000;
        local_3Ch->f08 = local_Ck;
        local_3Ch->f0C = 0x3f800000;
        local_3Ch->f10 = local_14o[0];
        local_3Ch->f14 = -0x1000000;
        local_3Ch->f18 = *(int *)&local_4i;
        local_3Ch->f1C = *(int *)&local_8i;
        local_40 = (S_007A18FC_m40 *)((int)D_00F409D4->f70 + 32);
        local_40->f00 = 0x44000000;
        local_40->f04 = 0x438a0000;
        local_40->f08 = local_Ck;
        local_40->f0C = 0x3f800000;
        local_40->f10 = local_14o[0];
        local_40->f14 = -0x1000000;
        local_40->f18 = *(int *)&local_4i;
        local_40->f1C = local_8i + local_18n;
        local_44c = (S_007A18FC_m44 *)((int)D_00F409D4->f70 + 64);
        local_44c->f00 = 0x44200000;
        local_44c->f04 = 0x41a00000;
        local_44c->f08 = local_Ck;
        local_44c->f0C = 0x3f800000;
        local_44c->f10 = local_14o[0];
        local_44c->f14 = -0x1000000;
        local_44c->f18 = local_4i + local_10l;
        local_44c->f1C = *(int *)&local_8i;
        local_48f = (S_007A18FC_m48 *)((int)D_00F409D4->f70 + 96);
        local_48f->f00 = 0x44200000;
        local_48f->f04 = 0x438a0000;
        local_48f->f08 = local_Ck;
        local_48f->f0C = 0x3f800000;
        local_48f->f10 = local_14o[0];
        local_48f->f14 = -0x1000000;
        local_48f->f18 = local_4i + local_10l;
        local_48f->f1C = local_8i + local_18n;
        *D_00F409D4->f78 = 0;
        D_00F409D4->f7C = 0;
        *(int *)((char *)D_00F409D4 + 112) += (int)D_00F409D4->f40;
        D_00F409D4->f78++;
        local_4i = 0.5f;
        local_18n = 0.25f;
        local_4Ch = (S_007A27D8_m18 *)D_00F409D4->f70;
        local_4Ch->f00 = 0x43000000;
        local_4Ch->f04 = 0x438a0000;
        local_4Ch->f08 = local_Ck;
        local_4Ch->f0C = 0x3f800000;
        local_4Ch->f10 = local_14o[0];
        local_4Ch->f14 = -0x1000000;
        local_4Ch->f18 = *(int *)&local_4i;
        local_4Ch->f1C = *(int *)&local_8i;
        local_50e = (S_007A18FC_m50 *)((int)D_00F409D4->f70 + 32);
        local_50e->f00 = 0x43000000;
        local_50e->f04 = 0x43aa0000;
        local_50e->f08 = local_Ck;
        local_50e->f0C = 0x3f800000;
        local_50e->f10 = local_14o[0];
        local_50e->f14 = -0x1000000;
        local_50e->f18 = *(int *)&local_4i;
        local_50e->f1C = local_8i + local_18n;
        local_54h = (S_007A18FC_m54 *)((int)D_00F409D4->f70 + 64);
        local_54h->f00 = 0x43800000;
        local_54h->f04 = 0x438a0000;
        local_54h->f08 = local_Ck;
        local_54h->f0C = 0x3f800000;
        local_54h->f10 = local_14o[0];
        local_54h->f14 = -0x1000000;
        local_54h->f18 = local_4i + local_10l;
        local_54h->f1C = *(int *)&local_8i;
        local_58h = (S_007A18FC_m58 *)((int)D_00F409D4->f70 + 96);
        local_58h->f00 = 0x43800000;
        local_58h->f04 = 0x43aa0000;
        local_58h->f08 = local_Ck;
        local_58h->f0C = 0x3f800000;
        local_58h->f10 = local_14o[0];
        local_58h->f14 = -0x1000000;
        local_58h->f18 = local_4i + local_10l;
        local_58h->f1C = local_8i + local_18n;
        *D_00F409D4->f78 = 0;
        D_00F409D4->f7C = 0;
    }
    if (func_0066DC3B(1, D_00F409D8)) {
        local_8i = 0.0f;
        local_4i = local_8i;
        local_10l = 0.25f;
        local_5Cj = (S_007A27D8_m28 *)D_00F409D8->f70;
        local_5Cj->f00 = 0x43800000;
        local_5Cj->f04 = 0x438a0000;
        local_5Cj->f08 = local_Ck;
        local_5Cj->f0C = 0x3f800000;
        local_5Cj->f10 = local_14o[0];
        local_5Cj->f14 = -0x1000000;
        local_5Cj->f18 = *(int *)&local_4i;
        local_5Cj->f1C = *(int *)&local_8i;
        local_60j = (S_007A18FC_m60 *)((int)D_00F409D8->f70 + 32);
        local_60j->f00 = 0x43800000;
        local_60j->f04 = 0x43aa0000;
        local_60j->f08 = local_Ck;
        local_60j->f0C = 0x3f800000;
        local_60j->f10 = local_14o[0];
        local_60j->f14 = -0x1000000;
        local_60j->f18 = *(int *)&local_4i;
        local_60j->f1C = local_8i + local_18n;
        local_64j = (S_007A18FC_m64 *)((int)D_00F409D8->f70 + 64);
        local_64j->f00 = 0x43a00000;
        local_64j->f04 = 0x438a0000;
        local_64j->f08 = local_Ck;
        local_64j->f0C = 0x3f800000;
        local_64j->f10 = local_14o[0];
        local_64j->f14 = -0x1000000;
        local_64j->f18 = local_4i + local_10l;
        local_64j->f1C = *(int *)&local_8i;
        local_68i = (S_007A18FC_m68 *)((int)D_00F409D8->f70 + 96);
        local_68i->f00 = 0x43a00000;
        local_68i->f04 = 0x43aa0000;
        local_68i->f08 = local_Ck;
        local_68i->f0C = 0x3f800000;
        local_68i->f10 = local_14o[0];
        local_68i->f14 = -0x1000000;
        local_68i->f18 = local_4i + local_10l;
        local_68i->f1C = local_8i + local_18n;
        *D_00F409D8->f78 = 0;
        D_00F409D8->f7C = 0;
    }
}

/* @draft 0x007A2197 ff7 func_007A2197 */
void func_007A2197(u8 arg0)
{
    S_007A2197_m50 *local_50i;
    S_007A2197_m4C *local_4Cm;
    S_007A2197_m48 *local_48g;
    S_007A2197_m44 *local_44h;
    S_007A2197_m40 *local_40i;
    S_007A2197_m3C *local_3Ci;
    S_007A2197_m38 *local_38f;
    S_007A2197_m34 *local_34;
    S_007A2197_m30 *local_30e;
    S_007A2197_m2C *local_2Ch;
    S_007A2197_m28 *local_28b;
    S_007A2197_m24 *local_24c;
    float local_20p;
    int local_1Cd[1];
    float local_18a;
    int local_14n;
    int local_10o;
    int local_Ck;
    float local_8i;
    float local_4i;

    local_14n = 0x3dcccccd;
    local_Ck = D_00F40A00;
    local_10o = D_00F40A04;
    local_8i = 0.0f;
    local_4i = local_8i;
    local_18a = 1.0f;
    local_20p = 0.5f;
    local_1Cd[0] = -1;
    *(u8 *)((char *)local_1Cd + 3) = arg0;
    if (func_0066DC3B(3, (S_00428FFC_mC *)D_00F409CC[0])) {
        local_24c = (S_007A2197_m24 *)*(int *)((char *)D_00F409CC[0] + 112);
        local_24c->f00 = (float)local_Ck;
        local_24c->f04 = (float)local_10o + 10.0f;
        local_24c->f08 = local_14n;
        local_24c->f0C = 0x3f800000;
        local_24c->f10 = local_1Cd[0];
        local_24c->f14 = -0x1000000;
        local_24c->f18 = *(int *)&local_4i;
        local_24c->f1C = *(int *)&local_8i;
        local_28b = (S_007A2197_m28 *)(*(int *)((char *)D_00F409CC[0] + 112) + 32);
        local_28b->f00 = (float)local_Ck;
        local_28b->f04 = (float)local_10o + 10.0f + 128.0f;
        local_28b->f08 = local_14n;
        local_28b->f0C = 0x3f800000;
        local_28b->f10 = local_1Cd[0];
        local_28b->f14 = -0x1000000;
        local_28b->f18 = *(int *)&local_4i;
        local_28b->f1C = local_8i + local_20p;
        local_2Ch = (S_007A2197_m2C *)(*(int *)((char *)D_00F409CC[0] + 112) + 64);
        local_2Ch->f00 = (float)local_Ck + 256.0f;
        local_2Ch->f04 = (float)local_10o + 10.0f;
        local_2Ch->f08 = local_14n;
        local_2Ch->f0C = 0x3f800000;
        local_2Ch->f10 = local_1Cd[0];
        local_2Ch->f14 = -0x1000000;
        local_2Ch->f18 = local_4i + local_18a;
        local_2Ch->f1C = *(int *)&local_8i;
        local_30e = (S_007A2197_m30 *)(*(int *)((char *)D_00F409CC[0] + 112) + 96);
        local_30e->f00 = (float)local_Ck + 256.0f;
        local_30e->f04 = (float)local_10o + 10.0f + 128.0f;
        local_30e->f08 = local_14n;
        local_30e->f0C = 0x3f800000;
        local_30e->f10 = local_1Cd[0];
        local_30e->f14 = -0x1000000;
        local_30e->f18 = local_4i + local_18a;
        local_30e->f1C = local_8i + local_20p;
        *(u8 *)*(int *)((char *)D_00F409CC[0] + 120) = 0;
        *(int *)((char *)D_00F409CC[0] + 124) = 0;
        *(int *)((char *)D_00F409CC[0] + 112) += *(int *)((char *)D_00F409CC[0] + 64);
        (*(int *)((char *)D_00F409CC[0] + 120))++;
        local_8i = 0.5f;
        local_18a = 0.25f;
        local_20p = 0.5f;
        local_34 = (S_007A2197_m34 *)*(int *)((char *)D_00F409CC[0] + 112);
        local_34->f00 = (float)local_Ck + 256.0f;
        local_34->f04 = (float)local_10o + 10.0f;
        local_34->f08 = local_14n;
        local_34->f0C = 0x3f800000;
        local_34->f10 = local_1Cd[0];
        local_34->f14 = -0x1000000;
        local_34->f18 = *(int *)&local_4i;
        local_34->f1C = *(int *)&local_8i;
        local_38f = (S_007A2197_m38 *)(*(int *)((char *)D_00F409CC[0] + 112) + 32);
        local_38f->f00 = (float)local_Ck + 256.0f;
        local_38f->f04 = (float)local_10o + 10.0f + 128.0f;
        local_38f->f08 = local_14n;
        local_38f->f0C = 0x3f800000;
        local_38f->f10 = local_1Cd[0];
        local_38f->f14 = -0x1000000;
        local_38f->f18 = *(int *)&local_4i;
        local_38f->f1C = local_8i + local_20p;
        local_3Ci = (S_007A2197_m3C *)(*(int *)((char *)D_00F409CC[0] + 112) + 64);
        local_3Ci->f00 = (float)local_Ck + 256.0f + 64.0f;
        local_3Ci->f04 = (float)local_10o + 10.0f;
        local_3Ci->f08 = local_14n;
        local_3Ci->f0C = 0x3f800000;
        local_3Ci->f10 = local_1Cd[0];
        local_3Ci->f14 = -0x1000000;
        local_3Ci->f18 = local_4i + local_18a;
        local_3Ci->f1C = *(int *)&local_8i;
        local_40i = (S_007A2197_m40 *)(*(int *)((char *)D_00F409CC[0] + 112) + 96);
        local_40i->f00 = (float)local_Ck + 256.0f + 64.0f;
        local_40i->f04 = (float)local_10o + 10.0f + 128.0f;
        local_40i->f08 = local_14n;
        local_40i->f0C = 0x3f800000;
        local_40i->f10 = local_1Cd[0];
        local_40i->f14 = -0x1000000;
        local_40i->f18 = local_4i + local_18a;
        local_40i->f1C = local_8i + local_20p;
        *(u8 *)*(int *)((char *)D_00F409CC[0] + 120) = 0;
        *(int *)((char *)D_00F409CC[0] + 124) = 0;
        *(int *)((char *)D_00F409CC[0] + 112) += *(int *)((char *)D_00F409CC[0] + 64);
        (*(int *)((char *)D_00F409CC[0] + 120))++;
        local_4i = 0.25f;
        local_18a = 0.375f;
        local_20p = 0.125f;
        local_44h = (S_007A2197_m44 *)*(int *)((char *)D_00F409CC[0] + 112);
        local_44h->f00 = (float)local_Ck + 64.0f;
        local_44h->f04 = (float)local_10o + 10.0f + 128.0f;
        local_44h->f08 = local_14n;
        local_44h->f0C = 0x3f800000;
        local_44h->f10 = local_1Cd[0];
        local_44h->f14 = -0x1000000;
        local_44h->f18 = *(int *)&local_4i;
        local_44h->f1C = *(int *)&local_8i;
        local_48g = (S_007A2197_m48 *)(*(int *)((char *)D_00F409CC[0] + 112) + 32);
        local_48g->f00 = (float)local_Ck + 64.0f;
        local_48g->f04 = (float)local_10o + 10.0f + 128.0f + 32.0f;
        local_48g->f08 = local_14n;
        local_48g->f0C = 0x3f800000;
        local_48g->f10 = local_1Cd[0];
        local_48g->f14 = -0x1000000;
        local_48g->f18 = *(int *)&local_4i;
        local_48g->f1C = local_8i + local_20p;
        local_4Cm = (S_007A2197_m4C *)(*(int *)((char *)D_00F409CC[0] + 112) + 64);
        local_4Cm->f00 = (float)local_Ck + 64.0f + 96.0f;
        local_4Cm->f04 = (float)local_10o + 10.0f + 128.0f;
        local_4Cm->f08 = local_14n;
        local_4Cm->f0C = 0x3f800000;
        local_4Cm->f10 = local_1Cd[0];
        local_4Cm->f14 = -0x1000000;
        local_4Cm->f18 = local_4i + local_18a;
        local_4Cm->f1C = *(int *)&local_8i;
        local_50i = (S_007A2197_m50 *)(*(int *)((char *)D_00F409CC[0] + 112) + 96);
        local_50i->f00 = (float)local_Ck + 64.0f + 96.0f;
        local_50i->f04 = (float)local_10o + 10.0f + 128.0f + 32.0f;
        local_50i->f08 = local_14n;
        local_50i->f0C = 0x3f800000;
        local_50i->f10 = local_1Cd[0];
        local_50i->f14 = -0x1000000;
        local_50i->f18 = local_4i + local_18a;
        local_50i->f1C = local_8i + local_20p;
        *(u8 *)*(int *)((char *)D_00F409CC[0] + 120) = 0;
        *(int *)((char *)D_00F409CC[0] + 124) = 0;
    }
}

/* @draft 0x007A27D8 ff7 func_007A27D8 */
void func_007A27D8(void)
{
    S_007A27D8_m34 *local_34k;
    S_007A27D8_m30 *local_30;
    S_007A27D8_m2C *local_2Cl;
    S_007A27D8_m28 *local_28f;
    S_007A27D8_m24 *local_24d;
    S_007A27D8_m20 *local_20e;
    S_007A27D8_m1C *local_1Ce;
    S_007A27D8_m18 *local_18c;
    float local_14a;
    float local_10n;
    int local_Cj;
    float local_8h;
    float local_4i;

    local_Cj = 0x3dcccccd;
    if (func_0066DC3B(1, D_00F409D4)) {
        local_4i = 0.5f;
        local_8h = 0.375f;
        local_10n = 0.5f;
        local_14a = 0.125f;
        local_18c = (S_007A27D8_m18 *)D_00F409D4->f70;
        local_18c->f00 = 0x43200000;
        local_18c->f04 = 0x43cc0000;
        local_18c->f08 = local_Cj;
        local_18c->f0C = 0x3f800000;
        local_18c->f10 = -1;
        local_18c->f14 = -0x1000000;
        local_18c->f18 = *(int *)&local_4i;
        local_18c->f1C = *(int *)&local_8h;
        local_1Ce = (S_007A27D8_m1C *)((int)D_00F409D4->f70 + 32);
        local_1Ce->f00 = 0x43200000;
        local_1Ce->f04 = 0x43dc0000;
        local_1Ce->f08 = local_Cj;
        local_1Ce->f0C = 0x3f800000;
        local_1Ce->f10 = -1;
        local_1Ce->f14 = -0x1000000;
        local_1Ce->f18 = *(int *)&local_4i;
        local_1Ce->f1C = local_8h + local_14a;
        local_20e = (S_007A27D8_m20 *)((int)D_00F409D4->f70 + 64);
        local_20e->f00 = 0x43900000;
        local_20e->f04 = 0x43cc0000;
        local_20e->f08 = local_Cj;
        local_20e->f0C = 0x3f800000;
        local_20e->f10 = -1;
        local_20e->f14 = -0x1000000;
        local_20e->f18 = local_4i + local_10n;
        local_20e->f1C = *(int *)&local_8h;
        local_24d = (S_007A27D8_m24 *)((int)D_00F409D4->f70 + 96);
        local_24d->f00 = 0x43900000;
        local_24d->f04 = 0x43dc0000;
        local_24d->f08 = local_Cj;
        local_24d->f0C = 0x3f800000;
        local_24d->f10 = -1;
        local_24d->f14 = -0x1000000;
        local_24d->f18 = local_4i + local_10n;
        local_24d->f1C = local_8h + local_14a;
        *D_00F409D4->f78 = 0;
        D_00F409D4->f7C = 0;
    }
    if (func_0066DC3B(1, D_00F409D8)) {
        local_4i = 0.0f;
        local_8h = 0.375f;
        local_10n = 0.75f;
        local_14a = 0.125f;
        local_28f = (S_007A27D8_m28 *)D_00F409D8->f70;
        local_28f->f00 = 0x43900000;
        local_28f->f04 = 0x43cc0000;
        local_28f->f08 = local_Cj;
        local_28f->f0C = 0x3f800000;
        local_28f->f10 = -1;
        local_28f->f14 = -0x1000000;
        local_28f->f18 = *(int *)&local_4i;
        local_28f->f1C = *(int *)&local_8h;
        local_2Cl = (S_007A27D8_m2C *)((int)D_00F409D8->f70 + 32);
        local_2Cl->f00 = 0x43900000;
        local_2Cl->f04 = 0x43dc0000;
        local_2Cl->f08 = local_Cj;
        local_2Cl->f0C = 0x3f800000;
        local_2Cl->f10 = -1;
        local_2Cl->f14 = -0x1000000;
        local_2Cl->f18 = *(int *)&local_4i;
        local_2Cl->f1C = local_8h + local_14a;
        local_30 = (S_007A27D8_m30 *)((int)D_00F409D8->f70 + 64);
        local_30->f00 = 0x43f00000;
        local_30->f04 = 0x43cc0000;
        local_30->f08 = local_Cj;
        local_30->f0C = 0x3f800000;
        local_30->f10 = -1;
        local_30->f14 = -0x1000000;
        local_30->f18 = local_4i + local_10n;
        local_30->f1C = *(int *)&local_8h;
        local_34k = (S_007A27D8_m34 *)((int)D_00F409D8->f70 + 96);
        local_34k->f00 = 0x43f00000;
        local_34k->f04 = 0x43dc0000;
        local_34k->f08 = local_Cj;
        local_34k->f0C = 0x3f800000;
        local_34k->f10 = -1;
        local_34k->f14 = -0x1000000;
        local_34k->f18 = local_4i + local_10n;
        local_34k->f1C = local_8h + local_14a;
        *D_00F409D8->f78 = 0;
        D_00F409D8->f7C = 0;
    }
}

/* @draft 0x007A2B6A ff7 func_007A2B6A */
void func_007A2B6A(void)
{
    S_007A2B6A_m2C *local_2C;
    S_007A2B6A_m28 *local_28h;
    S_007A2B6A_m24 *local_24f;
    S_007A2B6A_m20 *local_20g;
    float local_1Ch;
    float local_18b;
    int local_14p;
    int local_10a;
    int local_Cj;
    float local_8h;
    float local_4i;

    local_14p = 0x3dcccccd;
    local_Cj = D_00F40A00;
    local_10a = D_00F40A04;
    if (func_0066DC3B(1, (S_00428FFC_mC *)D_00F409CC[0])) {
        local_4i = 0.25f;
        local_8h = 0.6875f;
        local_18b = 0.625f;
        local_1Ch = 0.0625f;
        local_20g = (S_007A2B6A_m20 *)*(int *)((char *)D_00F409CC[0] + 112);
        local_20g->f00 = (float)local_Cj + 80.0f;
        local_20g->f04 = (float)local_10a + 204.0f;
        local_20g->f08 = local_14p;
        local_20g->f0C = 0x3f800000;
        local_20g->f10 = -1;
        local_20g->f14 = -0x1000000;
        local_20g->f18 = *(int *)&local_4i;
        local_20g->f1C = *(int *)&local_8h;
        local_24f = (S_007A2B6A_m24 *)(*(int *)((char *)D_00F409CC[0] + 112) + 32);
        local_24f->f00 = (float)local_Cj + 80.0f;
        local_24f->f04 = (float)local_10a + 204.0f + 16.0f;
        local_24f->f08 = local_14p;
        local_24f->f0C = 0x3f800000;
        local_24f->f10 = -1;
        local_24f->f14 = -0x1000000;
        local_24f->f18 = *(int *)&local_4i;
        local_24f->f1C = local_8h + local_1Ch;
        local_28h = (S_007A2B6A_m28 *)(*(int *)((char *)D_00F409CC[0] + 112) + 64);
        local_28h->f00 = (float)local_Cj + 80.0f + 160.0f;
        local_28h->f04 = (float)local_10a + 204.0f;
        local_28h->f08 = local_14p;
        local_28h->f0C = 0x3f800000;
        local_28h->f10 = -1;
        local_28h->f14 = -0x1000000;
        local_28h->f18 = local_4i + local_18b;
        local_28h->f1C = *(int *)&local_8h;
        local_2C = (S_007A2B6A_m2C *)(*(int *)((char *)D_00F409CC[0] + 112) + 96);
        local_2C->f00 = (float)local_Cj + 80.0f + 160.0f;
        local_2C->f04 = (float)local_10a + 204.0f + 16.0f;
        local_2C->f08 = local_14p;
        local_2C->f0C = 0x3f800000;
        local_2C->f10 = -1;
        local_2C->f14 = -0x1000000;
        local_2C->f18 = local_4i + local_18b;
        local_2C->f1C = local_8h + local_1Ch;
        *(u8 *)*(int *)((char *)D_00F409CC[0] + 120) = 0;
        *(int *)((char *)D_00F409CC[0] + 124) = 0;
    }
}

/* @draft 0x007A2D8D ff7 func_007A2D8D */
void func_007A2D8D(void)
{
    S_007A2D8D_m40 *local_40j;
    S_007A2D8D_m3C *local_3Cn;
    S_007A2D8D_m38 *local_38g;
    S_007A3144_m3C *local_34i;
    S_007A2D8D_m30 *local_30f;
    S_007A2D8D_m2C *local_2Cj;
    S_007A2D8D_m28 *local_28;
    S_007A3144_m3C *local_24e;
    float local_20b;
    float local_1Cf;
    int local_18p;
    int local_14a;
    float local_10n;
    int local_Cj;
    float local_8h;
    int local_4i;

    local_18p = 0x3dcccccd;
    local_Cj = 131;
    local_14a = 324;
    local_4i = 200;
    local_1Cf = 0.78125f;
    if (func_0066DC3B(2, D_00F409EC)) {
        local_10n = 0.0f;
        local_8h = local_10n;
        local_20b = 0.25f;
        local_24e = (S_007A3144_m3C *)D_00F409EC->f70;
        local_24e->f00 = (float)local_Cj;
        local_24e->f04 = 224.0f;
        local_24e->f08 = local_18p;
        local_24e->f0C = 0x3f800000;
        local_24e->f10 = -0x7f000001;
        local_24e->f14 = -0x1000000;
        local_24e->f18 = *(int *)&local_8h;
        local_24e->f1C = *(int *)&local_10n;
        local_28 = (S_007A2D8D_m28 *)((int)D_00F409EC->f70 + 32);
        local_28->f00 = (float)local_Cj;
        local_28->f04 = 0x43800000;
        local_28->f08 = local_18p;
        local_28->f0C = 0x3f800000;
        local_28->f10 = -0x7f000001;
        local_28->f14 = -0x1000000;
        local_28->f18 = *(int *)&local_8h;
        local_28->f1C = local_10n + local_20b;
        local_2Cj = (S_007A2D8D_m2C *)((int)D_00F409EC->f70 + 64);
        local_2Cj->f00 = (float)local_Cj + (float)local_4i;
        local_2Cj->f04 = 0x43600000;
        local_2Cj->f08 = local_18p;
        local_2Cj->f0C = 0x3f800000;
        local_2Cj->f10 = -0x7f000001;
        local_2Cj->f14 = -0x1000000;
        local_2Cj->f18 = local_8h + local_1Cf;
        local_2Cj->f1C = *(int *)&local_10n;
        local_30f = (S_007A2D8D_m30 *)((int)D_00F409EC->f70 + 96);
        local_30f->f00 = (float)local_Cj + (float)local_4i;
        local_30f->f04 = 0x43800000;
        local_30f->f08 = local_18p;
        local_30f->f0C = 0x3f800000;
        local_30f->f10 = -0x7f000001;
        local_30f->f14 = -0x1000000;
        local_30f->f18 = local_8h + local_1Cf;
        local_30f->f1C = local_10n + local_20b;
        *D_00F409EC->f78 = 0;
        D_00F409EC->f7C = 0;
        *(int *)((char *)D_00F409EC + 112) += (int)D_00F409EC->f40;
        D_00F409EC->f78++;
        local_10n = 0.25f;
        local_1Cf = 0.73046875f;
        local_34i = (S_007A3144_m3C *)D_00F409EC->f70;
        local_34i->f00 = (float)local_14a;
        local_34i->f04 = 224.0f;
        local_34i->f08 = local_18p;
        local_34i->f0C = 0x3f800000;
        local_34i->f10 = -0x7f000001;
        local_34i->f14 = -0x1000000;
        local_34i->f18 = *(int *)&local_8h;
        local_34i->f1C = *(int *)&local_10n;
        local_38g = (S_007A2D8D_m38 *)((int)D_00F409EC->f70 + 32);
        local_38g->f00 = (float)local_14a;
        local_38g->f04 = 0x43800000;
        local_38g->f08 = local_18p;
        local_38g->f0C = 0x3f800000;
        local_38g->f10 = -0x7f000001;
        local_38g->f14 = -0x1000000;
        local_38g->f18 = *(int *)&local_8h;
        local_38g->f1C = local_10n + local_20b;
        local_3Cn = (S_007A2D8D_m3C *)((int)D_00F409EC->f70 + 64);
        local_3Cn->f00 = (float)local_14a + 187.0f;
        local_3Cn->f04 = 0x43600000;
        local_3Cn->f08 = local_18p;
        local_3Cn->f0C = 0x3f800000;
        local_3Cn->f10 = -0x7f000001;
        local_3Cn->f14 = -0x1000000;
        local_3Cn->f18 = local_8h + local_1Cf;
        local_3Cn->f1C = *(int *)&local_10n;
        local_40j = (S_007A2D8D_m40 *)((int)D_00F409EC->f70 + 96);
        local_40j->f00 = (float)local_14a + 187.0f;
        local_40j->f04 = 0x43800000;
        local_40j->f08 = local_18p;
        local_40j->f0C = 0x3f800000;
        local_40j->f10 = -0x7f000001;
        local_40j->f14 = -0x1000000;
        local_40j->f18 = local_8h + local_1Cf;
        local_40j->f1C = local_10n + local_20b;
        *D_00F409EC->f78 = 0;
        D_00F409EC->f7C = 0;
    }
}

/* @draft 0x007A3144 ff7 func_007A3144 */
void func_007A3144(void)
{
    S_007A3144_m48 *local_48i;
    S_007A3144_m44 *local_44j;
    S_007A3144_m40 *local_40h;
    S_007A3144_m3C *local_3Cl;
    S_007A3144_m38 *local_38e;
    S_007A3144_m34 *local_34g;
    S_007A3144_m30 *local_30d;
    S_007A3144_m3C *local_2Ch;
    float local_28e;
    float local_24b;
    int local_20c;
    int local_1Cc;
    int local_18a;
    int local_14n;
    float local_10o;
    int local_Ck;
    float local_8i;
    int local_4i;

    local_20c = 0x3dcccccd;
    local_18a = D_00F40A00;
    local_1Cc = D_00F40A04;
    local_Ck = 67;
    local_14n = 162;
    local_4i = 100;
    local_24b = 0.390625f;
    if (func_0066DC3B(2, D_00F409EC)) {
        local_8i = 0.0f;
        local_10o = 0.5f;
        local_28e = 0.125f;
        local_2Ch = (S_007A3144_m3C *)D_00F409EC->f70;
        local_2Ch->f00 = (float)local_18a + (float)local_Ck;
        local_2Ch->f04 = (float)local_1Cc + 112.0f;
        local_2Ch->f08 = local_20c;
        local_2Ch->f0C = 0x3f800000;
        local_2Ch->f10 = -0x7f000001;
        local_2Ch->f14 = -0x1000000;
        local_2Ch->f18 = *(int *)&local_8i;
        local_2Ch->f1C = *(int *)&local_10o;
        local_30d = (S_007A3144_m30 *)((int)D_00F409EC->f70 + 32);
        local_30d->f00 = (float)local_18a + (float)local_Ck;
        local_30d->f04 = (float)local_1Cc + 112.0f + 16.0f;
        local_30d->f08 = local_20c;
        local_30d->f0C = 0x3f800000;
        local_30d->f10 = -0x7f000001;
        local_30d->f14 = -0x1000000;
        local_30d->f18 = *(int *)&local_8i;
        local_30d->f1C = local_10o + local_28e;
        local_34g = (S_007A3144_m34 *)((int)D_00F409EC->f70 + 64);
        local_34g->f00 = (float)local_18a + (float)local_Ck + (float)local_4i;
        local_34g->f04 = (float)local_1Cc + 112.0f;
        local_34g->f08 = local_20c;
        local_34g->f0C = 0x3f800000;
        local_34g->f10 = -0x7f000001;
        local_34g->f14 = -0x1000000;
        local_34g->f18 = local_8i + local_24b;
        local_34g->f1C = *(int *)&local_10o;
        local_38e = (S_007A3144_m38 *)((int)D_00F409EC->f70 + 96);
        local_38e->f00 = (float)local_18a + (float)local_Ck + (float)local_4i;
        local_38e->f04 = (float)local_1Cc + 112.0f + 16.0f;
        local_38e->f08 = local_20c;
        local_38e->f0C = 0x3f800000;
        local_38e->f10 = -0x7f000001;
        local_38e->f14 = -0x1000000;
        local_38e->f18 = local_8i + local_24b;
        local_38e->f1C = local_10o + local_28e;
        *D_00F409EC->f78 = 0;
        D_00F409EC->f7C = 0;
        *(int *)((char *)D_00F409EC + 112) += (int)D_00F409EC->f40;
        D_00F409EC->f78++;
        local_10o = 0.625f;
        local_24b = 0.3671875f;
        local_3Cl = (S_007A3144_m3C *)D_00F409EC->f70;
        local_3Cl->f00 = (float)local_18a + (float)local_14n;
        local_3Cl->f04 = (float)local_1Cc + 112.0f;
        local_3Cl->f08 = local_20c;
        local_3Cl->f0C = 0x3f800000;
        local_3Cl->f10 = -0x7f000001;
        local_3Cl->f14 = -0x1000000;
        local_3Cl->f18 = *(int *)&local_8i;
        local_3Cl->f1C = *(int *)&local_10o;
        local_40h = (S_007A3144_m40 *)((int)D_00F409EC->f70 + 32);
        local_40h->f00 = (float)local_18a + (float)local_14n;
        local_40h->f04 = (float)local_1Cc + 112.0f + 16.0f;
        local_40h->f08 = local_20c;
        local_40h->f0C = 0x3f800000;
        local_40h->f10 = -0x7f000001;
        local_40h->f14 = -0x1000000;
        local_40h->f18 = *(int *)&local_8i;
        local_40h->f1C = local_10o + local_28e;
        local_44j = (S_007A3144_m44 *)((int)D_00F409EC->f70 + 64);
        local_44j->f00 = (float)local_18a + (float)local_14n + 94.0f;
        local_44j->f04 = (float)local_1Cc + 112.0f;
        local_44j->f08 = local_20c;
        local_44j->f0C = 0x3f800000;
        local_44j->f10 = -0x7f000001;
        local_44j->f14 = -0x1000000;
        local_44j->f18 = local_8i + local_24b;
        local_44j->f1C = *(int *)&local_10o;
        local_48i = (S_007A3144_m48 *)((int)D_00F409EC->f70 + 96);
        local_48i->f00 = (float)local_18a + (float)local_14n + 94.0f;
        local_48i->f04 = (float)local_1Cc + 112.0f + 16.0f;
        local_48i->f08 = local_20c;
        local_48i->f0C = 0x3f800000;
        local_48i->f10 = -0x7f000001;
        local_48i->f14 = -0x1000000;
        local_48i->f18 = local_8i + local_24b;
        local_48i->f1C = local_10o + local_28e;
        *D_00F409EC->f78 = 0;
        D_00F409EC->f7C = 0;
    }
}

/* @draft 0x007A3566 ff7 func_007A3566 */
void func_007A3566(void)
{
    int local_8a;
    int local_4i;

    local_4i = func_00404D80() != 2;
    for (local_8a = 0; local_8a < 76; local_8a++) {
        D_00F40B98[local_8a].f00 = 255;
        D_00F40B98[local_8a].f04 = -(76 - local_8a + 4) >> 1;
        D_00F40B98[local_8a].f0C = 1;
    }
    D_00F40B98[0].f08 = 76;
    D_00F41058 = (local_4i ? 66 : 131) + D_00F40A00;
    D_00F4105C = (224 >> local_4i) + D_00F40A04;
    D_00F41060 = local_4i ? 3 : 5;
    D_00F41064 = 32 >> local_4i;
}

/* @draft 0x007A3632 ff7 func_007A3632 */
int func_007A3632(void)
{
    S_007A3632_m28 *local_28k;
    S_007A3632_m24 *local_24i;
    S_007A3632_m20 *local_20f;
    S_007A3632_m1C *local_1Cg;
    int local_18e;
    int local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    int local_4i[1];

    local_18e = D_00F40B98[0].f08;
    local_14c = 0;
    local_Ci = D_00F4105C;
    local_4i[0] = 0;
    if (local_18e > 0) {
        if (func_0066DC3B(local_18e, D_00F40930)) {
            for (local_10a = 0; local_10a < 76; local_10a++) {
                if (!D_00F40B98[local_10a].f0C) {
                    continue;
                }
                local_8h = local_10a * D_00F41060 + D_00F41058;
                *(u8 *)((char *)local_4i + 3) = D_00F40B98[local_10a].f00;
                local_1Cg = (S_007A3632_m1C *)D_00F40930->f70;
                local_1Cg->f00 = (float)local_8h;
                local_1Cg->f04 = (float)local_Ci;
                local_1Cg->f08 = 0;
                local_1Cg->f0C = 0x3f800000;
                local_1Cg->f10 = local_4i[0];
                local_1Cg->f14 = -0x1000000;
                local_20f = (S_007A3632_m20 *)((int)D_00F40930->f70 + 32);
                local_20f->f00 = (float)local_8h;
                local_20f->f04 = (float)local_Ci + (float)D_00F41064;
                local_20f->f08 = 0;
                local_20f->f0C = 0x3f800000;
                local_20f->f10 = local_4i[0];
                local_20f->f14 = -0x1000000;
                local_24i = (S_007A3632_m24 *)((int)D_00F40930->f70 + 64);
                local_24i->f00 = (float)local_8h + (float)D_00F41060;
                local_24i->f04 = (float)local_Ci;
                local_24i->f08 = 0;
                local_24i->f0C = 0x3f800000;
                local_24i->f10 = local_4i[0];
                local_24i->f14 = -0x1000000;
                local_28k = (S_007A3632_m28 *)((int)D_00F40930->f70 + 96);
                local_28k->f00 = (float)local_8h + (float)D_00F41060;
                local_28k->f04 = (float)local_Ci + (float)D_00F41064;
                local_28k->f08 = 0;
                local_28k->f0C = 0x3f800000;
                local_28k->f10 = local_4i[0];
                local_28k->f14 = -0x1000000;
                *(int *)((char *)D_00F40930 + 112) += (int)D_00F40930->f40;
                D_00F40B98[local_10a].f00 += D_00F40B98[local_10a].f04;
                if (D_00F40B98[local_10a].f00 <= 0) {
                    D_00F40B98[local_10a].f0C = 0;
                    D_00F40B98[0].f08--;
                }
            }
        }
    } else {
        local_14c = 1;
    }
    return local_14c;
}
