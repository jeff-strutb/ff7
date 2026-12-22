#include "game.h"

/* @draft 0x006C5780 ff7 func_006C5780 */
void func_006C5780(void)
{
}

/* @draft 0x006C5785 ff7 func_006C5785 */
void func_006C5785(int arg0)
{
    S_006C5785_m44 *local_44i;
    S_006C5785_m40 *local_40k;
    S_006C5785_m3C *local_3Ck;
    S_006C6DD4_m48 *local_38h;
    S_006C5785_m34 *local_34f;
    S_006C5785_m30 *local_30g;
    S_006C5785_m2C *local_2Cg;
    S_006C6DD4_m38 *local_28e;
    float local_24b;
    float local_20c;
    float local_1Cc;
    float local_18a;
    S_006C5785_m14 *local_14n;
    S_006C5785_m10 *local_10o;
    S_006C5785_mC *local_Ck;
    S_006C380E_m8 *local_8i;
    int local_4i[1];

    if (D_00BE4498 && func_006C3DB2()) {
        *(u8 *)local_4i = 0;
        *(u8 *)((char *)local_4i + 1) = local_4i[0];
        *(u8 *)((char *)local_4i + 2) = *(u8 *)((char *)local_4i + 1);
        *(u8 *)((char *)local_4i + 3) = D_00BEC998;
        if (func_0066DC3B(1, D_00DB25F0)) {
            local_8i = (S_006C380E_m8 *)D_00DB25F0->f70;
            local_8i->f00 = 0.0f;
            local_8i->f04 = 332.0f;
            local_8i->f08 = 0;
            local_8i->f0C = 0x3f800000;
            local_8i->f10 = local_4i[0];
            local_8i->f14 = -0x1000000;
            local_Ck = (S_006C5785_mC *)((int)D_00DB25F0->f70 + 32);
            local_Ck->f00 = 0;
            local_Ck->f04 = 0x43f00000;
            local_Ck->f08 = 0;
            local_Ck->f0C = 0x3f800000;
            local_Ck->f10 = local_4i[0];
            local_Ck->f14 = -0x1000000;
            local_10o = (S_006C5785_m10 *)((int)D_00DB25F0->f70 + 64);
            local_10o->f00 = 0x44200000;
            local_10o->f04 = 0x43a60000;
            local_10o->f08 = 0;
            local_10o->f0C = 0x3f800000;
            local_10o->f10 = local_4i[0];
            local_10o->f14 = -0x1000000;
            local_14n = (S_006C5785_m14 *)((int)D_00DB25F0->f70 + 96);
            local_14n->f00 = 0x44200000;
            local_14n->f04 = 0x43f00000;
            local_14n->f08 = 0;
            local_14n->f0C = 0x3f800000;
            local_14n->f10 = local_4i[0];
            local_14n->f14 = -0x1000000;
        }
    }
    switch (D_0091065C) {
    case 0:
        return;
    case 1:
        if (D_00DB3651 != 2) {
            return;
        }
        D_00DB5250 = D_00DB4C18->f98 + D_00DB3688[D_00DB5264].f00 * 88 + (D_00DB3688[D_00DB5264].f00 ? 16 : 0) + (-36);
        D_00DB5254 = D_00DB4C18->f9A + D_00DB3688[D_00DB5264].f04 * 24 + 14;
        break;
    case 24:
        if (D_00DB3668 != 2 || D_00DB4E50) {
            return;
        }
        D_00DB5250 = D_00DB4C18->fE40 - 36;
        D_00DB5254 = D_00DB4C18->fE42 + D_00DB3688[D_00DB5268].f11C * 30 + 22;
        break;
    case 2:
    case 3:
        D_00DB5250 = *(s16 *)((char *)D_00DB4C18 + D_0091065C * 152) - 36;
        D_00DB5254 = *(s16 *)((char *)D_00DB4C18 + D_0091065C * 152 + 2) + 16;
        break;
    case 5:
        if (D_00DB3655 != 2) {
            return;
        }
        D_00DB5250 = 40;
        D_00DB5254 = D_00DB3688[D_00DB5264].f3C * 32 + 364;
        break;
    case 6:
        if (D_00DB3656 != 2) {
            return;
        }
        D_00DB5250 = D_00DB3688[D_00DB5264].f70 * 156 - 6;
        D_00DB5254 = D_00DB3688[D_00DB5264].f74 * 32 + 364;
        break;
    case 7:
        if (D_00DB3657 != 2) {
            return;
        }
        D_00DB5250 = 60;
        D_00DB5254 = D_00DB3688[D_00DB5264].fAC * 32 + 364;
        break;
    case 4:
        if (D_00DB3654 != 2) {
            return;
        }
        D_00DB5250 = D_00DB3688[D_00DB5264].fE0 ? 240 : 0;
        D_00DB5254 = D_00DB3688[D_00DB5264].fE4 * 32 + 364;
        break;
    case 20:
        if (D_00DB3664 != 2) {
            return;
        }
        D_00DB5250 = D_00DB4C18->fBE0 - 36;
        D_00DB5254 = D_00DB4C18->fBE2 + D_00DB3688[D_00DB5264].f154 * 24 + 14;
        break;
    case 19:
        if (D_00DB3663 != 2) {
            return;
        }
        D_00DB5250 = D_00DB4C18->fB48 - 36;
        D_00DB5254 = D_00DB4C18->fB4A + D_00DB3688[0].f6CC * 32 + 16;
        break;
    case 28:
        if (D_00DB366C != 2) {
            return;
        }
        if (!D_00DB3684) {
            D_00DB5250 = D_00DB4C18->f10A0 + D_00DB3688[0].f188 * 144 + 40;
            D_00DB5254 = D_00DB4C18->f10A2 + 62;
        } else {
            return;
        }
        break;
    case 9:
        if (D_00DB3659 != 2) {
            return;
        }
        D_00DB5250 = D_00DB4C18->f558 + D_00DB3688[0].f1C0 * (func_006DACD8() + 64) + 20;
        D_00DB5254 = D_00DB4C18->f55A + 62;
        break;
    default:
        return;
    }
    if (!func_0041AAD7(128) && func_006C3DB2()) {
        if (func_0066DC3B(1, D_00DB25B4)) {
            local_18a = 0.75f;
            local_1Cc = 0.0625f;
            local_20c = 0.1875f;
            local_24b = 0.1015625f;
            local_28e = (S_006C6DD4_m38 *)D_00DB25B4->f70;
            local_28e->f00 = (float)D_00DB5250;
            local_28e->f04 = (float)D_00DB5254;
            local_28e->f08 = 0x3c1374bc;
            local_28e->f0C = 0x3f800000;
            local_28e->f10 = -0x7f000001;
            local_28e->f14 = -0x1000000;
            local_28e->f18 = *(int *)&local_18a;
            local_28e->f1C = *(int *)&local_1Cc;
            local_2Cg = (S_006C5785_m2C *)((int)D_00DB25B4->f70 + 32);
            local_2Cg->f00 = (float)D_00DB5250;
            local_2Cg->f04 = (float)D_00DB5254 + 26.0f;
            local_2Cg->f08 = 0x3c1374bc;
            local_2Cg->f0C = 0x3f800000;
            local_2Cg->f10 = -0x7f000001;
            local_2Cg->f14 = -0x1000000;
            local_2Cg->f18 = *(int *)&local_18a;
            local_2Cg->f1C = local_1Cc + local_24b;
            local_30g = (S_006C5785_m30 *)((int)D_00DB25B4->f70 + 64);
            local_30g->f00 = (float)D_00DB5250 + 48.0f;
            local_30g->f04 = (float)D_00DB5254;
            local_30g->f08 = 0x3c1374bc;
            local_30g->f0C = 0x3f800000;
            local_30g->f10 = -0x7f000001;
            local_30g->f14 = -0x1000000;
            local_30g->f18 = local_18a + local_20c;
            local_30g->f1C = *(int *)&local_1Cc;
            local_34f = (S_006C5785_m34 *)((int)D_00DB25B4->f70 + 96);
            local_34f->f00 = (float)D_00DB5250 + 48.0f;
            local_34f->f04 = (float)D_00DB5254 + 26.0f;
            local_34f->f08 = 0x3c1374bc;
            local_34f->f0C = 0x3f800000;
            local_34f->f10 = -0x7f000001;
            local_34f->f14 = -0x1000000;
            local_34f->f18 = local_18a + local_20c;
            local_34f->f1C = local_1Cc + local_24b;
            *D_00DB25B4->f78 = 1;
            D_00DB25B4->f7C = (S_00428FFC_mC *)1;
        }
        if (func_0066DC3B(1, D_00DB25C4)) {
            local_18a = 0.1875f;
            local_1Cc = 0.59375f;
            local_24b = 0.03125f;
            local_38h = (S_006C6DD4_m48 *)D_00DB25C4->f70;
            local_38h->f00 = (float)D_00DB5250;
            local_38h->f04 = (float)D_00DB5254 + 24.0f;
            local_38h->f08 = 0x3c1374bc;
            local_38h->f0C = 0x3f800000;
            local_38h->f10 = -0x7f000001;
            local_38h->f14 = -0x1000000;
            local_38h->f18 = *(int *)&local_18a;
            local_38h->f1C = *(int *)&local_1Cc;
            local_3Ck = (S_006C5785_m3C *)((int)D_00DB25C4->f70 + 32);
            local_3Ck->f00 = (float)D_00DB5250;
            local_3Ck->f04 = (float)D_00DB5254 + 24.0f + 8.0f;
            local_3Ck->f08 = 0x3c1374bc;
            local_3Ck->f0C = 0x3f800000;
            local_3Ck->f10 = -0x7f000001;
            local_3Ck->f14 = -0x1000000;
            local_3Ck->f18 = *(int *)&local_18a;
            local_3Ck->f1C = local_1Cc + local_24b;
            local_40k = (S_006C5785_m40 *)((int)D_00DB25C4->f70 + 64);
            local_40k->f00 = (float)D_00DB5250 + 48.0f;
            local_40k->f04 = (float)D_00DB5254 + 24.0f;
            local_40k->f08 = 0x3c1374bc;
            local_40k->f0C = 0x3f800000;
            local_40k->f10 = -0x7f000001;
            local_40k->f14 = -0x1000000;
            local_40k->f18 = local_18a + local_20c;
            local_40k->f1C = *(int *)&local_1Cc;
            local_44i = (S_006C5785_m44 *)((int)D_00DB25C4->f70 + 96);
            local_44i->f00 = (float)D_00DB5250 + 48.0f;
            local_44i->f04 = (float)D_00DB5254 + 24.0f + 8.0f;
            local_44i->f08 = 0x3c1374bc;
            local_44i->f0C = 0x3f800000;
            local_44i->f10 = -0x7f000001;
            local_44i->f14 = -0x1000000;
            local_44i->f18 = local_18a + local_20c;
            local_44i->f1C = local_1Cc + local_24b;
            *D_00DB25C4->f78 = 1;
            D_00DB25C4->f7C = (S_00428FFC_mC *)1;
        }
    }
}

/* @draft 0x006C61E2 ff7 func_006C61E2 */
void func_006C61E2(int arg0)
{
    S_006C61E2_m48 *local_48i;
    S_006C61E2_m44 *local_44j;
    S_006C61E2_m40 *local_40h;
    S_006C72E7_m44 *local_3Cl;
    S_006C61E2_m38 *local_38e;
    S_006C61E2_m34 *local_34g;
    S_006C61E2_m30 *local_30d;
    S_006F3646_m38 *local_2Ch;
    float local_28e;
    float local_24b;
    float local_20c;
    float local_1Cc;
    S_006C61E2_m18 *local_18a;
    S_006C61E2_m14 *local_14n;
    S_006C61E2_m10 *local_10o;
    S_006C380E_m8 *local_Ck;
    int local_8i;
    int local_4i[1];

    if (D_00BE4498 && func_006C3DB2()) {
        local_8i = D_00DB2648 + 166;
        *(u8 *)local_4i = 0;
        *(u8 *)((char *)local_4i + 1) = local_4i[0];
        *(u8 *)((char *)local_4i + 2) = *(u8 *)((char *)local_4i + 1);
        *(u8 *)((char *)local_4i + 3) = D_00BEC998;
        if (func_0066DC3B(1, D_00DB25F0)) {
            local_Ck = (S_006C380E_m8 *)D_00DB25F0->f70;
            local_Ck->f00 = (float)D_00DB2644 + 0.0f;
            local_Ck->f04 = (float)local_8i;
            local_Ck->f08 = 0;
            local_Ck->f0C = 0x3f800000;
            local_Ck->f10 = local_4i[0];
            local_Ck->f14 = -0x1000000;
            local_10o = (S_006C61E2_m10 *)((int)D_00DB25F0->f70 + 32);
            local_10o->f00 = (float)D_00DB2644 + 0.0f;
            local_10o->f04 = (float)D_00DB2648 + 240.0f;
            local_10o->f08 = 0;
            local_10o->f0C = 0x3f800000;
            local_10o->f10 = local_4i[0];
            local_10o->f14 = -0x1000000;
            local_14n = (S_006C61E2_m14 *)((int)D_00DB25F0->f70 + 64);
            local_14n->f00 = (float)D_00DB2644 + 320.0f;
            local_14n->f04 = (float)local_8i;
            local_14n->f08 = 0;
            local_14n->f0C = 0x3f800000;
            local_14n->f10 = local_4i[0];
            local_14n->f14 = -0x1000000;
            local_18a = (S_006C61E2_m18 *)((int)D_00DB25F0->f70 + 96);
            local_18a->f00 = (float)D_00DB2644 + 320.0f;
            local_18a->f04 = (float)D_00DB2648 + 240.0f;
            local_18a->f08 = 0;
            local_18a->f0C = 0x3f800000;
            local_18a->f10 = local_4i[0];
            local_18a->f14 = -0x1000000;
        }
    }
    switch (D_0091065C) {
    case 0:
        return;
    case 1:
        if (D_00DB3651 != 2) {
            return;
        }
        D_00DB5250 = D_00DB4C18->f98 + D_00DB3688[D_00DB5264].f00 * 44 + (D_00DB3688[D_00DB5264].f00 ? 8 : 0) + (-18);
        D_00DB5254 = D_00DB4C18->f9A + D_00DB3688[D_00DB5264].f04 * 12 + 7;
        break;
    case 24:
        if (D_00DB3668 != 2 || D_00DB4E50) {
            return;
        }
        D_00DB5250 = D_00DB4C18->fE40 - 18;
        D_00DB5254 = D_00DB4C18->fE42 + D_00DB3688[D_00DB5268].f11C * 15 + 11;
        break;
    case 2:
    case 3:
        D_00DB5250 = *(s16 *)((char *)D_00DB4C18 + D_0091065C * 152) - 18;
        D_00DB5254 = *(s16 *)((char *)D_00DB4C18 + D_0091065C * 152 + 2) + 8;
        break;
    case 5:
        if (D_00DB3655 != 2) {
            return;
        }
        D_00DB5250 = 20;
        D_00DB5254 = D_00DB3688[D_00DB5264].f3C * 16 + 182;
        break;
    case 6:
        if (D_00DB3656 != 2) {
            return;
        }
        D_00DB5250 = D_00DB3688[D_00DB5264].f70 * 78 - 3;
        D_00DB5254 = D_00DB3688[D_00DB5264].f74 * 16 + 182;
        break;
    case 7:
        if (D_00DB3657 != 2) {
            return;
        }
        D_00DB5250 = 30;
        D_00DB5254 = D_00DB3688[D_00DB5264].fAC * 16 + 182;
        break;
    case 4:
        if (D_00DB3654 != 2) {
            return;
        }
        D_00DB5250 = D_00DB3688[D_00DB5264].fE0 ? 120 : 0;
        D_00DB5254 = D_00DB3688[D_00DB5264].fE4 * 16 + 182;
        break;
    case 20:
        if (D_00DB3664 != 2) {
            return;
        }
        D_00DB5250 = D_00DB4C18->fBE0 - 18;
        D_00DB5254 = D_00DB4C18->fBE2 + D_00DB3688[D_00DB5264].f154 * 16 + 8;
        break;
    case 19:
        if (D_00DB3663 != 2) {
            return;
        }
        D_00DB5250 = D_00DB4C18->fB48 - 18;
        D_00DB5254 = D_00DB4C18->fB4A + D_00DB3688[0].f6CC * 16 + 8;
        break;
    case 28:
        if (D_00DB366C != 2) {
            return;
        }
        if (!D_00DB3684) {
            D_00DB5250 = D_00DB4C18->f10A0 + D_00DB3688[0].f188 * 72 + 20;
            D_00DB5254 = D_00DB4C18->f10A2 + 31;
        } else {
            return;
        }
        break;
    case 9:
        if (D_00DB3659 != 2) {
            return;
        }
        D_00DB5250 = D_00DB4C18->f558 + D_00DB3688[0].f1C0 * (func_006DACEA() + 32) + 10;
        D_00DB5254 = D_00DB4C18->f55A + 31;
        break;
    default:
        return;
    }
    if (!func_0041AAD7(128) && func_006C3DB2()) {
        D_00DB5250 += D_00DB2644;
        D_00DB5254 += D_00DB2648;
        if (func_0066DC3B(1, D_00DB2634)) {
            local_1Cc = 0.875f;
            local_20c = 0.03125f;
            local_24b = 0.09375f;
            local_28e = 0.05078125f;
            local_2Ch = (S_006F3646_m38 *)D_00DB2634->f70;
            local_2Ch->f00 = (float)D_00DB5250;
            local_2Ch->f04 = (float)D_00DB5254;
            local_2Ch->f08 = 0x3c1374bc;
            local_2Ch->f0C = 0x3f800000;
            local_2Ch->f10 = -0x7f000001;
            local_2Ch->f14 = -0x1000000;
            local_2Ch->f18 = *(int *)&local_1Cc;
            local_2Ch->f1C = *(int *)&local_20c;
            local_30d = (S_006C61E2_m30 *)((int)D_00DB2634->f70 + 32);
            local_30d->f00 = (float)D_00DB5250;
            local_30d->f04 = (float)D_00DB5254 + 13.0f;
            local_30d->f08 = 0x3c1374bc;
            local_30d->f0C = 0x3f800000;
            local_30d->f10 = -0x7f000001;
            local_30d->f14 = -0x1000000;
            local_30d->f18 = *(int *)&local_1Cc;
            local_30d->f1C = local_20c + local_28e;
            local_34g = (S_006C61E2_m34 *)((int)D_00DB2634->f70 + 64);
            local_34g->f00 = (float)D_00DB5250 + 24.0f;
            local_34g->f04 = (float)D_00DB5254;
            local_34g->f08 = 0x3c1374bc;
            local_34g->f0C = 0x3f800000;
            local_34g->f10 = -0x7f000001;
            local_34g->f14 = -0x1000000;
            local_34g->f18 = local_1Cc + local_24b;
            local_34g->f1C = *(int *)&local_20c;
            local_38e = (S_006C61E2_m38 *)((int)D_00DB2634->f70 + 96);
            local_38e->f00 = (float)D_00DB5250 + 24.0f;
            local_38e->f04 = (float)D_00DB5254 + 13.0f;
            local_38e->f08 = 0x3c1374bc;
            local_38e->f0C = 0x3f800000;
            local_38e->f10 = -0x7f000001;
            local_38e->f14 = -0x1000000;
            local_38e->f18 = local_1Cc + local_24b;
            local_38e->f1C = local_20c + local_28e;
            *D_00DB2634->f78 = 1;
            D_00DB2634->f7C = (S_00428FFC_mC *)1;
        }
        if (func_0066DC3B(1, D_00DB2638)) {
            local_1Cc = 0.1015625f;
            local_20c = 0.296875f;
            local_28e = 0.015625f;
            local_3Cl = (S_006C72E7_m44 *)D_00DB2638->f70;
            local_3Cl->f00 = (float)D_00DB5250;
            local_3Cl->f04 = (float)D_00DB5254 + 12.0f;
            local_3Cl->f08 = 0x3c1374bc;
            local_3Cl->f0C = 0x3f800000;
            local_3Cl->f10 = -0x7f000001;
            local_3Cl->f14 = -0x1000000;
            local_3Cl->f18 = *(int *)&local_1Cc;
            local_3Cl->f1C = *(int *)&local_20c;
            local_40h = (S_006C61E2_m40 *)((int)D_00DB2638->f70 + 32);
            local_40h->f00 = (float)D_00DB5250;
            local_40h->f04 = (float)D_00DB5254 + 12.0f + 4.0f;
            local_40h->f08 = 0x3c1374bc;
            local_40h->f0C = 0x3f800000;
            local_40h->f10 = -0x7f000001;
            local_40h->f14 = -0x1000000;
            local_40h->f18 = *(int *)&local_1Cc;
            local_40h->f1C = local_20c + local_28e;
            local_44j = (S_006C61E2_m44 *)((int)D_00DB2638->f70 + 64);
            local_44j->f00 = (float)D_00DB5250 + 24.0f;
            local_44j->f04 = (float)D_00DB5254 + 12.0f;
            local_44j->f08 = 0x3c1374bc;
            local_44j->f0C = 0x3f800000;
            local_44j->f10 = -0x7f000001;
            local_44j->f14 = -0x1000000;
            local_44j->f18 = local_1Cc + local_24b;
            local_44j->f1C = *(int *)&local_20c;
            local_48i = (S_006C61E2_m48 *)((int)D_00DB2638->f70 + 96);
            local_48i->f00 = (float)D_00DB5250 + 24.0f;
            local_48i->f04 = (float)D_00DB5254 + 12.0f + 4.0f;
            local_48i->f08 = 0x3c1374bc;
            local_48i->f0C = 0x3f800000;
            local_48i->f10 = -0x7f000001;
            local_48i->f14 = -0x1000000;
            local_48i->f18 = local_1Cc + local_24b;
            local_48i->f1C = local_20c + local_28e;
            *D_00DB2638->f78 = 1;
            D_00DB2638->f7C = (S_00428FFC_mC *)1;
        }
    }
}

/* @draft 0x006C6C9E ff7 func_006C6C9E */
void func_006C6C9E(int arg0)
{
}

/* @draft 0x006C6CA3 ff7 func_006C6CA3 */
void func_006C6CA3(int arg0)
{
}

/* @draft 0x006C6CA8 ff7 func_006C6CA8 */
s16 func_006C6CA8(s16 arg0)
{
    return D_00DB3650[arg0];
}

/* @draft 0x006C6CB9 ff7 func_006C6CB9 */
void func_006C6CB9(s16 arg0, s16 arg1, s16 arg2)
{
    D_00DB3650[arg2] = 1;
    if (arg0 != -1 && arg1 != -1) {
        *(s16 *)((char *)D_00DB4C18 + arg2 * 152) = arg0;
        *(s16 *)((char *)D_00DB4C18 + arg2 * 152 + 2) = arg1;
    }
    *(s16 *)((char *)D_00DB4C18 + arg2 * 152 + 8) = *(s16 *)((char *)D_00DB4C18 + arg2 * 152 + 4) / 2;
    *(s16 *)((char *)D_00DB4C18 + arg2 * 152 + 10) = *(s16 *)((char *)D_00DB4C18 + arg2 * 152 + 6) / 2;
    *(s16 *)((char *)D_00DB4C18 + arg2 * 152 + 12) = 2;
    *(s16 *)((char *)D_00DB4C18 + arg2 * 152 + 14) = 2;
    ((int (*)())D_0090FCF8[arg2])();
}

/* @draft 0x006C6DA1 ff7 func_006C6DA1 */
void func_006C6DA1(s16 arg0)
{
    D_00DB3650[arg0] = 3;
}

/* @draft 0x006C6DB1 ff7 func_006C6DB1 */
void func_006C6DB1(void)
{
    D_0090FE78 = 0;
    D_00DB367C = -256;
    D_00DB3680 = -256;
}

/* @draft 0x006C6DD4 ff7 func_006C6DD4 */
void func_006C6DD4(int arg0, s16 arg1, s16 arg2)
{
    S_006C6DD4_m54 *local_54i;
    S_006C6DD4_m50 *local_50j;
    S_006C6DD4_m4C *local_4Cj;
    S_006C6DD4_m48 *local_48h;
    S_006C6DD4_m44 *local_44h;
    S_006C6DD4_m40 *local_40f;
    S_006C6DD4_m3C *local_3C;
    S_006C6DD4_m38 *local_38c;
    int unused_34o;
    int local_30e;
    float local_2Ce;
    float local_28c;
    int local_24c;
    float local_20p;
    int unused_1Cn;
    float local_18n;
    float local_14n;
    int local_10o;
    float local_Ck;
    S_00428FFC_mC *local_8i;
    int local_4i;

    if (D_00DB4CC0) {
        if (D_00DB4CC0 == 2) {
            local_18n = 0.3125f;
            local_20p = 0.125f;
            local_24c = 7;
            local_8i = D_00DB25B0;
            local_2Ce = 0.125f;
            local_4i = 32;
            local_Ck = 0.1875f;
            local_14n = 0.59375f;
            local_10o = 0x3c23d70a;
            local_30e = 0x3c257a78;
        } else {
            local_18n = 0.75f;
            local_20p = 0.0625f;
            local_24c = 1;
            local_8i = D_00DB25B4;
            local_2Ce = 0.1015625f;
            local_4i = 26;
            local_Ck = 0.1875f;
            local_14n = 0.59375f;
            local_30e = 0x3c257a78;
            local_10o = local_30e;
        }
    } else {
        local_18n = 0.5625f;
        local_20p = 0.0625f;
        local_24c = 1;
        local_8i = D_00DB25B4;
        local_2Ce = 0.1015625f;
        local_4i = 26;
        local_Ck = 0.0f;
        local_14n = 0.59375f;
        local_30e = 0x3c257a78;
        local_10o = local_30e;
    }
    if (func_006C3DB2()) {
        if (func_0066DC3B(1, local_8i)) {
            local_28c = 0.1875f;
            local_38c = (S_006C6DD4_m38 *)local_8i->f70;
            local_38c->f00 = (float)arg1;
            local_38c->f04 = (float)arg2;
            local_38c->f08 = local_10o;
            local_38c->f0C = 0x3f800000;
            local_38c->f10 = -0x7f000001;
            local_38c->f14 = -0x1000000;
            local_38c->f18 = *(int *)&local_18n;
            local_38c->f1C = *(int *)&local_20p;
            local_3C = (S_006C6DD4_m3C *)((int)local_8i->f70 + 32);
            local_3C->f00 = (float)arg1;
            local_3C->f04 = (float)arg2 + (float)local_4i;
            local_3C->f08 = local_10o;
            local_3C->f0C = 0x3f800000;
            local_3C->f10 = -0x7f000001;
            local_3C->f14 = -0x1000000;
            local_3C->f18 = *(int *)&local_18n;
            local_3C->f1C = local_20p + local_2Ce;
            local_40f = (S_006C6DD4_m40 *)((int)local_8i->f70 + 64);
            local_40f->f00 = (float)arg1 + 48.0f;
            local_40f->f04 = (float)arg2;
            local_40f->f08 = local_10o;
            local_40f->f0C = 0x3f800000;
            local_40f->f10 = -0x7f000001;
            local_40f->f14 = -0x1000000;
            local_40f->f18 = local_18n + local_28c;
            local_40f->f1C = *(int *)&local_20p;
            local_44h = (S_006C6DD4_m44 *)((int)local_8i->f70 + 96);
            local_44h->f00 = (float)arg1 + 48.0f;
            local_44h->f04 = (float)arg2 + (float)local_4i;
            local_44h->f08 = local_10o;
            local_44h->f0C = 0x3f800000;
            local_44h->f10 = -0x7f000001;
            local_44h->f14 = -0x1000000;
            local_44h->f18 = local_18n + local_28c;
            local_44h->f1C = local_20p + local_2Ce;
            *local_8i->f78 = local_24c;
            local_8i->f7C = (S_00428FFC_mC *)local_24c;
        }
        if (func_0066DC3B(1, D_00DB25C4)) {
            local_2Ce = 0.03125f;
            local_48h = (S_006C6DD4_m48 *)D_00DB25C4->f70;
            local_48h->f00 = (float)arg1;
            local_48h->f04 = (float)arg2 + 24.0f;
            local_48h->f08 = local_30e;
            local_48h->f0C = 0x3f800000;
            local_48h->f10 = -0x7f000001;
            local_48h->f14 = -0x1000000;
            local_48h->f18 = *(int *)&local_Ck;
            local_48h->f1C = *(int *)&local_14n;
            local_4Cj = (S_006C6DD4_m4C *)((int)D_00DB25C4->f70 + 32);
            local_4Cj->f00 = (float)arg1;
            local_4Cj->f04 = (float)arg2 + 24.0f + 8.0f;
            local_4Cj->f08 = local_30e;
            local_4Cj->f0C = 0x3f800000;
            local_4Cj->f10 = -0x7f000001;
            local_4Cj->f14 = -0x1000000;
            local_4Cj->f18 = *(int *)&local_Ck;
            local_4Cj->f1C = local_14n + local_2Ce;
            local_50j = (S_006C6DD4_m50 *)((int)D_00DB25C4->f70 + 64);
            local_50j->f00 = (float)arg1 + 48.0f;
            local_50j->f04 = (float)arg2 + 24.0f;
            local_50j->f08 = local_30e;
            local_50j->f0C = 0x3f800000;
            local_50j->f10 = -0x7f000001;
            local_50j->f14 = -0x1000000;
            local_50j->f18 = local_Ck + local_28c;
            local_50j->f1C = *(int *)&local_14n;
            local_54i = (S_006C6DD4_m54 *)((int)D_00DB25C4->f70 + 96);
            local_54i->f00 = (float)arg1 + 48.0f;
            local_54i->f04 = (float)arg2 + 24.0f + 8.0f;
            local_54i->f08 = local_30e;
            local_54i->f0C = 0x3f800000;
            local_54i->f10 = -0x7f000001;
            local_54i->f14 = -0x1000000;
            local_54i->f18 = local_Ck + local_28c;
            local_54i->f1C = local_14n + local_2Ce;
            *D_00DB25C4->f78 = 1;
            D_00DB25C4->f7C = (S_00428FFC_mC *)1;
        }
    }
}

/* @draft 0x006C72E7 ff7 func_006C72E7 */
void func_006C72E7(int arg0, s16 arg1, s16 arg2)
{
    S_006C72E7_m50 *local_50i;
    S_006C72E7_m4C *local_4Cm;
    S_006C72E7_m48 *local_48g;
    S_006C72E7_m44 *local_44h;
    S_006C72E7_m40 *local_40i;
    S_006C72E7_m3C *local_3Ci;
    S_006C72E7_m38 *local_38f;
    S_006F3646_m38 *local_34;
    int unused_30o;
    int local_2Ch;
    float local_28b;
    float local_24c;
    int local_20p;
    float local_1Cd;
    int unused_18k;
    float local_14n;
    float local_10o;
    int local_Ck;
    float local_8i;
    int local_4i;

    if (D_00DB4CC0) {
        if (D_00DB4CC0 == 2) {
            local_14n = 0.15625f;
            local_1Cd = 0.0625f;
            local_20p = 7;
            local_28b = 0.0625f;
            local_4i = 16;
            local_8i = 0.1015625f;
            local_10o = 0.296875f;
            local_Ck = 0x3c23d70a;
            local_2Ch = 0x3c257a78;
        } else {
            local_14n = 0.875f;
            local_1Cd = 0.03125f;
            local_20p = 1;
            local_28b = 0.05078125f;
            local_4i = 13;
            local_8i = 0.1015625f;
            local_10o = 0.296875f;
            local_2Ch = 0x3c257a78;
            local_Ck = local_2Ch;
        }
    } else {
        local_14n = 0.78125f;
        local_1Cd = 0.03125f;
        local_20p = 1;
        local_28b = 0.05078125f;
        local_4i = 13;
        local_8i = 0.0f;
        local_10o = 0.296875f;
        local_2Ch = 0x3c257a78;
        local_Ck = local_2Ch;
    }
    if (func_006C3DB2()) {
        if (func_0066DC3B(1, D_00DB2634)) {
            local_24c = 0.09375f;
            local_34 = (S_006F3646_m38 *)D_00DB2634->f70;
            local_34->f00 = (float)arg1;
            local_34->f04 = (float)arg2;
            local_34->f08 = local_Ck;
            local_34->f0C = 0x3f800000;
            local_34->f10 = -0x7f000001;
            local_34->f14 = -0x1000000;
            local_34->f18 = *(int *)&local_14n;
            local_34->f1C = *(int *)&local_1Cd;
            local_38f = (S_006C72E7_m38 *)((int)D_00DB2634->f70 + 32);
            local_38f->f00 = (float)arg1;
            local_38f->f04 = (float)arg2 + (float)local_4i;
            local_38f->f08 = local_Ck;
            local_38f->f0C = 0x3f800000;
            local_38f->f10 = -0x7f000001;
            local_38f->f14 = -0x1000000;
            local_38f->f18 = *(int *)&local_14n;
            local_38f->f1C = local_1Cd + local_28b;
            local_3Ci = (S_006C72E7_m3C *)((int)D_00DB2634->f70 + 64);
            local_3Ci->f00 = (float)arg1 + 24.0f;
            local_3Ci->f04 = (float)arg2;
            local_3Ci->f08 = local_Ck;
            local_3Ci->f0C = 0x3f800000;
            local_3Ci->f10 = -0x7f000001;
            local_3Ci->f14 = -0x1000000;
            local_3Ci->f18 = local_14n + local_24c;
            local_3Ci->f1C = *(int *)&local_1Cd;
            local_40i = (S_006C72E7_m40 *)((int)D_00DB2634->f70 + 96);
            local_40i->f00 = (float)arg1 + 24.0f;
            local_40i->f04 = (float)arg2 + (float)local_4i;
            local_40i->f08 = local_Ck;
            local_40i->f0C = 0x3f800000;
            local_40i->f10 = -0x7f000001;
            local_40i->f14 = -0x1000000;
            local_40i->f18 = local_14n + local_24c;
            local_40i->f1C = local_1Cd + local_28b;
            *D_00DB2634->f78 = local_20p;
            D_00DB2634->f7C = (S_00428FFC_mC *)local_20p;
        }
        if (func_0066DC3B(1, D_00DB2638)) {
            local_28b = 0.015625f;
            local_44h = (S_006C72E7_m44 *)D_00DB2638->f70;
            local_44h->f00 = (float)arg1;
            local_44h->f04 = (float)arg2 + 12.0f;
            local_44h->f08 = local_2Ch;
            local_44h->f0C = 0x3f800000;
            local_44h->f10 = -0x7f000001;
            local_44h->f14 = -0x1000000;
            local_44h->f18 = *(int *)&local_8i;
            local_44h->f1C = *(int *)&local_10o;
            local_48g = (S_006C72E7_m48 *)((int)D_00DB2638->f70 + 32);
            local_48g->f00 = (float)arg1;
            local_48g->f04 = (float)arg2 + 12.0f + 4.0f;
            local_48g->f08 = local_2Ch;
            local_48g->f0C = 0x3f800000;
            local_48g->f10 = -0x7f000001;
            local_48g->f14 = -0x1000000;
            local_48g->f18 = *(int *)&local_8i;
            local_48g->f1C = local_10o + local_28b;
            local_4Cm = (S_006C72E7_m4C *)((int)D_00DB2638->f70 + 64);
            local_4Cm->f00 = (float)arg1 + 24.0f;
            local_4Cm->f04 = (float)arg2 + 12.0f;
            local_4Cm->f08 = local_2Ch;
            local_4Cm->f0C = 0x3f800000;
            local_4Cm->f10 = -0x7f000001;
            local_4Cm->f14 = -0x1000000;
            local_4Cm->f18 = local_8i + local_24c;
            local_4Cm->f1C = *(int *)&local_10o;
            local_50i = (S_006C72E7_m50 *)((int)D_00DB2638->f70 + 96);
            local_50i->f00 = (float)arg1 + 24.0f;
            local_50i->f04 = (float)arg2 + 12.0f + 4.0f;
            local_50i->f08 = local_2Ch;
            local_50i->f0C = 0x3f800000;
            local_50i->f10 = -0x7f000001;
            local_50i->f14 = -0x1000000;
            local_50i->f18 = local_8i + local_24c;
            local_50i->f1C = local_10o + local_28b;
            *D_00DB2638->f78 = 1;
            D_00DB2638->f7C = (S_00428FFC_mC *)1;
        }
    }
}

/* @draft 0x006C77EE ff7 func_006C77EE */
void func_006C77EE(int arg0, s16 arg1, s16 arg2)
{
    int unused_8l[2];
}

/* @draft 0x006C77F8 ff7 func_006C77F8 */
void func_006C77F8(int arg0, s16 arg1, s16 arg2)
{
}

/* @draft 0x006C77FD ff7 func_006C77FD */
void func_006C77FD(int arg0, s16 arg1)
{
    int unused_28[3];
    s16 local_1Ci;
    int unused_18p[2];
    s16 local_10c;
    int unused_Cl;
    s16 local_8g[2];
    s16 local_4i[2];

    local_8g[0] = 0;
    local_8g[1] = 0;
    local_4i[0] = 0;
    local_4i[1] = 0;
    if (!D_00BD2828[arg1].f18) {
        D_00DB4CC0 = 1;
        local_10c = D_00BE44D0[arg1].f00 - 48;
    } else {
        D_00DB4CC0 = 0;
        local_10c = D_00BE44D0[arg1].f00;
    }
    local_1Ci = D_00BE44D0[arg1].f02;
    local_10c &= 0xfffe;
    local_1Ci &= 0xfffe;
    if (D_00BEC99C || D_00DB4EB8) {
        local_10c = 64;
        local_1Ci = 268;
        if (D_00DB352C & 8) {
            D_00DB4CC0 = 2;
        } else {
            D_00DB4CC0 = 1;
        }
    }
    if (!D_0090FE78) {
        if (local_10c >= 0 && (local_10c < 592 && (local_1Ci >= 32 && local_1Ci < 332))) {
            func_006C6DD4(arg0, local_10c, local_1Ci);
        }
        if (local_10c >= 0 && (local_10c < 592 && (local_1Ci >= 32 && local_1Ci < 332))) {
            func_006C77EE(arg0, local_10c, local_1Ci);
        }
        D_00DB367C = local_10c;
        D_00DB3680 = local_1Ci;
        D_0090FE78 = 1;
    } else {
        if (local_10c >= 0 && (local_10c < 592 && (local_1Ci >= 32 && local_1Ci < 332))) {
            func_006C6DD4(arg0, local_10c, local_1Ci);
        }
        if (local_10c >= 0 && (local_10c < 592 && (local_1Ci >= 32 && local_1Ci < 332))) {
            func_006C77EE(arg0, local_10c, local_1Ci);
        }
        if (D_00DB367C >= 0 && (D_00DB367C < 592 && (D_00DB3680 >= 32 && D_00DB3680 < 332))) {
            func_006C77F8(arg0, D_00DB367C, D_00DB3680);
        }
        D_00DB367C = local_10c;
        D_00DB3680 = local_1Ci;
    }
}

/* @draft 0x006C7A54 ff7 func_006C7A54 */
void func_006C7A54(int arg0, s16 arg1)
{
    int local_30k;
    int local_2Cl;
    int unused_28p[3];
    s16 local_1Ch;
    int unused_18n[2];
    s16 local_10;
    int unused_Ca;
    s16 local_8h[2];
    s16 local_4i[2];

    local_8h[0] = 0;
    local_8h[1] = 0;
    local_4i[0] = 0;
    local_4i[1] = 0;
    local_2Cl = D_00DB2644;
    local_30k = D_00DB2648;
    if (!D_00BD2828[arg1].f18) {
        D_00DB4CC0 = 1;
        local_10 = D_00BE44D0[arg1].f00 - 24;
    } else {
        D_00DB4CC0 = 0;
        local_10 = D_00BE44D0[arg1].f00;
    }
    local_1Ch = D_00BE44D0[arg1].f02;
    local_10 &= 0xfffe;
    local_1Ch &= 0xfffe;
    if (D_00BEC99C || D_00DB4EB8) {
        local_10 = D_00DB2644 + 32;
        local_1Ch = D_00DB2648 + 134;
        if (D_00DB352C & 8) {
            D_00DB4CC0 = 2;
        } else {
            D_00DB4CC0 = 1;
        }
    }
    if (!D_0090FE78) {
        if (local_10 >= local_2Cl && (local_10 < local_2Cl + 296 && (local_1Ch >= local_30k + 16 && local_1Ch < local_30k + 166))) {
            func_006C72E7(arg0, local_10, local_1Ch);
        }
        if (local_10 >= local_2Cl && (local_10 < local_2Cl + 296 && (local_1Ch >= local_30k + 16 && local_1Ch < local_30k + 166))) {
            func_006C77EE(arg0, local_10, local_1Ch);
        }
        D_00DB367C = local_10;
        D_00DB3680 = local_1Ch;
        D_0090FE78 = 1;
    } else {
        if (local_10 >= local_2Cl && (local_10 < local_2Cl + 296 && (local_1Ch >= local_30k + 16 && local_1Ch < local_30k + 166))) {
            func_006C72E7(arg0, local_10, local_1Ch);
        }
        if (local_10 >= local_2Cl && (local_10 < local_2Cl + 296 && (local_1Ch >= local_30k + 16 && local_1Ch < local_30k + 166))) {
            func_006C77EE(arg0, local_10, local_1Ch);
        }
        if (D_00DB367C >= local_2Cl && (D_00DB367C < local_2Cl + 296 && (D_00DB3680 >= local_30k + 16 && D_00DB3680 < local_30k + 166))) {
            func_006C77F8(arg0, D_00DB367C, D_00DB3680);
        }
        D_00DB367C = local_10;
        D_00DB3680 = local_1Ch;
    }
}

/* @draft 0x006C7D1C ff7 func_006C7D1C */
void func_006C7D1C(int arg0, s16 arg1)
{
    func_006C77FD(arg0, arg1);
}

/* @draft 0x006C7D32 ff7 func_006C7D32 */
void func_006C7D32(int arg0, s16 arg1)
{
    func_006C7A54(arg0, arg1);
}

/* @draft 0x006C7D48 ff7 func_006C7D48 */
void func_006C7D48(int arg0)
{
    if (!D_0091065C) {
        func_006C7D1C(arg0, D_00DB5284);
    } else if (D_00DB4EC8 && (D_00DB367C >= 0 && (D_00DB367C < 592 && (D_00DB3680 >= 32 && D_00DB3680 < 332)))) {
        func_006C77F8(arg0, D_00DB367C, D_00DB3680);
    }
}

/* @draft 0x006C7DC0 ff7 func_006C7DC0 */
void func_006C7DC0(int arg0)
{
    if (!D_0091065C) {
        func_006C7D32(arg0, D_00DB5284);
    } else if (D_00DB4EC8 && (D_00DB367C >= 0 && (D_00DB367C < 296 && (D_00DB3680 >= 16 && D_00DB3680 < 166)))) {
        func_006C77F8(arg0, D_00DB367C, D_00DB3680);
    }
}

/* @draft 0x006C7E38 ff7 func_006C7E38 */
void func_006C7E38(void)
{
}

/* @draft 0x006C7E3D ff7 func_006C7E3D */
void func_006C7E3D(void)
{
    D_00DB4ECC = 0;
}

/* @draft 0x006C7E4B ff7 func_006C7E4B */
int func_006C7E4B(u8 *arg0)
{
    int local_4i;

    local_4i = 0;
    while (*arg0 != 255) {
        arg0++;
        local_4i++;
    }
    return local_4i;
}

/* @draft 0x006C7E80 ff7 func_006C7E80 */
void func_006C7E80(int arg0, s16 arg1, u8 arg2, u16 arg3, int arg4)
{
    S_006C7E80_m304 *local_304l;
    S_006C7E80_m300 *local_300l;
    S_006C7E80_m2FC *local_2FCf;
    S_006C7E80_m2F8 *local_2F8c;
    S_006C7E80_m2F4 *local_2F4c;
    S_006C7E80_m2F0 *local_2F0d;
    S_006C7E80_m2EC *local_2ECg;
    S_006C7E80_m2E8 *local_2E8d;
    S_006C7E80_m2E4 *local_2E4e;
    S_006C7E80_m2E0 *local_2E0e;
    S_006C7E80_m2DC *local_2DCh;
    S_006C7E80_m2D8 *local_2D8e;
    S_006C7E80_m2D4 *local_2D4e;
    S_006C7E80_m2D0 *local_2D0e;
    S_006C7E80_m2CC *local_2CCh;
    S_006C7E80_m2C8 *local_2C8b;
    S_006C7E80_m2C4 *local_2C4b;
    S_006C7E80_m2C0 *local_2C0b;
    S_006C7E80_m2BC *local_2BCe;
    S_006C7E80_m2B8 *local_2B8b;
    S_006C7E80_m2B4 *local_2B4b;
    S_006C7E80_m2B0 *local_2B0c;
    S_006C7E80_m2AC *local_2AC;
    S_006C7E80_m2A8 *local_2A8c;
    S_006C7E80_m2A4 *local_2A4;
    S_006C7E80_m2A0 *local_2A0d;
    S_006C7E80_m29C *local_29Cm;
    S_006C7E80_m298 *local_298i;
    S_006C7E80_m294 *local_294j;
    S_006C7E80_m290 *local_290j;
    S_006C7E80_m28C *local_28Cm;
    S_006C7E80_m288 *local_288g;
    S_006C7E80_m284 *local_284g;
    S_006C7E80_m280 *local_280g;
    S_006C7E80_m27C *local_27Cj;
    S_006C7E80_m278 *local_278g;
    S_006C7E80_m274 *local_274g;
    S_006C7E80_m270 *local_270g;
    S_006C7E80_m26C *local_26Ck;
    S_006C7E80_m268 *local_268h;
    S_006C7E80_m264 *local_264h;
    S_006C7E80_m260 *local_260i;
    S_006C7E80_m25C *local_25C;
    S_006C7E80_m2F8 *local_258h;
    S_006C7E80_m254 *local_254i;
    S_006C7E80_m250 *local_250i;
    S_006C7E80_m24C *local_24Ci;
    S_006C7E80_m2E8 *local_248f;
    S_006C7E80_m244 *local_244;
    S_006C7E80_m240 *local_240f;
    S_006C7E80_m23C *local_23Ci;
    S_006C7E80_m238 *local_238;
    S_006C7E80_m234 *local_234f;
    S_006C7E80_m230 *local_230f;
    S_006C7E80_m22C *local_22Ck;
    S_006C7E80_m228 *local_228g;
    S_006C7E80_m224 *local_224g;
    S_006C7E80_m220 *local_220h;
    S_006C7E80_m21C *local_21Ck;
    S_006C7E80_m218 *local_218g;
    S_006C7E80_m214 *local_214h;
    S_006C7E80_m210 *local_210h;
    S_006C7E80_m20C *local_20Ch;
    S_006C7E80_m208 *local_208e;
    S_006C7E80_m204 *local_204e;
    S_006C7E80_m200 *local_200e;
    S_006C7E80_m1FC *local_1FCo;
    S_006C7E80_m1F8 *local_1F8l;
    S_006C7E80_m1F4 *local_1F4l;
    S_006C7E80_m1F0 *local_1F0m;
    S_006C7E80_m1EC *local_1ECa;
    S_006C7E80_m1E8 *local_1E8m;
    S_006C7E80_m1E4 *local_1E4n;
    S_006C7E80_m1E0 *local_1E0n;
    S_006C7E80_m1DC *local_1DCa;
    S_006C7E80_m1D8 *local_1D8n;
    S_006C7E80_m1D4 *local_1D4n;
    S_006C7E80_m1D0 *local_1D0n;
    S_006C7E80_m1CC *local_1CC;
    S_006C7E80_m1C8 *local_1C8k;
    S_006C7E80_m1C4 *local_1C4k;
    S_006C7E80_m1C0 *local_1C0k;
    S_006C7E80_m1BC *local_1BCn;
    S_006C7E80_m1B8 *local_1B8k;
    int local_1B4k;
    S_006C7E80_m1B0 *local_1B0m;
    S_006C7E80_m1AC *local_1ACp;
    S_006C7E80_m1A8 *local_1A8l;
    S_006C7E80_m1A4 *local_1A4m;
    int local_1A0m;
    int unused_19Ce;
    s16 local_198b;
    int unused_194b;
    float local_190p;
    float local_18Cc;
    int unused_188c[2];
    float local_180p;
    int local_17Cc;
    float local_178p;
    int local_174p;
    int unused_170d;
    int local_16Ce;
    s16 local_168a;
    int unused_164e[2];
    s16 local_15Ce;
    s16 local_158a;
    s16 local_154b;
    s16 local_150b;
    u8 local_14Ce;
    s16 local_148o;
    S_006EBCC3_10 *local_144o;
    S_00428FFC_mC *local_140o;
    s16 local_13Cb;
    int unused_138g[3];
    s16 local_12Cc;
    int local_128o;
    s16 local_124;
    s16 local_120a;
    int unused_11C[64];
    int local_1Cp;
    s16 local_18m;
    S_006EBCC3_10 *local_14m;
    int unused_10g[2];
    s16 local_8i;
    float local_4i;

    local_1Cp = D_00DB2644;
    local_128o = D_00DB2648;
    local_8i = 7;
    local_14Ce = 0;
    local_174p = *(s16 *)((char *)D_00DB4C18 + arg1 * 152);
    local_17Cc = *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 2);
    switch (arg1) {
    case 23:
        local_14m = D_00DB3674;
        local_120a = 26;
        break;
    case 22:
        arg1 = 25;
        local_174p = *(s16 *)((char *)D_00DB4C18 + arg1 * 152);
        local_17Cc = *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 2);
        switch ((u32)arg2) {
        case 0:
        case 2:
            local_120a = 4;
            local_14m = func_004195AC(0, arg3, 8);
            break;
        case 3:
            local_120a = 8;
            local_14m = func_004195AC(6, arg3, 8);
            break;
        case 4:
            local_120a = 8;
            local_14m = func_004195AC(4, arg3, 8);
            break;
        case 20:
            local_120a = 9;
            local_14m = func_004195AC(3, arg3, 8);
            break;
        case 13:
            local_120a = 9;
            local_14m = func_004195AC(2, arg3, 8);
            break;
        case 32:
            local_120a = 9;
            local_14m = func_004195AC(9, arg3, 8);
            break;
        case 7:
            func_006CD2B1(arg3);
            local_14m = (S_006EBCC3_10 *)&D_00DB4C28[0];
            break;
        case 8:
            local_14m = func_004195AC(4, arg3, 8);
            break;
        default:
            local_120a = 4;
            local_14m = func_004195AC(0, 0, 8);
        }
        break;
    case 25:
        local_14m = D_00DB3674;
        local_120a = 26;
    }
    if (D_00DB28F4 != 1) {
        local_1A0m = 0;
        local_144o = local_14m;
        local_158a = 0;
        for (local_148o = 0; local_148o < 256; local_148o++) {
            if (local_14m->f00 == 255) {
                break;
            }
            if (local_14m->f00 == 250) {
                (*(int *)&local_14m)++;
                local_158a += (D_00DAAB74[local_14m->f00 + 231] >> 5) * 2;
                local_158a += (D_00DAAB74[local_14m->f00 + 231] & 0x1f) * 2;
                local_1A0m++;
            } else if (local_14m->f00 == 251) {
                (*(int *)&local_14m)++;
                local_158a += (D_00DAAB74[local_14m->f00 + 441] >> 5) * 2;
                local_158a += (D_00DAAB74[local_14m->f00 + 441] & 0x1f) * 2;
                local_1A0m++;
            } else if (local_14m->f00 == 252) {
                (*(int *)&local_14m)++;
                local_158a += (D_00DAAB74[local_14m->f00 + 672] >> 5) * 2;
                local_158a += (D_00DAAB74[local_14m->f00 + 672] & 0x1f) * 2;
                local_1A0m++;
            } else if (local_14m->f00 == 248) {
                local_14Ce = 1;
                (*(int *)&local_14m)++;
            } else {
                local_158a += (D_00DAAB74[local_14m->f00] >> 5) * 2;
                local_158a += (D_00DAAB74[local_14m->f00] & 0x1f) * 2;
                local_1A0m++;
            }
            (*(int *)&local_14m)++;
        }
        local_14m = local_144o;
        local_158a = *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 4) / 2 - local_158a / 2;
        local_168a = 12;
        for (local_148o = 0; local_148o < 256; local_148o++) {
            if (local_14m->f00 == 255) {
                break;
            }
            switch ((u32)local_14m->f00) {
            case 250:
                (*(int *)&local_14m)++;
                local_18m = local_14m->f00 % 21 * 12;
                local_124 = local_14m->f00 / 21 * 12 + 132;
                local_158a += (D_00DAAB74[local_14m->f00 + 231] >> 5) * 2;
                local_198b = (D_00DAAB74[local_14m->f00 + 231] & 0x1f) * 2;
                break;
            case 251:
                (*(int *)&local_14m)++;
                local_18m = local_14m->f00 % 21 * 12;
                local_124 = local_14m->f00 / 21 * 12;
                local_158a += (D_00DAAB74[local_14m->f00 + 441] >> 5) * 2;
                local_198b = (D_00DAAB74[local_14m->f00 + 441] & 0x1f) * 2;
                break;
            case 252:
                (*(int *)&local_14m)++;
                local_18m = local_14m->f00 % 21 * 12;
                local_124 = local_14m->f00 / 21 * 12 + 132;
                local_158a += (D_00DAAB74[local_14m->f00 + 672] >> 5) * 2;
                local_198b = (D_00DAAB74[local_14m->f00 + 672] & 0x1f) * 2;
                break;
            case 248:
                local_14m++;
                continue;
            default:
                local_15Ce = local_14m->f00;
                if (local_15Ce == 210 || local_15Ce == 211) {
                    local_15Ce -= 78;
                }
                local_18m = local_15Ce % 21 * 24;
                local_124 = local_15Ce / 21 * 24;
                if (local_18m > 240) {
                    local_12Cc = local_18m - 256;
                    local_4i = 24.0f;
                    local_13Cb = 24;
                    local_140o = D_0099F688->f3C;
                } else {
                    if (local_18m == 240) {
                        local_12Cc = local_18m;
                        local_4i = 16.0f;
                        local_13Cb = 16;
                    } else {
                        local_12Cc = local_18m;
                        local_4i = 24.0f;
                        local_13Cb = 24;
                    }
                    local_140o = D_0099F688->f38;
                }
                local_158a += (D_00DAAB74[local_14m->f00] >> 5) * 2;
                local_198b = (D_00DAAB74[local_14m->f00] & 0x1f) * 2;
            }
            if (func_006C3DB2() && (!D_00DB2454 && func_0066DC3B(1, local_140o))) {
                local_178p = (float)local_12Cc / 256.0f;
                local_180p = (float)local_124 / 256.0f;
                local_18Cc = local_4i / 256.0f;
                local_190p = 0.09375f;
                local_1A4m = (S_006C7E80_m1A4 *)local_140o->f70;
                local_1A4m->f00 = (float)local_174p + (float)local_158a;
                local_1A4m->f04 = (float)local_17Cc + (float)local_168a;
                local_1A4m->f08 = 0;
                local_1A4m->f0C = 0x3f800000;
                local_1A4m->f10 = -0x7f000001;
                local_1A4m->f14 = -0x1000000;
                local_1A4m->f18 = *(int *)&local_178p;
                local_1A4m->f1C = *(int *)&local_180p;
                local_1A8l = (S_006C7E80_m1A8 *)((int)local_140o->f70 + 32);
                local_1A8l->f00 = (float)local_174p + (float)local_158a;
                local_1A8l->f04 = (float)local_17Cc + (float)local_168a + 24.0f;
                local_1A8l->f08 = 0;
                local_1A8l->f0C = 0x3f800000;
                local_1A8l->f10 = -0x7f000001;
                local_1A8l->f14 = -0x1000000;
                local_1A8l->f18 = *(int *)&local_178p;
                local_1A8l->f1C = local_180p + local_190p;
                local_1ACp = (S_006C7E80_m1AC *)((int)local_140o->f70 + 64);
                local_1ACp->f00 = (float)local_174p + (float)local_158a + (float)local_13Cb;
                local_1ACp->f04 = (float)local_17Cc + (float)local_168a;
                local_1ACp->f08 = 0;
                local_1ACp->f0C = 0x3f800000;
                local_1ACp->f10 = -0x7f000001;
                local_1ACp->f14 = -0x1000000;
                local_1ACp->f18 = local_178p + local_18Cc;
                local_1ACp->f1C = *(int *)&local_180p;
                local_1B0m = (S_006C7E80_m1B0 *)((int)local_140o->f70 + 96);
                local_1B0m->f00 = (float)local_174p + (float)local_158a + (float)local_13Cb;
                local_1B0m->f04 = (float)local_17Cc + (float)local_168a + 24.0f;
                local_1B0m->f08 = 0;
                local_1B0m->f0C = 0x3f800000;
                local_1B0m->f10 = -0x7f000001;
                local_1B0m->f14 = -0x1000000;
                local_1B0m->f18 = local_178p + local_18Cc;
                local_1B0m->f1C = local_180p + local_190p;
                *local_140o->f78 = (*(int *)&local_8i & 0xff) * 2;
                local_140o->f7C = (S_00428FFC_mC *)(local_8i * 2);
            }
            (*(int *)&local_14m)++;
            local_158a += local_198b;
        }
    } else {
        local_1B4k = 0;
        local_144o = local_14m;
        local_158a = 0;
        for (local_148o = 0; local_148o < 256; local_148o++) {
            if (local_14m->f00 == 255) {
                break;
            }
            if (local_14m->f00 == 250) {
                (*(int *)&local_14m)++;
                local_158a += D_00DAAB74[local_14m->f00 + 231] >> 5;
                local_158a += D_00DAAB74[local_14m->f00 + 231] & 0x1f;
                local_1B4k++;
            } else if (local_14m->f00 == 251) {
                (*(int *)&local_14m)++;
                local_158a += D_00DAAB74[local_14m->f00 + 441] >> 5;
                local_158a += D_00DAAB74[local_14m->f00 + 441] & 0x1f;
                local_1B4k++;
            } else if (local_14m->f00 == 252) {
                (*(int *)&local_14m)++;
                local_158a += D_00DAAB74[local_14m->f00 + 672] >> 5;
                local_158a += D_00DAAB74[local_14m->f00 + 672] & 0x1f;
                local_1B4k++;
            } else if (local_14m->f00 == 248) {
                local_14Ce = 1;
                (*(int *)&local_14m)++;
            } else {
                local_158a += D_00DAAB74[local_14m->f00] >> 5;
                local_158a += D_00DAAB74[local_14m->f00] & 0x1f;
                local_1B4k++;
            }
            (*(int *)&local_14m)++;
        }
        local_14m = local_144o;
        local_158a = *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 4) / 2 - local_158a / 2;
        local_168a = 6;
        for (local_148o = 0; local_148o < 256; local_148o++) {
            if (local_14m->f00 == 255) {
                break;
            }
            switch ((u32)local_14m->f00) {
            case 250:
                (*(int *)&local_14m)++;
                local_18m = local_14m->f00 % 21 * 12;
                local_124 = local_14m->f00 / 21 * 12 + 132;
                local_158a += D_00DAAB74[local_14m->f00 + 231] >> 5;
                local_198b = D_00DAAB74[local_14m->f00 + 231] & 0x1f;
                break;
            case 251:
                (*(int *)&local_14m)++;
                local_18m = local_14m->f00 % 21 * 12;
                local_124 = local_14m->f00 / 21 * 12;
                local_158a += D_00DAAB74[local_14m->f00 + 441] >> 5;
                local_198b = D_00DAAB74[local_14m->f00 + 441] & 0x1f;
                break;
            case 252:
                (*(int *)&local_14m)++;
                local_18m = local_14m->f00 % 21 * 12;
                local_124 = local_14m->f00 / 21 * 12 + 132;
                local_158a += D_00DAAB74[local_14m->f00 + 672] >> 5;
                local_198b = D_00DAAB74[local_14m->f00 + 672] & 0x1f;
                break;
            case 248:
                local_14m++;
                continue;
            default:
                local_18m = local_14m->f00 % 21 * 12;
                local_124 = local_14m->f00 / 21 * 12;
                local_158a += D_00DAAB74[local_14m->f00] >> 5;
                local_198b = D_00DAAB74[local_14m->f00] & 0x1f;
            }
            if (func_006C3DB2() && (!D_00DB2454 && func_0066DC3B(1, D_0099F688->f38))) {
                local_178p = (float)local_18m * 0.00390625f;
                local_180p = (float)local_124 * 0.00390625f;
                local_190p = 0.046875f;
                local_18Cc = local_190p;
                local_1B8k = (S_006C7E80_m1B8 *)D_0099F688->f38->f70;
                local_1B8k->f00 = (float)local_174p + (float)local_158a + (float)local_1Cp;
                local_1B8k->f04 = (float)local_17Cc + (float)local_168a + (float)local_128o;
                local_1B8k->f08 = 0;
                local_1B8k->f0C = 0x3f800000;
                local_1B8k->f10 = -0x7f000001;
                local_1B8k->f14 = -0x1000000;
                local_1B8k->f18 = *(int *)&local_178p;
                local_1B8k->f1C = *(int *)&local_180p;
                local_1BCn = (S_006C7E80_m1BC *)((int)D_0099F688->f38->f70 + 32);
                local_1BCn->f00 = (float)local_174p + (float)local_158a + (float)local_1Cp;
                local_1BCn->f04 = (float)local_17Cc + (float)local_168a + 12.0f + (float)local_128o;
                local_1BCn->f08 = 0;
                local_1BCn->f0C = 0x3f800000;
                local_1BCn->f10 = -0x7f000001;
                local_1BCn->f14 = -0x1000000;
                local_1BCn->f18 = *(int *)&local_178p;
                local_1BCn->f1C = local_180p + local_190p;
                local_1C0k = (S_006C7E80_m1C0 *)((int)D_0099F688->f38->f70 + 64);
                local_1C0k->f00 = (float)local_174p + (float)local_158a + 12.0f + (float)local_1Cp;
                local_1C0k->f04 = (float)local_17Cc + (float)local_168a + (float)local_128o;
                local_1C0k->f08 = 0;
                local_1C0k->f0C = 0x3f800000;
                local_1C0k->f10 = -0x7f000001;
                local_1C0k->f14 = -0x1000000;
                local_1C0k->f18 = local_178p + local_18Cc;
                local_1C0k->f1C = *(int *)&local_180p;
                local_1C4k = (S_006C7E80_m1C4 *)((int)D_0099F688->f38->f70 + 96);
                local_1C4k->f00 = (float)local_174p + (float)local_158a + 12.0f + (float)local_1Cp;
                local_1C4k->f04 = (float)local_17Cc + (float)local_168a + 12.0f + (float)local_128o;
                local_1C4k->f08 = 0;
                local_1C4k->f0C = 0x3f800000;
                local_1C4k->f10 = -0x7f000001;
                local_1C4k->f14 = -0x1000000;
                local_1C4k->f18 = local_178p + local_18Cc;
                local_1C4k->f1C = local_180p + local_190p;
                *D_0099F688->f38->f78 = (*(int *)&local_8i & 0xff) * 2;
                D_0099F688->f38->f7C = (S_00428FFC_mC *)(local_8i * 2);
            }
            (*(int *)&local_14m)++;
            local_158a += local_198b;
        }
    }
    local_150b = *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 4);
    local_154b = *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 6);
    local_16Ce = 0x3c257a78;
    if (D_00DB28F4 != 1) {
        if (func_006C3DB2() && (!D_00DB2454 && func_0066DC3B(8, D_0099F688->f30))) {
            local_190p = 0.03125f;
            local_18Cc = local_190p;
            local_178p = 0.0f;
            local_180p = 0.8125f;
            local_1C8k = (S_006C7E80_m1C8 *)D_0099F688->f30->f70;
            local_1C8k->f00 = (float)local_174p;
            local_1C8k->f04 = (float)local_17Cc;
            local_1C8k->f08 = local_16Ce;
            local_1C8k->f0C = 0x3f800000;
            local_1C8k->f10 = -0x7f000001;
            local_1C8k->f14 = -0x1000000;
            local_1C8k->f18 = *(int *)&local_178p;
            local_1C8k->f1C = *(int *)&local_180p;
            local_1CC = (S_006C7E80_m1CC *)((int)D_0099F688->f30->f70 + 32);
            local_1CC->f00 = (float)local_174p;
            local_1CC->f04 = (float)local_17Cc + 8.0f;
            local_1CC->f08 = local_16Ce;
            local_1CC->f0C = 0x3f800000;
            local_1CC->f10 = -0x7f000001;
            local_1CC->f14 = -0x1000000;
            local_1CC->f18 = *(int *)&local_178p;
            local_1CC->f1C = local_180p + local_190p;
            local_1D0n = (S_006C7E80_m1D0 *)((int)D_0099F688->f30->f70 + 64);
            local_1D0n->f00 = (float)local_174p + 8.0f;
            local_1D0n->f04 = (float)local_17Cc;
            local_1D0n->f08 = local_16Ce;
            local_1D0n->f0C = 0x3f800000;
            local_1D0n->f10 = -0x7f000001;
            local_1D0n->f14 = -0x1000000;
            local_1D0n->f18 = local_178p + local_18Cc;
            local_1D0n->f1C = *(int *)&local_180p;
            local_1D4n = (S_006C7E80_m1D4 *)((int)D_0099F688->f30->f70 + 96);
            local_1D4n->f00 = (float)local_174p + 8.0f;
            local_1D4n->f04 = (float)local_17Cc + 8.0f;
            local_1D4n->f08 = local_16Ce;
            local_1D4n->f0C = 0x3f800000;
            local_1D4n->f10 = -0x7f000001;
            local_1D4n->f14 = -0x1000000;
            local_1D4n->f18 = local_178p + local_18Cc;
            local_1D4n->f1C = local_180p + local_190p;
            *D_0099F688->f30->f78 = 0;
            D_0099F688->f30->f7C = 0;
            *(int *)((char *)D_0099F688->f30 + 112) += (int)D_0099F688->f30->f40;
            D_0099F688->f30->f78++;
            local_178p = 0.09375f;
            local_1D8n = (S_006C7E80_m1D8 *)D_0099F688->f30->f70;
            local_1D8n->f00 = (float)local_174p + (float)local_150b - 8.0f;
            local_1D8n->f04 = (float)local_17Cc;
            local_1D8n->f08 = local_16Ce;
            local_1D8n->f0C = 0x3f800000;
            local_1D8n->f10 = -0x7f000001;
            local_1D8n->f14 = -0x1000000;
            local_1D8n->f18 = *(int *)&local_178p;
            local_1D8n->f1C = *(int *)&local_180p;
            local_1DCa = (S_006C7E80_m1DC *)((int)D_0099F688->f30->f70 + 32);
            local_1DCa->f00 = (float)local_174p + (float)local_150b - 8.0f;
            local_1DCa->f04 = (float)local_17Cc + 8.0f;
            local_1DCa->f08 = local_16Ce;
            local_1DCa->f0C = 0x3f800000;
            local_1DCa->f10 = -0x7f000001;
            local_1DCa->f14 = -0x1000000;
            local_1DCa->f18 = *(int *)&local_178p;
            local_1DCa->f1C = local_180p + local_190p;
            local_1E0n = (S_006C7E80_m1E0 *)((int)D_0099F688->f30->f70 + 64);
            local_1E0n->f00 = (float)local_174p + (float)local_150b - 8.0f + 8.0f;
            local_1E0n->f04 = (float)local_17Cc;
            local_1E0n->f08 = local_16Ce;
            local_1E0n->f0C = 0x3f800000;
            local_1E0n->f10 = -0x7f000001;
            local_1E0n->f14 = -0x1000000;
            local_1E0n->f18 = local_178p + local_18Cc;
            local_1E0n->f1C = *(int *)&local_180p;
            local_1E4n = (S_006C7E80_m1E4 *)((int)D_0099F688->f30->f70 + 96);
            local_1E4n->f00 = (float)local_174p + (float)local_150b - 8.0f + 8.0f;
            local_1E4n->f04 = (float)local_17Cc + 8.0f;
            local_1E4n->f08 = local_16Ce;
            local_1E4n->f0C = 0x3f800000;
            local_1E4n->f10 = -0x7f000001;
            local_1E4n->f14 = -0x1000000;
            local_1E4n->f18 = local_178p + local_18Cc;
            local_1E4n->f1C = local_180p + local_190p;
            *D_0099F688->f30->f78 = 0;
            D_0099F688->f30->f7C = 0;
            *(int *)((char *)D_0099F688->f30 + 112) += (int)D_0099F688->f30->f40;
            D_0099F688->f30->f78++;
            local_178p = 0.125f;
            local_180p = 0.78125f;
            local_1E8m = (S_006C7E80_m1E8 *)D_0099F688->f30->f70;
            local_1E8m->f00 = (float)local_174p;
            local_1E8m->f04 = (float)local_17Cc + (float)local_154b - 8.0f;
            local_1E8m->f08 = local_16Ce;
            local_1E8m->f0C = 0x3f800000;
            local_1E8m->f10 = -0x7f000001;
            local_1E8m->f14 = -0x1000000;
            local_1E8m->f18 = *(int *)&local_178p;
            local_1E8m->f1C = *(int *)&local_180p;
            local_1ECa = (S_006C7E80_m1EC *)((int)D_0099F688->f30->f70 + 32);
            local_1ECa->f00 = (float)local_174p;
            local_1ECa->f04 = (float)local_17Cc + (float)local_154b - 8.0f + 8.0f;
            local_1ECa->f08 = local_16Ce;
            local_1ECa->f0C = 0x3f800000;
            local_1ECa->f10 = -0x7f000001;
            local_1ECa->f14 = -0x1000000;
            local_1ECa->f18 = *(int *)&local_178p;
            local_1ECa->f1C = local_180p + local_190p;
            local_1F0m = (S_006C7E80_m1F0 *)((int)D_0099F688->f30->f70 + 64);
            local_1F0m->f00 = (float)local_174p + 8.0f;
            local_1F0m->f04 = (float)local_17Cc + (float)local_154b - 8.0f;
            local_1F0m->f08 = local_16Ce;
            local_1F0m->f0C = 0x3f800000;
            local_1F0m->f10 = -0x7f000001;
            local_1F0m->f14 = -0x1000000;
            local_1F0m->f18 = local_178p + local_18Cc;
            local_1F0m->f1C = *(int *)&local_180p;
            local_1F4l = (S_006C7E80_m1F4 *)((int)D_0099F688->f30->f70 + 96);
            local_1F4l->f00 = (float)local_174p + 8.0f;
            local_1F4l->f04 = (float)local_17Cc + (float)local_154b - 8.0f + 8.0f;
            local_1F4l->f08 = local_16Ce;
            local_1F4l->f0C = 0x3f800000;
            local_1F4l->f10 = -0x7f000001;
            local_1F4l->f14 = -0x1000000;
            local_1F4l->f18 = local_178p + local_18Cc;
            local_1F4l->f1C = local_180p + local_190p;
            *D_0099F688->f30->f78 = 0;
            D_0099F688->f30->f7C = 0;
            *(int *)((char *)D_0099F688->f30 + 112) += (int)D_0099F688->f30->f40;
            D_0099F688->f30->f78++;
            local_178p = 0.21875f;
            local_1F8l = (S_006C7E80_m1F8 *)D_0099F688->f30->f70;
            local_1F8l->f00 = (float)local_174p + (float)local_150b - 8.0f;
            local_1F8l->f04 = (float)local_17Cc + (float)local_154b - 8.0f;
            local_1F8l->f08 = local_16Ce;
            local_1F8l->f0C = 0x3f800000;
            local_1F8l->f10 = -0x7f000001;
            local_1F8l->f14 = -0x1000000;
            local_1F8l->f18 = *(int *)&local_178p;
            local_1F8l->f1C = *(int *)&local_180p;
            local_1FCo = (S_006C7E80_m1FC *)((int)D_0099F688->f30->f70 + 32);
            local_1FCo->f00 = (float)local_174p + (float)local_150b - 8.0f;
            local_1FCo->f04 = (float)local_17Cc + (float)local_154b - 8.0f + 8.0f;
            local_1FCo->f08 = local_16Ce;
            local_1FCo->f0C = 0x3f800000;
            local_1FCo->f10 = -0x7f000001;
            local_1FCo->f14 = -0x1000000;
            local_1FCo->f18 = *(int *)&local_178p;
            local_1FCo->f1C = local_180p + local_190p;
            local_200e = (S_006C7E80_m200 *)((int)D_0099F688->f30->f70 + 64);
            local_200e->f00 = (float)local_174p + (float)local_150b - 8.0f + 8.0f;
            local_200e->f04 = (float)local_17Cc + (float)local_154b - 8.0f;
            local_200e->f08 = local_16Ce;
            local_200e->f0C = 0x3f800000;
            local_200e->f10 = -0x7f000001;
            local_200e->f14 = -0x1000000;
            local_200e->f18 = local_178p + local_18Cc;
            local_200e->f1C = *(int *)&local_180p;
            local_204e = (S_006C7E80_m204 *)((int)D_0099F688->f30->f70 + 96);
            local_204e->f00 = (float)local_174p + (float)local_150b - 8.0f + 8.0f;
            local_204e->f04 = (float)local_17Cc + (float)local_154b - 8.0f + 8.0f;
            local_204e->f08 = local_16Ce;
            local_204e->f0C = 0x3f800000;
            local_204e->f10 = -0x7f000001;
            local_204e->f14 = -0x1000000;
            local_204e->f18 = local_178p + local_18Cc;
            local_204e->f1C = local_180p + local_190p;
            *D_0099F688->f30->f78 = 0;
            D_0099F688->f30->f7C = 0;
            *(int *)((char *)D_0099F688->f30 + 112) += (int)D_0099F688->f30->f40;
            D_0099F688->f30->f78++;
            local_178p = 0.0f;
            local_180p = 0.75f;
            local_18Cc = 0.0625f;
            local_190p = 0.03125f;
            local_208e = (S_006C7E80_m208 *)D_0099F688->f30->f70;
            local_208e->f00 = (float)local_174p + 8.0f;
            local_208e->f04 = (float)local_17Cc;
            local_208e->f08 = local_16Ce;
            local_208e->f0C = 0x3f800000;
            local_208e->f10 = -0x7f000001;
            local_208e->f14 = -0x1000000;
            local_208e->f18 = *(int *)&local_178p;
            local_208e->f1C = *(int *)&local_180p;
            local_20Ch = (S_006C7E80_m20C *)((int)D_0099F688->f30->f70 + 32);
            local_20Ch->f00 = (float)local_174p + 8.0f;
            local_20Ch->f04 = (float)local_17Cc + 8.0f;
            local_20Ch->f08 = local_16Ce;
            local_20Ch->f0C = 0x3f800000;
            local_20Ch->f10 = -0x7f000001;
            local_20Ch->f14 = -0x1000000;
            local_20Ch->f18 = *(int *)&local_178p;
            local_20Ch->f1C = local_180p + local_190p;
            local_210h = (S_006C7E80_m210 *)((int)D_0099F688->f30->f70 + 64);
            local_210h->f00 = (float)local_174p + 8.0f + (float)local_150b - 16.0f;
            local_210h->f04 = (float)local_17Cc;
            local_210h->f08 = local_16Ce;
            local_210h->f0C = 0x3f800000;
            local_210h->f10 = -0x7f000001;
            local_210h->f14 = -0x1000000;
            local_210h->f18 = local_178p + local_18Cc;
            local_210h->f1C = *(int *)&local_180p;
            local_214h = (S_006C7E80_m214 *)((int)D_0099F688->f30->f70 + 96);
            local_214h->f00 = (float)local_174p + 8.0f + (float)local_150b - 16.0f;
            local_214h->f04 = (float)local_17Cc + 8.0f;
            local_214h->f08 = local_16Ce;
            local_214h->f0C = 0x3f800000;
            local_214h->f10 = -0x7f000001;
            local_214h->f14 = -0x1000000;
            local_214h->f18 = local_178p + local_18Cc;
            local_214h->f1C = local_180p + local_190p;
            *D_0099F688->f30->f78 = 0;
            D_0099F688->f30->f7C = 0;
            *(int *)((char *)D_0099F688->f30 + 112) += (int)D_0099F688->f30->f40;
            D_0099F688->f30->f78++;
            local_178p = 0.125f;
            local_180p = 0.84375f;
            local_218g = (S_006C7E80_m218 *)D_0099F688->f30->f70;
            local_218g->f00 = (float)local_174p + 8.0f;
            local_218g->f04 = (float)local_17Cc + (float)local_154b - 8.0f;
            local_218g->f08 = local_16Ce;
            local_218g->f0C = 0x3f800000;
            local_218g->f10 = -0x7f000001;
            local_218g->f14 = -0x1000000;
            local_218g->f18 = *(int *)&local_178p;
            local_218g->f1C = *(int *)&local_180p;
            local_21Ck = (S_006C7E80_m21C *)((int)D_0099F688->f30->f70 + 32);
            local_21Ck->f00 = (float)local_174p + 8.0f;
            local_21Ck->f04 = (float)local_17Cc + (float)local_154b - 8.0f + 8.0f;
            local_21Ck->f08 = local_16Ce;
            local_21Ck->f0C = 0x3f800000;
            local_21Ck->f10 = -0x7f000001;
            local_21Ck->f14 = -0x1000000;
            local_21Ck->f18 = *(int *)&local_178p;
            local_21Ck->f1C = local_180p + local_190p;
            local_220h = (S_006C7E80_m220 *)((int)D_0099F688->f30->f70 + 64);
            local_220h->f00 = (float)local_174p + 8.0f + (float)local_150b - 16.0f;
            local_220h->f04 = (float)local_17Cc + (float)local_154b - 8.0f;
            local_220h->f08 = local_16Ce;
            local_220h->f0C = 0x3f800000;
            local_220h->f10 = -0x7f000001;
            local_220h->f14 = -0x1000000;
            local_220h->f18 = local_178p + local_18Cc;
            local_220h->f1C = *(int *)&local_180p;
            local_224g = (S_006C7E80_m224 *)((int)D_0099F688->f30->f70 + 96);
            local_224g->f00 = (float)local_174p + 8.0f + (float)local_150b - 16.0f;
            local_224g->f04 = (float)local_17Cc + (float)local_154b - 8.0f + 8.0f;
            local_224g->f08 = local_16Ce;
            local_224g->f0C = 0x3f800000;
            local_224g->f10 = -0x7f000001;
            local_224g->f14 = -0x1000000;
            local_224g->f18 = local_178p + local_18Cc;
            local_224g->f1C = local_180p + local_190p;
            *D_0099F688->f30->f78 = 0;
            D_0099F688->f30->f7C = 0;
            *(int *)((char *)D_0099F688->f30 + 112) += (int)D_0099F688->f30->f40;
            D_0099F688->f30->f78++;
            local_178p = 0.21875f;
            local_180p = 0.875f;
            local_18Cc = 0.03125f;
            local_190p = 0.0625f;
            local_228g = (S_006C7E80_m228 *)D_0099F688->f30->f70;
            local_228g->f00 = (float)local_174p + (float)local_150b - 8.0f;
            local_228g->f04 = (float)local_17Cc + 8.0f;
            local_228g->f08 = local_16Ce;
            local_228g->f0C = 0x3f800000;
            local_228g->f10 = -0x7f000001;
            local_228g->f14 = -0x1000000;
            local_228g->f18 = *(int *)&local_178p;
            local_228g->f1C = *(int *)&local_180p;
            local_22Ck = (S_006C7E80_m22C *)((int)D_0099F688->f30->f70 + 32);
            local_22Ck->f00 = (float)local_174p + (float)local_150b - 8.0f;
            local_22Ck->f04 = (float)local_17Cc + 8.0f + (float)local_154b - 16.0f;
            local_22Ck->f08 = local_16Ce;
            local_22Ck->f0C = 0x3f800000;
            local_22Ck->f10 = -0x7f000001;
            local_22Ck->f14 = -0x1000000;
            local_22Ck->f18 = *(int *)&local_178p;
            local_22Ck->f1C = local_180p + local_190p;
            local_230f = (S_006C7E80_m230 *)((int)D_0099F688->f30->f70 + 64);
            local_230f->f00 = (float)local_174p + (float)local_150b - 8.0f + 8.0f;
            local_230f->f04 = (float)local_17Cc + 8.0f;
            local_230f->f08 = local_16Ce;
            local_230f->f0C = 0x3f800000;
            local_230f->f10 = -0x7f000001;
            local_230f->f14 = -0x1000000;
            local_230f->f18 = local_178p + local_18Cc;
            local_230f->f1C = *(int *)&local_180p;
            local_234f = (S_006C7E80_m234 *)((int)D_0099F688->f30->f70 + 96);
            local_234f->f00 = (float)local_174p + (float)local_150b - 8.0f + 8.0f;
            local_234f->f04 = (float)local_17Cc + 8.0f + (float)local_154b - 16.0f;
            local_234f->f08 = local_16Ce;
            local_234f->f0C = 0x3f800000;
            local_234f->f10 = -0x7f000001;
            local_234f->f14 = -0x1000000;
            local_234f->f18 = local_178p + local_18Cc;
            local_234f->f1C = local_180p + local_190p;
            *D_0099F688->f30->f78 = 0;
            D_0099F688->f30->f7C = 0;
            *(int *)((char *)D_0099F688->f30 + 112) += (int)D_0099F688->f30->f40;
            D_0099F688->f30->f78++;
            local_178p = 0.0f;
            local_180p = 0.875f;
            local_238 = (S_006C7E80_m238 *)D_0099F688->f30->f70;
            local_238->f00 = (float)local_174p;
            local_238->f04 = (float)local_17Cc + 8.0f;
            local_238->f08 = local_16Ce;
            local_238->f0C = 0x3f800000;
            local_238->f10 = -0x7f000001;
            local_238->f14 = -0x1000000;
            local_238->f18 = *(int *)&local_178p;
            local_238->f1C = *(int *)&local_180p;
            local_23Ci = (S_006C7E80_m23C *)((int)D_0099F688->f30->f70 + 32);
            local_23Ci->f00 = (float)local_174p;
            local_23Ci->f04 = (float)local_17Cc + 8.0f + (float)local_154b - 16.0f;
            local_23Ci->f08 = local_16Ce;
            local_23Ci->f0C = 0x3f800000;
            local_23Ci->f10 = -0x7f000001;
            local_23Ci->f14 = -0x1000000;
            local_23Ci->f18 = *(int *)&local_178p;
            local_23Ci->f1C = local_180p + local_190p;
            local_240f = (S_006C7E80_m240 *)((int)D_0099F688->f30->f70 + 64);
            local_240f->f00 = (float)local_174p + 8.0f;
            local_240f->f04 = (float)local_17Cc + 8.0f;
            local_240f->f08 = local_16Ce;
            local_240f->f0C = 0x3f800000;
            local_240f->f10 = -0x7f000001;
            local_240f->f14 = -0x1000000;
            local_240f->f18 = local_178p + local_18Cc;
            local_240f->f1C = *(int *)&local_180p;
            local_244 = (S_006C7E80_m244 *)((int)D_0099F688->f30->f70 + 96);
            local_244->f00 = (float)local_174p + 8.0f;
            local_244->f04 = (float)local_17Cc + 8.0f + (float)local_154b - 16.0f;
            local_244->f08 = local_16Ce;
            local_244->f0C = 0x3f800000;
            local_244->f10 = -0x7f000001;
            local_244->f14 = -0x1000000;
            local_244->f18 = local_178p + local_18Cc;
            local_244->f1C = local_180p + local_190p;
            *D_0099F688->f30->f78 = 0;
            D_0099F688->f30->f7C = 0;
        }
        local_150b = *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 4) - 12;
        local_154b = *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 6) - 12;
        if (local_14Ce && (func_006C3DB2() && (!D_00DB2454 && func_0066DC3B(1, D_0099F688->f44)))) {
            local_248f = (S_006C7E80_m2E8 *)D_0099F688->f44->f70;
            local_248f->f00 = (float)local_174p + 6.0f;
            local_248f->f04 = (float)local_17Cc + 6.0f;
            local_248f->f08 = local_16Ce;
            local_248f->f0C = 0x3f800000;
            local_248f->f10 = -0x6f900000;
            local_248f->f14 = -0x1000000;
            local_24Ci = (S_006C7E80_m24C *)((int)D_0099F688->f44->f70 + 32);
            local_24Ci->f00 = (float)local_174p + 6.0f;
            local_24Ci->f04 = (float)local_17Cc + 6.0f + (float)*(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 6) - 12.0f;
            local_24Ci->f08 = local_16Ce;
            local_24Ci->f0C = 0x3f800000;
            local_24Ci->f10 = -0x6f900000;
            local_24Ci->f14 = -0x1000000;
            local_250i = (S_006C7E80_m250 *)((int)D_0099F688->f44->f70 + 64);
            local_250i->f00 = (float)local_174p + 6.0f + (float)*(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 4) - 12.0f;
            local_250i->f04 = (float)local_17Cc + 6.0f;
            local_250i->f08 = local_16Ce;
            local_250i->f0C = 0x3f800000;
            local_250i->f10 = -0x6f900000;
            local_250i->f14 = -0x1000000;
            local_254i = (S_006C7E80_m254 *)((int)D_0099F688->f44->f70 + 96);
            local_254i->f00 = (float)local_174p + 6.0f + (float)*(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 4) - 12.0f;
            local_254i->f04 = (float)local_17Cc + 6.0f + (float)*(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 6) - 12.0f;
            local_254i->f08 = local_16Ce;
            local_254i->f0C = 0x3f800000;
            local_254i->f10 = -0x6f900000;
            local_254i->f14 = -0x1000000;
        }
        if (func_006C3DB2() && (!D_00DB2454 && func_0066DC3B(1, (S_00428FFC_mC *)D_0099F688->f40))) {
            local_258h = (S_006C7E80_m2F8 *)*(int *)((char *)D_0099F688->f40 + 112);
            local_258h->f00 = (float)local_174p + 6.0f;
            local_258h->f04 = (float)local_17Cc + 6.0f;
            local_258h->f08 = local_16Ce;
            local_258h->f0C = 0x3f800000;
            local_258h->f10 = D_00910688[0];
            local_258h->f14 = -0x1000000;
            local_25C = (S_006C7E80_m25C *)(*(int *)((char *)D_0099F688->f40 + 112) + 32);
            local_25C->f00 = (float)local_174p + 6.0f;
            local_25C->f04 = (float)local_17Cc + (float)local_154b + 6.0f;
            local_25C->f08 = local_16Ce;
            local_25C->f0C = 0x3f800000;
            local_25C->f10 = D_0091068C;
            local_25C->f14 = -0x1000000;
            local_260i = (S_006C7E80_m260 *)(*(int *)((char *)D_0099F688->f40 + 112) + 64);
            local_260i->f00 = (float)local_174p + (float)local_150b + 6.0f;
            local_260i->f04 = (float)local_17Cc + 6.0f;
            local_260i->f08 = local_16Ce;
            local_260i->f0C = 0x3f800000;
            local_260i->f10 = D_00910690;
            local_260i->f14 = -0x1000000;
            local_264h = (S_006C7E80_m264 *)(*(int *)((char *)D_0099F688->f40 + 112) + 96);
            local_264h->f00 = (float)local_174p + (float)local_150b + 6.0f;
            local_264h->f04 = (float)local_17Cc + (float)local_154b + 6.0f;
            local_264h->f08 = local_16Ce;
            local_264h->f0C = 0x3f800000;
            local_264h->f10 = D_00910694;
            local_264h->f14 = -0x1000000;
        }
    } else {
        if (func_006C3DB2() && (!D_00DB2454 && func_0066DC3B(8, (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 44)))) {
            local_190p = 0.015625f;
            local_18Cc = local_190p;
            local_178p = 0.0f;
            local_180p = 0.90625f;
            local_268h = (S_006C7E80_m268 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112);
            local_268h->f00 = (float)local_174p + (float)local_1Cp;
            local_268h->f04 = (float)local_17Cc + (float)local_128o;
            local_268h->f08 = local_16Ce;
            local_268h->f0C = 0x3f800000;
            local_268h->f10 = -0x7f000001;
            local_268h->f14 = -0x1000000;
            local_268h->f18 = *(int *)&local_178p;
            local_268h->f1C = *(int *)&local_180p;
            local_26Ck = (S_006C7E80_m26C *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 32);
            local_26Ck->f00 = (float)local_174p + (float)local_1Cp;
            local_26Ck->f04 = (float)local_17Cc + 4.0f + (float)local_128o;
            local_26Ck->f08 = local_16Ce;
            local_26Ck->f0C = 0x3f800000;
            local_26Ck->f10 = -0x7f000001;
            local_26Ck->f14 = -0x1000000;
            local_26Ck->f18 = *(int *)&local_178p;
            local_26Ck->f1C = local_180p + local_190p;
            local_270g = (S_006C7E80_m270 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 64);
            local_270g->f00 = (float)local_174p + 4.0f + (float)local_1Cp;
            local_270g->f04 = (float)local_17Cc + (float)local_128o;
            local_270g->f08 = local_16Ce;
            local_270g->f0C = 0x3f800000;
            local_270g->f10 = -0x7f000001;
            local_270g->f14 = -0x1000000;
            local_270g->f18 = local_178p + local_18Cc;
            local_270g->f1C = *(int *)&local_180p;
            local_274g = (S_006C7E80_m274 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 96);
            local_274g->f00 = (float)local_174p + 4.0f + (float)local_1Cp;
            local_274g->f04 = (float)local_17Cc + 4.0f + (float)local_128o;
            local_274g->f08 = local_16Ce;
            local_274g->f0C = 0x3f800000;
            local_274g->f10 = -0x7f000001;
            local_274g->f14 = -0x1000000;
            local_274g->f18 = local_178p + local_18Cc;
            local_274g->f1C = local_180p + local_190p;
            *(u8 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120) = 0;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 124) = 0;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) += *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 64);
            (*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120))++;
            local_178p = 0.046875f;
            local_278g = (S_006C7E80_m278 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112);
            local_278g->f00 = (float)local_174p + (float)local_150b - 4.0f + (float)local_1Cp;
            local_278g->f04 = (float)local_17Cc + (float)local_128o;
            local_278g->f08 = local_16Ce;
            local_278g->f0C = 0x3f800000;
            local_278g->f10 = -0x7f000001;
            local_278g->f14 = -0x1000000;
            local_278g->f18 = *(int *)&local_178p;
            local_278g->f1C = *(int *)&local_180p;
            local_27Cj = (S_006C7E80_m27C *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 32);
            local_27Cj->f00 = (float)local_174p + (float)local_150b - 4.0f + (float)local_1Cp;
            local_27Cj->f04 = (float)local_17Cc + 4.0f + (float)local_128o;
            local_27Cj->f08 = local_16Ce;
            local_27Cj->f0C = 0x3f800000;
            local_27Cj->f10 = -0x7f000001;
            local_27Cj->f14 = -0x1000000;
            local_27Cj->f18 = *(int *)&local_178p;
            local_27Cj->f1C = local_180p + local_190p;
            local_280g = (S_006C7E80_m280 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 64);
            local_280g->f00 = (float)local_174p + (float)local_150b - 4.0f + 4.0f + (float)local_1Cp;
            local_280g->f04 = (float)local_17Cc + (float)local_128o;
            local_280g->f08 = local_16Ce;
            local_280g->f0C = 0x3f800000;
            local_280g->f10 = -0x7f000001;
            local_280g->f14 = -0x1000000;
            local_280g->f18 = local_178p + local_18Cc;
            local_280g->f1C = *(int *)&local_180p;
            local_284g = (S_006C7E80_m284 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 96);
            local_284g->f00 = (float)local_174p + (float)local_150b - 4.0f + 4.0f + (float)local_1Cp;
            local_284g->f04 = (float)local_17Cc + 4.0f + (float)local_128o;
            local_284g->f08 = local_16Ce;
            local_284g->f0C = 0x3f800000;
            local_284g->f10 = -0x7f000001;
            local_284g->f14 = -0x1000000;
            local_284g->f18 = local_178p + local_18Cc;
            local_284g->f1C = local_180p + local_190p;
            *(u8 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120) = 0;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 124) = 0;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) += *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 64);
            (*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120))++;
            local_178p = 0.0625f;
            local_180p = 0.890625f;
            local_288g = (S_006C7E80_m288 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112);
            local_288g->f00 = (float)local_174p + (float)local_1Cp;
            local_288g->f04 = (float)local_17Cc + (float)local_154b - 4.0f + (float)local_128o;
            local_288g->f08 = local_16Ce;
            local_288g->f0C = 0x3f800000;
            local_288g->f10 = -0x7f000001;
            local_288g->f14 = -0x1000000;
            local_288g->f18 = *(int *)&local_178p;
            local_288g->f1C = *(int *)&local_180p;
            local_28Cm = (S_006C7E80_m28C *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 32);
            local_28Cm->f00 = (float)local_174p + (float)local_1Cp;
            local_28Cm->f04 = (float)local_17Cc + (float)local_154b - 4.0f + 4.0f + (float)local_128o;
            local_28Cm->f08 = local_16Ce;
            local_28Cm->f0C = 0x3f800000;
            local_28Cm->f10 = -0x7f000001;
            local_28Cm->f14 = -0x1000000;
            local_28Cm->f18 = *(int *)&local_178p;
            local_28Cm->f1C = local_180p + local_190p;
            local_290j = (S_006C7E80_m290 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 64);
            local_290j->f00 = (float)local_174p + 4.0f + (float)local_1Cp;
            local_290j->f04 = (float)local_17Cc + (float)local_154b - 4.0f + (float)local_128o;
            local_290j->f08 = local_16Ce;
            local_290j->f0C = 0x3f800000;
            local_290j->f10 = -0x7f000001;
            local_290j->f14 = -0x1000000;
            local_290j->f18 = local_178p + local_18Cc;
            local_290j->f1C = *(int *)&local_180p;
            local_294j = (S_006C7E80_m294 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 96);
            local_294j->f00 = (float)local_174p + 4.0f + (float)local_1Cp;
            local_294j->f04 = (float)local_17Cc + (float)local_154b - 4.0f + 4.0f + (float)local_128o;
            local_294j->f08 = local_16Ce;
            local_294j->f0C = 0x3f800000;
            local_294j->f10 = -0x7f000001;
            local_294j->f14 = -0x1000000;
            local_294j->f18 = local_178p + local_18Cc;
            local_294j->f1C = local_180p + local_190p;
            *(u8 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120) = 0;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 124) = 0;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) += *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 64);
            (*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120))++;
            local_178p = 0.109375f;
            local_298i = (S_006C7E80_m298 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112);
            local_298i->f00 = (float)local_174p + (float)local_150b - 4.0f + (float)local_1Cp;
            local_298i->f04 = (float)local_17Cc + (float)local_154b - 4.0f + (float)local_128o;
            local_298i->f08 = local_16Ce;
            local_298i->f0C = 0x3f800000;
            local_298i->f10 = -0x7f000001;
            local_298i->f14 = -0x1000000;
            local_298i->f18 = *(int *)&local_178p;
            local_298i->f1C = *(int *)&local_180p;
            local_29Cm = (S_006C7E80_m29C *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 32);
            local_29Cm->f00 = (float)local_174p + (float)local_150b - 4.0f + (float)local_1Cp;
            local_29Cm->f04 = (float)local_17Cc + (float)local_154b - 4.0f + 4.0f + (float)local_128o;
            local_29Cm->f08 = local_16Ce;
            local_29Cm->f0C = 0x3f800000;
            local_29Cm->f10 = -0x7f000001;
            local_29Cm->f14 = -0x1000000;
            local_29Cm->f18 = *(int *)&local_178p;
            local_29Cm->f1C = local_180p + local_190p;
            local_2A0d = (S_006C7E80_m2A0 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 64);
            local_2A0d->f00 = (float)local_174p + (float)local_150b - 4.0f + 4.0f + (float)local_1Cp;
            local_2A0d->f04 = (float)local_17Cc + (float)local_154b - 4.0f + (float)local_128o;
            local_2A0d->f08 = local_16Ce;
            local_2A0d->f0C = 0x3f800000;
            local_2A0d->f10 = -0x7f000001;
            local_2A0d->f14 = -0x1000000;
            local_2A0d->f18 = local_178p + local_18Cc;
            local_2A0d->f1C = *(int *)&local_180p;
            local_2A4 = (S_006C7E80_m2A4 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 96);
            local_2A4->f00 = (float)local_174p + (float)local_150b - 4.0f + 4.0f + (float)local_1Cp;
            local_2A4->f04 = (float)local_17Cc + (float)local_154b - 4.0f + 4.0f + (float)local_128o;
            local_2A4->f08 = local_16Ce;
            local_2A4->f0C = 0x3f800000;
            local_2A4->f10 = -0x7f000001;
            local_2A4->f14 = -0x1000000;
            local_2A4->f18 = local_178p + local_18Cc;
            local_2A4->f1C = local_180p + local_190p;
            *(u8 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120) = 0;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 124) = 0;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) += *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 64);
            (*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120))++;
            local_178p = 0.0f;
            local_180p = 0.875f;
            local_18Cc = 0.03125f;
            local_190p = 0.015625f;
            local_2A8c = (S_006C7E80_m2A8 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112);
            local_2A8c->f00 = (float)local_174p + 4.0f + (float)local_1Cp;
            local_2A8c->f04 = (float)local_17Cc + (float)local_128o;
            local_2A8c->f08 = local_16Ce;
            local_2A8c->f0C = 0x3f800000;
            local_2A8c->f10 = -0x7f000001;
            local_2A8c->f14 = -0x1000000;
            local_2A8c->f18 = *(int *)&local_178p;
            local_2A8c->f1C = *(int *)&local_180p;
            local_2AC = (S_006C7E80_m2AC *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 32);
            local_2AC->f00 = (float)local_174p + 4.0f + (float)local_1Cp;
            local_2AC->f04 = (float)local_17Cc + 4.0f + (float)local_128o;
            local_2AC->f08 = local_16Ce;
            local_2AC->f0C = 0x3f800000;
            local_2AC->f10 = -0x7f000001;
            local_2AC->f14 = -0x1000000;
            local_2AC->f18 = *(int *)&local_178p;
            local_2AC->f1C = local_180p + local_190p;
            local_2B0c = (S_006C7E80_m2B0 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 64);
            local_2B0c->f00 = (float)local_174p + 4.0f + (float)local_150b - 8.0f + (float)local_1Cp;
            local_2B0c->f04 = (float)local_17Cc + (float)local_128o;
            local_2B0c->f08 = local_16Ce;
            local_2B0c->f0C = 0x3f800000;
            local_2B0c->f10 = -0x7f000001;
            local_2B0c->f14 = -0x1000000;
            local_2B0c->f18 = local_178p + local_18Cc;
            local_2B0c->f1C = *(int *)&local_180p;
            local_2B4b = (S_006C7E80_m2B4 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 96);
            local_2B4b->f00 = (float)local_174p + 4.0f + (float)local_150b - 8.0f + (float)local_1Cp;
            local_2B4b->f04 = (float)local_17Cc + 4.0f + (float)local_128o;
            local_2B4b->f08 = local_16Ce;
            local_2B4b->f0C = 0x3f800000;
            local_2B4b->f10 = -0x7f000001;
            local_2B4b->f14 = -0x1000000;
            local_2B4b->f18 = local_178p + local_18Cc;
            local_2B4b->f1C = local_180p + local_190p;
            *(u8 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120) = 0;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 124) = 0;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) += *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 64);
            (*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120))++;
            local_178p = 0.0625f;
            local_180p = 0.921875f;
            local_2B8b = (S_006C7E80_m2B8 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112);
            local_2B8b->f00 = (float)local_174p + 4.0f + (float)local_1Cp;
            local_2B8b->f04 = (float)local_17Cc + (float)local_154b - 4.0f + (float)local_128o;
            local_2B8b->f08 = local_16Ce;
            local_2B8b->f0C = 0x3f800000;
            local_2B8b->f10 = -0x7f000001;
            local_2B8b->f14 = -0x1000000;
            local_2B8b->f18 = *(int *)&local_178p;
            local_2B8b->f1C = *(int *)&local_180p;
            local_2BCe = (S_006C7E80_m2BC *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 32);
            local_2BCe->f00 = (float)local_174p + 4.0f + (float)local_1Cp;
            local_2BCe->f04 = (float)local_17Cc + (float)local_154b - 4.0f + 4.0f + (float)local_128o;
            local_2BCe->f08 = local_16Ce;
            local_2BCe->f0C = 0x3f800000;
            local_2BCe->f10 = -0x7f000001;
            local_2BCe->f14 = -0x1000000;
            local_2BCe->f18 = *(int *)&local_178p;
            local_2BCe->f1C = local_180p + local_190p;
            local_2C0b = (S_006C7E80_m2C0 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 64);
            local_2C0b->f00 = (float)local_174p + 4.0f + (float)local_150b - 8.0f + (float)local_1Cp;
            local_2C0b->f04 = (float)local_17Cc + (float)local_154b - 4.0f + (float)local_128o;
            local_2C0b->f08 = local_16Ce;
            local_2C0b->f0C = 0x3f800000;
            local_2C0b->f10 = -0x7f000001;
            local_2C0b->f14 = -0x1000000;
            local_2C0b->f18 = local_178p + local_18Cc;
            local_2C0b->f1C = *(int *)&local_180p;
            local_2C4b = (S_006C7E80_m2C4 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 96);
            local_2C4b->f00 = (float)local_174p + 4.0f + (float)local_150b - 8.0f + (float)local_1Cp;
            local_2C4b->f04 = (float)local_17Cc + (float)local_154b - 4.0f + 4.0f + (float)local_128o;
            local_2C4b->f08 = local_16Ce;
            local_2C4b->f0C = 0x3f800000;
            local_2C4b->f10 = -0x7f000001;
            local_2C4b->f14 = -0x1000000;
            local_2C4b->f18 = local_178p + local_18Cc;
            local_2C4b->f1C = local_180p + local_190p;
            *(u8 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120) = 0;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 124) = 0;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) += *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 64);
            (*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120))++;
            local_178p = 0.109375f;
            local_180p = 0.9375f;
            local_18Cc = 0.015625f;
            local_190p = 0.03125f;
            local_2C8b = (S_006C7E80_m2C8 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112);
            local_2C8b->f00 = (float)local_174p + (float)local_150b - 4.0f + (float)local_1Cp;
            local_2C8b->f04 = (float)local_17Cc + 4.0f + (float)local_128o;
            local_2C8b->f08 = local_16Ce;
            local_2C8b->f0C = 0x3f800000;
            local_2C8b->f10 = -0x7f000001;
            local_2C8b->f14 = -0x1000000;
            local_2C8b->f18 = *(int *)&local_178p;
            local_2C8b->f1C = *(int *)&local_180p;
            local_2CCh = (S_006C7E80_m2CC *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 32);
            local_2CCh->f00 = (float)local_174p + (float)local_150b - 4.0f + (float)local_1Cp;
            local_2CCh->f04 = (float)local_17Cc + 4.0f + (float)local_154b - 8.0f + (float)local_128o;
            local_2CCh->f08 = local_16Ce;
            local_2CCh->f0C = 0x3f800000;
            local_2CCh->f10 = -0x7f000001;
            local_2CCh->f14 = -0x1000000;
            local_2CCh->f18 = *(int *)&local_178p;
            local_2CCh->f1C = local_180p + local_190p;
            local_2D0e = (S_006C7E80_m2D0 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 64);
            local_2D0e->f00 = (float)local_174p + (float)local_150b - 4.0f + 4.0f + (float)local_1Cp;
            local_2D0e->f04 = (float)local_17Cc + 4.0f + (float)local_128o;
            local_2D0e->f08 = local_16Ce;
            local_2D0e->f0C = 0x3f800000;
            local_2D0e->f10 = -0x7f000001;
            local_2D0e->f14 = -0x1000000;
            local_2D0e->f18 = local_178p + local_18Cc;
            local_2D0e->f1C = *(int *)&local_180p;
            local_2D4e = (S_006C7E80_m2D4 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 96);
            local_2D4e->f00 = (float)local_174p + (float)local_150b - 4.0f + 4.0f + (float)local_1Cp;
            local_2D4e->f04 = (float)local_17Cc + 4.0f + (float)local_154b - 8.0f + (float)local_128o;
            local_2D4e->f08 = local_16Ce;
            local_2D4e->f0C = 0x3f800000;
            local_2D4e->f10 = -0x7f000001;
            local_2D4e->f14 = -0x1000000;
            local_2D4e->f18 = local_178p + local_18Cc;
            local_2D4e->f1C = local_180p + local_190p;
            *(u8 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120) = 0;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 124) = 0;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) += *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 64);
            (*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120))++;
            local_178p = 0.0f;
            local_180p = 0.921875f;
            local_2D8e = (S_006C7E80_m2D8 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112);
            local_2D8e->f00 = (float)local_174p + (float)local_1Cp;
            local_2D8e->f04 = (float)local_17Cc + 4.0f + (float)local_128o;
            local_2D8e->f08 = local_16Ce;
            local_2D8e->f0C = 0x3f800000;
            local_2D8e->f10 = -0x7f000001;
            local_2D8e->f14 = -0x1000000;
            local_2D8e->f18 = *(int *)&local_178p;
            local_2D8e->f1C = *(int *)&local_180p;
            local_2DCh = (S_006C7E80_m2DC *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 32);
            local_2DCh->f00 = (float)local_174p + (float)local_1Cp;
            local_2DCh->f04 = (float)local_17Cc + 4.0f + (float)local_154b - 8.0f + (float)local_128o;
            local_2DCh->f08 = local_16Ce;
            local_2DCh->f0C = 0x3f800000;
            local_2DCh->f10 = -0x7f000001;
            local_2DCh->f14 = -0x1000000;
            local_2DCh->f18 = *(int *)&local_178p;
            local_2DCh->f1C = local_180p + local_190p;
            local_2E0e = (S_006C7E80_m2E0 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 64);
            local_2E0e->f00 = (float)local_174p + 4.0f + (float)local_1Cp;
            local_2E0e->f04 = (float)local_17Cc + 4.0f + (float)local_128o;
            local_2E0e->f08 = local_16Ce;
            local_2E0e->f0C = 0x3f800000;
            local_2E0e->f10 = -0x7f000001;
            local_2E0e->f14 = -0x1000000;
            local_2E0e->f18 = local_178p + local_18Cc;
            local_2E0e->f1C = *(int *)&local_180p;
            local_2E4e = (S_006C7E80_m2E4 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 96);
            local_2E4e->f00 = (float)local_174p + 4.0f + (float)local_1Cp;
            local_2E4e->f04 = (float)local_17Cc + 4.0f + (float)local_154b - 8.0f + (float)local_128o;
            local_2E4e->f08 = local_16Ce;
            local_2E4e->f0C = 0x3f800000;
            local_2E4e->f10 = -0x7f000001;
            local_2E4e->f14 = -0x1000000;
            local_2E4e->f18 = local_178p + local_18Cc;
            local_2E4e->f1C = local_180p + local_190p;
            *(u8 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120) = 0;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 124) = 0;
        }
        local_150b = *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 4) - 6;
        local_154b = *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 6) - 6;
        if (local_14Ce && (func_006C3DB2() && (!D_00DB2454 && func_0066DC3B(1, D_0099F688->f44)))) {
            local_2E8d = (S_006C7E80_m2E8 *)D_0099F688->f44->f70;
            local_2E8d->f00 = (float)local_174p + 3.0f + (float)local_1Cp;
            local_2E8d->f04 = (float)local_17Cc + 3.0f + (float)local_128o;
            local_2E8d->f08 = local_16Ce;
            local_2E8d->f0C = 0x3f800000;
            local_2E8d->f10 = -0x6f900000;
            local_2E8d->f14 = -0x1000000;
            local_2ECg = (S_006C7E80_m2EC *)((int)D_0099F688->f44->f70 + 32);
            local_2ECg->f00 = (float)local_174p + 3.0f + (float)local_1Cp;
            local_2ECg->f04 = (float)local_17Cc + 3.0f + (float)*(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 6) - 6.0f + (float)local_128o;
            local_2ECg->f08 = local_16Ce;
            local_2ECg->f0C = 0x3f800000;
            local_2ECg->f10 = -0x6f900000;
            local_2ECg->f14 = -0x1000000;
            local_2F0d = (S_006C7E80_m2F0 *)((int)D_0099F688->f44->f70 + 64);
            local_2F0d->f00 = (float)local_174p + 3.0f + (float)*(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 4) - 6.0f + (float)local_1Cp;
            local_2F0d->f04 = (float)local_17Cc + 3.0f + (float)local_128o;
            local_2F0d->f08 = local_16Ce;
            local_2F0d->f0C = 0x3f800000;
            local_2F0d->f10 = -0x6f900000;
            local_2F0d->f14 = -0x1000000;
            local_2F4c = (S_006C7E80_m2F4 *)((int)D_0099F688->f44->f70 + 96);
            local_2F4c->f00 = (float)local_174p + 3.0f + (float)*(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 4) - 6.0f + (float)local_1Cp;
            local_2F4c->f04 = (float)local_17Cc + 3.0f + (float)*(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 6) - 6.0f + (float)local_128o;
            local_2F4c->f08 = local_16Ce;
            local_2F4c->f0C = 0x3f800000;
            local_2F4c->f10 = -0x6f900000;
            local_2F4c->f14 = -0x1000000;
        }
        if (func_006C3DB2() && (!D_00DB2454 && func_0066DC3B(1, (S_00428FFC_mC *)D_0099F688->f40))) {
            local_2F8c = (S_006C7E80_m2F8 *)*(int *)((char *)D_0099F688->f40 + 112);
            local_2F8c->f00 = (float)local_174p + 3.0f + (float)local_1Cp;
            local_2F8c->f04 = (float)local_17Cc + 3.0f + (float)local_128o;
            local_2F8c->f08 = local_16Ce;
            local_2F8c->f0C = 0x3f800000;
            local_2F8c->f10 = D_00910688[0];
            local_2F8c->f14 = -0x1000000;
            local_2FCf = (S_006C7E80_m2FC *)(*(int *)((char *)D_0099F688->f40 + 112) + 32);
            local_2FCf->f00 = (float)local_174p + 3.0f + (float)local_1Cp;
            local_2FCf->f04 = (float)local_17Cc + (float)local_154b + 3.0f + (float)local_128o;
            local_2FCf->f08 = local_16Ce;
            local_2FCf->f0C = 0x3f800000;
            local_2FCf->f10 = D_0091068C;
            local_2FCf->f14 = -0x1000000;
            local_300l = (S_006C7E80_m300 *)(*(int *)((char *)D_0099F688->f40 + 112) + 64);
            local_300l->f00 = (float)local_174p + (float)local_150b + 3.0f + (float)local_1Cp;
            local_300l->f04 = (float)local_17Cc + 3.0f + (float)local_128o;
            local_300l->f08 = local_16Ce;
            local_300l->f0C = 0x3f800000;
            local_300l->f10 = D_00910690;
            local_300l->f14 = -0x1000000;
            local_304l = (S_006C7E80_m304 *)(*(int *)((char *)D_0099F688->f40 + 112) + 96);
            local_304l->f00 = (float)local_174p + (float)local_150b + 3.0f + (float)local_1Cp;
            local_304l->f04 = (float)local_17Cc + (float)local_154b + 3.0f + (float)local_128o;
            local_304l->f08 = local_16Ce;
            local_304l->f0C = 0x3f800000;
            local_304l->f10 = D_00910694;
            local_304l->f14 = -0x1000000;
        }
    }
}

/* @draft 0x006CD2B1 ff7 func_006CD2B1 */
void func_006CD2B1(int arg0)
{
    int local_10i;
    int local_Cd;
    u8 local_8e;
    u8 local_4i;

    local_8e = 0;
    local_4i = 1;
    for (local_Cd = 0; local_Cd < 5; local_Cd++) {
        local_10i = arg0 / D_0090FE80[local_Cd];
        if (!local_10i) {
            if (!local_4i) {
                D_00DB4C28[local_8e] = 16;
                local_8e++;
            }
        } else {
            local_4i = 0;
            D_00DB4C28[local_8e] = local_10i + 16;
            local_8e++;
        }
        arg0 %= D_0090FE80[local_Cd];
    }
    D_00DB4C28[local_8e] = 16;
    local_8e++;
    for (local_Cd = 0; local_Cd < 5; local_Cd++) {
        D_00DB4C28[local_8e] = D_0090C0AC[local_Cd];
        local_8e++;
    }
}

/* @draft 0x006CD3B5 ff7 func_006CD3B5 */
void func_006CD3B5(s16 arg0)
{
}

/* @draft 0x006CD3BA ff7 func_006CD3BA */
void func_006CD3BA(s16 arg0, s16 arg1)
{
    D_00DB4ED0 = 1;
    D_00DB4ED4 = arg0;
    D_00DB4ED8 = arg1;
}

/* @draft 0x006CD3DC ff7 func_006CD3DC */
void func_006CD3DC(s16 arg0)
{
    if (arg0 == -1) {
        D_00DB4EA4 = 0;
    } else {
        D_00DB4EA4 = 1;
        D_00DB4EA8 = arg0;
    }
}

/* @draft 0x006CD405 ff7 func_006CD405 */
void func_006CD405(int arg0)
{
    u8 *local_134n;
    u8 *local_130l;
    int unused_12Ca;
    u16 *local_128h;
    int unused_124b;
    int local_120e;
    int unused_11Ci[70];
    S_006CD405_m4 *local_4i;

    if (D_00DB1F3E & 0x40) {
        for (local_120e = 4; local_120e < 12; local_120e++) {
            if (D_00999F4A & 1 << local_120e) {
                func_005BB2EA(local_120e);
            }
        }
    }
    if (D_00DB4EA4) {
        D_00DB3674 = func_004195AC(8, D_00DB4EA8, 8);
        func_006C7E80(arg0, 25, 0, 0, 0);
    } else if (D_00DB4ED0) {
        func_006C7E80(arg0, 22, D_00DB4ED4, D_00DB4ED8, 0);
        D_00DB4ED0 = 0;
    }
    if (D_00DB23FA & 0x4000) {
        D_00DB3674 = (S_006EBCC3_10 *)D_0090FE98;
        switch ((u32)D_0091065C) {
        case 1:
            if (D_00DB3651 != 2) {
                break;
            }
            local_4i = (S_006CD405_m4 *)D_00DABA80;
            D_00DB3674 = func_004195AC(5, *(u8 *)((char *)local_4i + D_00DB5264 * 1088 + (D_00DB3688[D_00DB5264].f00 * 4 + D_00DB3688[D_00DB5264].f04) * 6 + 76), 0);
            break;
        case 2:
            if (D_00DB3652 != 2) {
                break;
            }
            D_00DB3674 = func_004195AC(5, 18, 0);
            break;
        case 3:
            if (D_00DB3653 != 2) {
                break;
            }
            D_00DB3674 = func_004195AC(5, 19, 0);
            break;
        case 5:
            if (D_00DB3655 != 2) {
                break;
            }
            local_128h = &D_0099DA04[0].f00;
            if (*(u16 *)((char *)local_128h + (D_00DB3688[D_00DB5264].f3C + D_00DB3688[D_00DB5264].f4C) * 6) != 0xffff) {
                D_00DB3674 = func_004195AC(4, *(u16 *)((char *)local_128h + (D_00DB3688[D_00DB5264].f3C + D_00DB3688[D_00DB5264].f4C) * 6), 0);
            }
            break;
        case 6:
            if (D_00DB3656 != 2) {
                break;
            }
            local_134n = (u8 *)(D_00DB5264 * 0x440 + (int)D_00DABB88);
            if (*(u8 *)((char *)local_134n + (D_00DB3688[D_00DB5264].f70 + D_00DB3688[D_00DB5264].f74 * 3 + D_00DB3688[D_00DB5264].f84 * 3) * 8) != 255) {
                D_00DB3674 = func_004195AC(0, *(u8 *)((char *)local_134n + (D_00DB3688[D_00DB5264].f70 + D_00DB3688[D_00DB5264].f74 * 3 + D_00DB3688[D_00DB5264].f84 * 3) * 8), 0);
            }
            break;
        case 7:
            if (D_00DB3657 != 2) {
                break;
            }
            local_134n = (u8 *)(D_00DB5264 * 0x440 + (int)D_00DABD48);
            if (*(u8 *)((char *)local_134n + (D_00DB3688[D_00DB5264].fA8 + D_00DB3688[D_00DB5264].fAC + D_00DB3688[D_00DB5264].fBC) * 8) != 255) {
                D_00DB3674 = func_004195AC(1, *(u8 *)((char *)local_134n + (D_00DB3688[D_00DB5264].fA8 + D_00DB3688[D_00DB5264].fAC + D_00DB3688[D_00DB5264].fBC) * 8), 0);
            }
            break;
        case 4:
            if (D_00DB3654 != 2) {
                break;
            }
            local_134n = (u8 *)(D_00DB5264 * 0x440 + (int)D_00DABDC8);
            if (*(u8 *)((char *)local_134n + (D_00DB3688[D_00DB5264].fE0 + D_00DB3688[D_00DB5264].fE4 * 2 + D_00DB3688[D_00DB5264].fF4 * 2) * 8) != 255) {
                D_00DB3674 = func_004195AC(2, *(u8 *)((char *)local_134n + (D_00DB3688[D_00DB5264].fE0 + D_00DB3688[D_00DB5264].fE4 * 2 + D_00DB3688[D_00DB5264].fF4 * 2) * 8), 0);
            }
            break;
        case 24:
            if (D_00DB3668 != 2) {
                break;
            }
            local_130l = (u8 *)(D_00DB5268 * 0x440 + (int)&D_00DABA81[0].fAB);
            D_00DB3674 = func_004195AC(3, local_130l[D_00DB3688[D_00DB5268].f11C], 0);
            break;
        case 20:
            if (D_00DB3664 != 2) {
                break;
            }
            local_4i = (S_006CD405_m4 *)D_00DABA80;
            D_00DB3674 = func_004195AC(5, *(u8 *)((char *)local_4i + D_00DB5264 * 1088 + (D_00DB3688[D_00DB5264].f00 * 4 + D_00DB3688[D_00DB5264].f04) * 6 + 76), 0);
            break;
        case 0:
            if (!D_00DB4EB8 && !D_00BEC99C) {
                if (D_00DB5278 & 4) {
                    if (D_00DB5284 > 2) {
                        D_00DB3674 = func_004195AC(8, 6, 8);
                    } else if (D_00DB5284 < 3) {
                        D_00DB3674 = func_004195AC(8, 5, 8);
                    }
                } else if (D_00DB5284 > 2) {
                    D_00DB3674 = func_004195AC(7, D_00DB5284 - 4, 8);
                } else if (D_00DB5284 < 3) {
                    D_00DB3674 = (S_006EBCC3_10 *)(D_0090AFE8[D_00DB1818[D_00DB5284]] * 132 + (int)&D_00DB1374[0].f10);
                }
            }
        }
        func_006C7E80(arg0, 23, 0, 0, 0);
    }
}

/* @draft 0x006CDB3C ff7 func_006CDB3C */
void func_006CDB3C(int arg0, s16 arg1)
{
    int local_4i;

    switch (arg1) {
    case 0:
        func_006D3201();
        break;
    case 1:
        func_006D459B(D_00DB5264 * 0x700 + (int)&D_00DB3688[0].f00);
        break;
    case 5:
        func_006D4DBE();
        break;
    case 6:
        func_006D5B7A();
        break;
    case 4:
        func_006D6B7B();
        break;
    case 7:
        func_006D6889();
        break;
    case 2:
        switch (D_00999E12) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            local_4i = 0;
            break;
        default:
            local_4i = 7;
        }
        func_006EBCC3(*(s16 *)((char *)D_00DB4C18 + arg1 * 152) + *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 18) + 16, *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 2) + *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 20) + 14, (char *)func_004195AC(5, 18, 8), local_4i, 0x3ecd4fdf);
        break;
    case 3:
        func_006EBCC3(*(s16 *)((char *)D_00DB4C18 + arg1 * 152) + *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 18) + 18, *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 2) + *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 20) + 14, (char *)func_004195AC(5, 19, 8), 7, 0x3ecd4fdf);
        break;
    case 24:
        func_006D55CD();
        break;
    case 20:
        func_006D6EE8();
        break;
    case 21:
        func_006D74C8();
        break;
    case 19:
        func_006D8124();
        break;
    case 26:
        func_006D8330();
        break;
    case 27:
        func_006D92F5();
        break;
    case 28:
        func_006D9A0F();
        break;
    case 9:
        func_006DACFC();
    }
    func_006D23AB();
}

/* @draft 0x006CDD7B ff7 func_006CDD7B */
void func_006CDD7B(int arg0, s16 arg1)
{
    int local_4i;

    switch (arg1) {
    case 0:
        func_006D3BD4();
        break;
    case 1:
        func_006D49B4(D_00DB5264 * 0x700 + (int)&D_00DB3688[0].f00);
        break;
    case 5:
        func_006D51C7();
        break;
    case 6:
        func_006D6206();
        break;
    case 4:
        func_006D6D33();
        break;
    case 7:
        func_006D6A02();
        break;
    case 2:
        switch (D_00999E12) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            local_4i = 0;
            break;
        default:
            local_4i = 7;
        }
        func_006F0CEA(*(s16 *)((char *)D_00DB4C18 + arg1 * 152) + *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 18) + 8, *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 2) + *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 20) + 7, (char *)func_004195AC(5, 18, 8), local_4i, 0x3ecd4fdf);
        break;
    case 3:
        func_006F0CEA(*(s16 *)((char *)D_00DB4C18 + arg1 * 152) + *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 18) + 9, *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 2) + *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 20) + 7, (char *)func_004195AC(5, 19, 8), 7, 0x3ecd4fdf);
        break;
    case 24:
        func_006D588A();
        break;
    case 20:
        func_006D71D7();
        break;
    case 21:
        func_006D7AFB();
        break;
    case 19:
        func_006D81F3();
        break;
    case 26:
        func_006D8874();
        break;
    case 27:
        func_006D95AD();
        break;
    case 28:
        func_006D9E5C();
        break;
    case 9:
        func_006DAD5B();
    }
    func_006D26CD();
}

/* @draft 0x006CDFBA ff7 func_006CDFBA */
void func_006CDFBA(int arg0, s16 arg1)
{
    S_0040AA70_m8 *local_8a;
    int local_4i;

    local_8a = func_00675C8B();
    func_006D23AB();
    if (arg1 || func_0041AAD7(128)) {
        local_4i = *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 14);
    } else if (D_00DB3655 == 2 || (D_00DB3656 == 2 || (D_00DB3657 == 2 || D_00DB3654 == 2))) {
        local_4i = 20;
    } else {
        local_4i = *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 14);
    }
    func_0066014A(*(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 8) + *(s16 *)((char *)D_00DB4C18 + arg1 * 152) + D_00DB2644, *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 10) + *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 2) + D_00DB2648, *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 12), local_4i, local_8a);
}

/* @draft 0x006CE0E6 ff7 func_006CE0E6 */
void func_006CE0E6(int arg0, s16 arg1)
{
    S_0040AA70_m8 *local_8a;
    int local_4i;

    local_8a = func_00675C8B();
    func_006D26CD();
    if (arg1 || func_0041AAD7(128)) {
        local_4i = *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 14);
    } else if (D_00DB3655 == 2 || (D_00DB3656 == 2 || (D_00DB3657 == 2 || D_00DB3654 == 2))) {
        local_4i = 10;
    } else {
        local_4i = *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 14);
    }
    func_0066014A(*(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 8) + *(s16 *)((char *)D_00DB4C18 + arg1 * 152) + D_00DB2644, *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 10) + *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 2) + D_00DB2648, *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 12), local_4i, local_8a);
}

/* @draft 0x006CE212 ff7 func_006CE212 */
void func_006CE212(int arg0, s16 arg1)
{
    s16 local_24i;
    s16 local_20e;
    s16 local_1Cd;
    int local_18m[6];

    for (local_1Cd = 0; local_1Cd < *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 16); local_1Cd++) {
        local_20e = *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + local_1Cd * 8 + 22) - *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + local_1Cd * 8 + 18);
        local_24i = *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + local_1Cd * 8 + 24) - *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + local_1Cd * 8 + 20);
        func_006DDD61((S_006DDD61_8 *)(int)local_18m, *(s16 *)((char *)D_00DB4C18 + arg1 * 152) + *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + local_1Cd * 8 + 18), *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 2) + *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + local_1Cd * 8 + 20), local_20e, local_24i);
        ((int (*)(int, int))func_006DDEE0)((int)local_18m, D_0090FC70[arg1]);
    }
}

/* @draft 0x006CE35E ff7 func_006CE35E */
void func_006CE35E(int arg0, s16 arg1)
{
    s16 local_24i;
    s16 local_20e;
    s16 local_1Cd;
    int local_18m[6];

    for (local_1Cd = 0; local_1Cd < *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 16); local_1Cd++) {
        local_20e = *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + local_1Cd * 8 + 22) - *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + local_1Cd * 8 + 18);
        local_24i = *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + local_1Cd * 8 + 24) - *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + local_1Cd * 8 + 20);
        func_006DDD61((S_006DDD61_8 *)(int)local_18m, *(s16 *)((char *)D_00DB4C18 + arg1 * 152) + *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + local_1Cd * 8 + 18), *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + 2) + *(s16 *)((char *)D_00DB4C18 + arg1 * 152 + local_1Cd * 8 + 20), local_20e, local_24i);
        ((int (*)(int, int))func_006E3FDD)((int)local_18m, D_0090FC70[arg1]);
    }
}

/* @draft 0x006CE4AA ff7 func_006CE4AA */
void func_006CE4AA(int arg0, s16 arg1)
{
    func_006CDFBA(arg0 + D_00DB4C3C * 5 * 4, arg1);
    func_006CE212(arg0 + D_00DB4C3C * 5 * 4 + 8, arg1);
    func_006CDB3C(arg0 + D_00DB4C3C * 5 * 4 + 16, arg1);
    D_00DB4C3C++;
}

/* @draft 0x006CE519 ff7 func_006CE519 */
void func_006CE519(int arg0, s16 arg1)
{
    func_006CE0E6(arg0 + D_00DB4C3C * 5 * 4, arg1);
    func_006CE35E(arg0 + D_00DB4C3C * 5 * 4 + 8, arg1);
    func_006CDD7B(arg0 + D_00DB4C3C * 5 * 4 + 16, arg1);
    D_00DB4C3C++;
}

/* @draft 0x006CE588 ff7 func_006CE588 */
void func_006CE588(void)
{
    int unused_Ch[2];
    s16 local_4i;

    if (D_00DB2454) {
        func_006CE684();
    }
    if (D_00DB3651 && D_00DB1818[D_00DB5264] == 255) {
        for (local_4i = 1; local_4i < 32; local_4i++) {
            if (D_00DB3650[local_4i]) {
                func_006C6DA1(local_4i);
            }
        }
    }
    D_00DB4C3C = 0;
    for (local_4i = 0; local_4i < 32; local_4i++) {
        if (local_4i && (D_00DB3650[local_4i] && func_0041AAD7(128))) {
            continue;
        }
        if (D_00DB3650[local_4i]) {
            func_006CE4AA(D_00DB4B9C, local_4i);
        }
    }
    func_006C5785(D_00DB4B9C);
}

/* @draft 0x006CE684 ff7 func_006CE684 */
void func_006CE684(void)
{
    int local_Cd;
    int local_8i[2];

    local_Cd = func_006EB662(D_0090FEA0);
    func_006EBCC3(320 - local_Cd / 2 + 8, 178, D_0090FEA0, D_00DB352C & 0x20 ? 7 : 0, 0);
    func_006DDD61((S_006DDD61_8 *)(int)local_8i, 320 - local_Cd / 2 - 4, 166, local_Cd + 20, 48);
    func_006DDEE0((P_00DC5CF8 *)(int)local_8i, 0.0f);
}

/* @draft 0x006CE710 ff7 func_006CE710 */
void func_006CE710(void)
{
    int unused_Ch[2];
    s16 local_4i;

    if (D_00DB2454) {
        func_006CE80C();
    }
    if (D_00DB3651 && D_00DB1818[D_00DB5264] == 255) {
        for (local_4i = 1; local_4i < 32; local_4i++) {
            if (D_00DB3650[local_4i]) {
                func_006C6DA1(local_4i);
            }
        }
    }
    D_00DB4C3C = 0;
    for (local_4i = 0; local_4i < 32; local_4i++) {
        if (local_4i && (D_00DB3650[local_4i] && func_0041AAD7(128))) {
            continue;
        }
        if (D_00DB3650[local_4i]) {
            func_006CE519(D_00DB4B9C, local_4i);
        }
    }
    func_006C61E2(D_00DB4B9C);
}

/* @draft 0x006CE80C ff7 func_006CE80C */
void func_006CE80C(void)
{
    int local_Cd;
    int local_8i[2];

    local_Cd = func_006F0718(D_0090FEA0);
    func_006F0CEA(160 - local_Cd / 2 + 4, 89, D_0090FEA0, D_00DB352C & 0x20 ? 7 : 0, 0);
    func_006DDD61((S_006DDD61_8 *)(int)local_8i, 160 - local_Cd / 2 - 2, 83, local_Cd + 10, 24);
    func_006E3FDD((P_00DC5CF8 *)(int)local_8i, 0.0f);
}

/* @draft 0x006CE892 ff7 func_006CE892 */
void func_006CE892(void)
{
    s16 local_4i;

    *(int *)&local_4i = D_00DB5264;
    func_0073B9CA(1);
    D_00DB4B94 = 1;
    D_0091065C = 0xffff;
    if (D_00DB3663 == 2) {
        *(int *)&local_4i = D_00DB524C + 4;
        func_006C6DA1(19);
    }
    if (D_00DB3656 == 2) {
        func_006C6DA1(6);
    }
    if (D_00DB3655 == 2) {
        func_006C6DA1(5);
    }
    if (D_00DB3657 == 2) {
        func_006C6DA1(7);
    }
    if (D_00DB3654 == 2) {
        func_006C6DA1(4);
    }
    if (D_00DB3654 == 2) {
        func_006C6DA1(4);
    }
    if (D_00DB3651 == 2) {
        func_006C6DA1(1);
    }
    if (D_00DB3664 == 2) {
        func_006C6DA1(20);
    }
    switch (D_00DB5278) {
    case 0:
    case 1:
    case 2:
        func_00432A12(local_4i, D_00DB5258, D_00DB5260, 1 << D_00DB527C);
        break;
    case 4:
        func_00432A12(local_4i, D_00DB5258, D_00DB5260, D_00DB5248);
        break;
    case 5:
        switch (D_00999E12) {
        case 3:
        case 5:
        case 6:
        case 7:
            func_00432A12(local_4i, D_00DB5258, D_00DB5260, D_00DB5248 & 0xf & D_00999F5A[D_00DB5240]);
            break;
        default:
            func_00432A12(local_4i, D_00DB5258, D_00DB5260, D_00DB5248 & 0xf);
        }
        break;
    case 6:
        switch (D_00999E12) {
        case 4:
            func_00432A12(local_4i, D_00DB5258, D_00DB5260, D_00DB5248 & ~0xf & D_00999F5A[D_00DB5240]);
            break;
        default:
            func_00432A12(local_4i, D_00DB5258, D_00DB5260, D_00DB5248 & ~0xf);
        }
    }
}

/* @draft 0x006CEB23 ff7 func_006CEB23 */
void func_006CEB23(void)
{
    s16 local_30k;
    s16 local_2Ck;
    s16 local_28i;
    s16 local_24g;
    s16 local_20d;
    s16 local_1Ch;
    s16 local_18c;
    s16 local_14p;
    s16 local_10a;
    s16 local_Cj;
    s16 local_8h;
    s16 local_4i;

    local_24g = D_00DB4EDC;
    local_14p = D_00DB4C20;
    local_30k = D_00DB4BA8;
    local_10a = D_00DB4B98;
    local_1Ch = D_00DB3540;
    local_8h = D_00DB4BA4;
    local_4i = D_00DB5260;
    local_18c = D_00DB523C;
    local_2Ck = D_00DB5278;
    local_28i = D_00DB5248;
    local_20d = D_00DB527C;
    local_Cj = D_00DB5240;
    D_00DB5278 = local_30k;
    D_00DB5248 = local_10a;
    D_00DB527C = local_1Ch;
    D_00DB5260 = local_24g;
    D_00DB523C = local_14p;
    D_00DB5240 = local_8h;
    func_006CE892();
    D_00DB5278 = local_2Ck;
    D_00DB5248 = local_28i;
    D_00DB527C = local_20d;
    D_00DB5260 = local_4i;
    D_00DB523C = local_18c;
    D_00DB5240 = local_Cj;
    func_006CE892();
}

/* @draft 0x006CEC31 ff7 func_006CEC31 */
void func_006CEC31(void)
{
    D_00DB5270 = 0;
    D_00DB3688[0].f6C8 = 0;
    D_00DB3688[0].f6CC = 0;
    D_00DB3688[0].f6D8 = 0;
    D_00DB3688[0].f6DC = 0;
    D_00DB3688[0].f6D0 = 1;
    D_00DB3688[0].f6E0 = 1;
    D_00DB3688[0].f6D4 = 3;
    D_00DB3688[0].f6E4 = 3;
    D_00DB3688[0].f6F0 = 0;
    D_00DB3688[0].f6F4 = 1;
    D_00DB3688[0].f6E8 = 0;
    D_00DB3688[0].f6EC = 0;
    D_00DB3688[0].f6F8 = 0;
    D_00DB3688[0].f6FC = 0;
    D_00DB525C = 0;
    D_00DB5274 = 1;
    D_00DB4B90 = 0;
}

/* @draft 0x006CECDE ff7 func_006CECDE */
void func_006CECDE(void)
{
    int local_20i;
    int unused_1Cb[5];
    S_006CECDE_m8 *local_8e;
    S_006EAF72_8 *local_4i;

    if (!D_00DB4B90) {
        func_0073B9CA(2);
        D_00DB4B90 = 1;
    }
    local_4i = (S_006EAF72_8 *)&D_00DB3688[0].f6C8;
    local_8e = (S_006CECDE_m8 *)(D_00DB524C * 96 + (int)D_0099D7C4);
    if (D_0091065C == 19 && !D_00DB4B94) {
        func_006EAF72(local_4i);
        if (func_006EB5B1(32)) {
            D_00DB4B94 = 1;
            local_20i = local_4i->f04 + local_4i->f14;
            if (!(local_8e[local_20i].f03 & 2)) {
                func_0073B9CA(1);
                D_00DB5258 = 32;
                D_00DB5260 = local_8e[local_20i].f00;
                D_00DB5248 = D_00999F4A;
                switch (local_8e[local_20i].f01) {
                case 0:
                    D_00910658 = 19;
                    D_0091065C = 0;
                    D_00DB526C = local_8e[local_20i].f02;
                    func_006DBE12();
                }
            } else {
                func_0073B9CA(3);
            }
        }
    }
}

/* @draft 0x006CEE0D ff7 func_006CEE0D */
void func_006CEE0D(void)
{
}

/* @draft 0x006CEE12 ff7 func_006CEE12 */
void func_006CEE12(void)
{
}

/* @draft 0x006CEE17 ff7 func_006CEE17 */
void func_006CEE17(void)
{
}

/* @draft 0x006CEE1C ff7 func_006CEE1C */
void func_006CEE1C(void)
{
}

/* @draft 0x006CEE21 ff7 func_006CEE21 */
void func_006CEE21(void)
{
}

/* @draft 0x006CEE26 ff7 func_006CEE26 */
void func_006CEE26(void)
{
}

/* @draft 0x006CEE2B ff7 func_006CEE2B */
void func_006CEE2B(void)
{
}

/* @draft 0x006CEE30 ff7 func_006CEE30 */
void func_006CEE30(void)
{
}

/* @draft 0x006CEE35 ff7 func_006CEE35 */
void func_006CEE35(void)
{
    s16 local_18i;
    int unused_14p[2];
    s16 local_Cf;
    int unused_8m;
    s16 local_4i;

    if (D_00999F4E != D_00DB4EE0) {
        local_18i = D_00999F4E ^ D_00DB4EE0;
        local_18i &= D_00999F4E;
        if (local_18i) {
            func_0073B9CA(2);
        }
        for (local_Cf = 0; local_Cf < 3; local_Cf++) {
            if (local_18i & 1 << local_Cf) {
                func_006CD3B5(D_00DB1818[local_Cf]);
            }
        }
    }
    D_00DB4EE0 = D_00999F4E;
    if (func_006EB5B1(2)) {
        D_00DB1F3E ^= 0x40;
    }
    if (func_006EB5B1(256)) {
        D_00DB23FA ^= 0x4000;
    }
    func_006D2D6A();
    if (!D_00DB366C) {
        local_4i = func_00437476();
        if ((local_4i & 0xff) != 255 && (!D_00DB3651 && !D_00DB3663)) {
            if ((local_4i & 0xff) >= 4) {
                D_00DB524C = (local_4i & 0xff) - 4;
                D_0091065C = 19;
                func_006C6CB9(-1, -1, 19);
            } else {
                D_00DB5264 = local_4i & 0xff;
                D_0091065C = 1;
                func_006C6CB9(-1, -1, 1);
            }
        }
        if (D_00DB3651 && ((local_4i & 0xff) == 255 || (local_4i & 0xff) != D_00DB5264)) {
            for (local_Cf = 1; local_Cf < 32; local_Cf++) {
                if (D_00DB3650[local_Cf]) {
                    func_006C6DA1(local_Cf);
                    if (local_Cf == 27 || local_Cf == 26) {
                        func_00430C6A(483);
                    }
                }
            }
            D_0091065C = 0xffff;
        }
        if (D_00DB3663 && ((local_4i & 0xff) == 255 || (local_4i & 0xff) != D_00DB524C + 4)) {
            for (local_Cf = 1; local_Cf < 32; local_Cf++) {
                if (D_00DB3650[local_Cf]) {
                    func_006C6DA1(local_Cf);
                }
            }
            D_0091065C = 0xffff;
        }
    }
}

/* @draft 0x006CF0DD ff7 func_006CF0DD */
void func_006CF0DD(void)
{
}

/* @draft 0x006CF0E2 ff7 func_006CF0E2 */
void func_006CF0E2(void)
{
    D_00DB4C24 = D_00DB1E9C;
    if (D_00DB4C24 > 0x927c0) {
        D_00DB4C24 = 0x927c0;
    }
}

/* @draft 0x006CF107 ff7 func_006CF107 */
void func_006CF107(void)
{
    int local_4i;

    local_4i = D_00DB5264 * 0x700 + (int)D_00DB37D8;
    if (D_0091065C == 20 && !D_00DB4B94) {
        if (func_006EB5B1(32)) {
            D_00DB4B94 = 1;
            D_0091065C = 0;
            D_00910658 = 20;
            D_00DB526C = 23;
            D_00DB5260 = D_00DB4C24 / 10;
            func_006DBE12();
        } else {
            if (func_006EB5B1(64)) {
                D_00DB4B94 = 1;
                D_0091065C = 1;
                func_006C6DA1(20);
                func_0073B9CA(4);
            } else {
                if (func_006EB5B1(0x2000)) {
                    D_00DB4C24 += 1000;
                } else {
                    if (func_006EB5B1(0x8000)) {
                        D_00DB4C24 -= 1000;
                    } else {
                        if (func_006EB5B1(0x1000)) {
                            D_00DB4C24 += 0x2710;
                        } else {
                            if (func_006EB5B1(0x4000)) {
                                D_00DB4C24 -= 0x2710;
                            }
                        }
                    }
                }
                if (D_00DB4C24 & ~0x7fffffff) {
                    D_00DB4C24 = 0;
                }
                if (D_00DB4C24 > 0x927c0) {
                    D_00DB4C24 = 0x927c0;
                }
                if (D_00DB4C24 > D_00DB1E9C) {
                    D_00DB4C24 = D_00DB1E9C;
                }
            }
        }
    }
}

/* @draft 0x006CF2A3 ff7 func_006CF2A3 */
void func_006CF2A3(void)
{
}

/* @draft 0x006CF2A8 ff7 func_006CF2A8 */
void func_006CF2A8(void)
{
    s16 local_8a;
    S_006CF2A8_m4 *local_4i;

    D_00DB4B90 = 0;
    func_004375E9(D_00DB5264, 0);
    local_8a = D_00DABA81[D_00DB5264].f20;
    local_4i = (S_006CF2A8_m4 *)(D_00DB5264 * 0x700 + (int)&D_00DB3688[0].f00);
    D_00DB4C18->f9C = D_00DB3678[local_8a - 1];
    D_00DB4C18->fAE = D_00DB3678[local_8a - 1];
    if (!D_00DB5244) {
        local_4i->f00 = 0;
        local_4i->f04 = 0;
        local_4i->f10 = 0;
        local_4i->f14 = 0;
    }
    local_4i->f08 = local_8a;
    local_4i->f0C = 4;
    local_4i->f18 = local_8a;
    local_4i->f1C = 4;
    local_4i->f28 = 0;
    local_4i->f2C = 1;
    local_4i->f20 = 0;
    local_4i->f24 = 0;
    local_4i->f30 = 0;
}

/* @draft 0x006CF3BA ff7 func_006CF3BA */
void func_006CF3BA(void)
{
    s16 local_1Ck;
    s16 local_18f;
    int local_14d;
    s16 local_10c;
    s16 local_Ch;
    S_006CF3BA_m8 *local_8g;
    S_006EAF72_8 *local_4i;

    func_004375E9(D_00DB5264, 0);
    if (!D_00DB4B90) {
        func_0073B9CA(2);
        D_00DB4B90 = 1;
    }
    local_4i = (S_006EAF72_8 *)(D_00DB5264 * 0x700 + (int)&D_00DB3688[0].f00);
    local_8g = (S_006CF3BA_m8 *)(D_00DB5264 * 0x440 + (int)D_00DABACC);
    if (D_0091065C == 1 && !D_00DB4B94) {
        local_18f = local_4i->f00;
        local_1Ck = local_4i->f04;
        func_006EAF72(local_4i);
        local_Ch = local_4i->f00 - local_18f;
        local_10c = local_4i->f04 - local_1Ck;
        for (local_14d = 0; local_14d < 20; local_14d++) {
            if (local_8g[local_4i->f04 + local_4i->f00 * 4].f00 != 255) {
                break;
            }
            local_4i->f04 += local_10c;
            local_4i->f00 += local_Ch;
            local_4i->f04 &= 3;
            local_4i->f00 %= D_00DABA81[D_00DB5264].f20;
        }
        if (local_4i->f00 == local_18f && func_006EB5B1(0x8000)) {
            func_0073B9CA(1);
            D_00DB5258 = 18;
            D_0091065C = 2;
            if (D_00DB28F4 != 1) {
                func_006C6CB9(D_00DB4C18->f98 - 96, local_4i->f04 * 24 + 338, 2);
            } else {
                func_006C6CB9(D_00DB4C18->f98 - 48, local_4i->f04 * 12 + 169, 2);
            }
            D_00DB4B94 = 1;
        } else {
            if (local_4i->f00 == local_18f && func_006EB5B1(0x2000)) {
                func_0073B9CA(1);
                D_00DB5258 = 19;
                D_0091065C = 3;
                if (D_00DB28F4 != 1) {
                    func_006C6CB9(D_00DB4C18->f98 + D_00DB4C18->f9C + (-16), local_4i->f04 * 24 + 338, 3);
                } else {
                    func_006C6CB9(D_00DB4C18->f98 + D_00DB4C18->f9C + (-8), local_4i->f04 * 12 + 169, 3);
                }
                D_00DB4B94 = 1;
            } else {
                if (func_006EB5B1(32)) {
                    D_00DB5274 = 1;
                    D_00DB4B94 = 1;
                    if (!(local_8g[local_4i->f04 + local_4i->f00 * 4].f03 & 2)) {
                        func_0073B9CA(1);
                        D_00DB525C = local_8g[local_4i->f04 + local_4i->f00 * 4].f01;
                        D_00DB5258 = local_8g[local_4i->f04 + local_4i->f00 * 4].f00;
                        D_00DB5248 = D_00999F4A;
                        D_00DB5270 = 0;
                        switch (D_00DB525C) {
                        case 0:
                            D_00DB5274 = 1;
                            D_00910658 = 1;
                            D_0091065C = 0;
                            D_00DB526C = local_8g[local_4i->f04 + local_4i->f00 * 4].f02;
                            func_006DBE12();
                            break;
                        case 7:
                            D_00DB5274 = 0;
                            D_00910658 = 1;
                            D_0091065C = 0;
                            D_00DB526C = local_8g[local_4i->f04 + local_4i->f00 * 4].f02;
                            func_006DBE12();
                            break;
                        case 8:
                            D_00DB5270 = 1;
                        case 1:
                            D_0091065C = 6;
                            func_006C6CB9(-1, -1, 6);
                            break;
                        case 10:
                            D_00DB5270 = 1;
                        case 3:
                            D_0091065C = 5;
                            func_006C6CB9(-1, -1, 5);
                            break;
                        case 9:
                            D_00DB5270 = 1;
                        case 2:
                            D_0091065C = 7;
                            D_00DB4B94 = 1;
                            func_006C6CB9(-1, -1, 7);
                            break;
                        case 4:
                            D_0091065C = 4;
                            D_00DB4B94 = 1;
                            func_006C6CB9(-1, -1, 4);
                            break;
                        case 11:
                            if (D_00DB352C & 0x40) {
                                D_0091065C = 20;
                                D_00DB4B94 = 1;
                                func_006C6CB9(-1, -1, 20);
                            } else {
                                D_0091065C = 5;
                                D_00DB4B94 = 1;
                                D_00DB525C = 5;
                                D_00DB5258 = 8;
                                func_006C6CB9(-1, -1, 5);
                            }
                            break;
                        case 5:
                            D_0091065C = 5;
                            func_006C6CB9(-1, -1, 5);
                            break;
                        case 6:
                            D_00DB5268 = D_00DB5264;
                            D_00DB4B94 = 1;
                            if (D_00DB1818[D_00DB5264] == 2) {
                                D_0091065C = 27;
                                func_006C6CB9(-1, -1, 27);
                                func_00430C6A(467);
                            } else if (D_00DB1818[D_00DB5264] == 6) {
                                if (D_00DB169A == 2) {
                                    D_0091065C = 26;
                                    func_006C6CB9(-1, -1, 26);
                                    func_00430C6A(467);
                                } else {
                                    D_0091065C = 24;
                                    func_006C6CB9(-1, -1, 24);
                                }
                            } else {
                                D_0091065C = 24;
                                func_006C6CB9(-1, -1, 24);
                            }
                        }
                    } else {
                        func_0073B9CA(3);
                    }
                }
            }
        }
    }
}

/* @draft 0x006CF9E7 ff7 func_006CF9E7 */
void func_006CF9E7(void)
{
}

/* @draft 0x006CF9EC ff7 func_006CF9EC */
void func_006CF9EC(void)
{
    S_006CF9EC_m4 *local_4i;

    local_4i = (S_006CF9EC_m4 *)(D_00DB5264 * 0x700 + (int)D_00DB36C0);
    if (!D_00DB5244) {
        local_4i->f00 = 0;
        local_4i->f04 = 0;
        local_4i->f10 = 0;
        local_4i->f14 = 0;
    }
    local_4i->f08 = 1;
    local_4i->f0C = 3;
    local_4i->f18 = 1;
    local_4i->f1C = D_0099D7C0 * 2;
    local_4i->f28 = 2;
    local_4i->f2C = 0;
    local_4i->f20 = 0;
    local_4i->f24 = 0;
    local_4i->f30 = 0;
    local_4i->f34 = 1;
}

/* @draft 0x006CFAA3 ff7 func_006CFAA3 */
void func_006CFAA3(void)
{
    s16 local_10i;
    S_006CFAA3_mC *local_Cd;
    int local_8e;
    S_006EAF72_8 *local_4i;

    local_Cd = (S_006CFAA3_mC *)&D_0099DA04[0].f00;
    local_4i = (S_006EAF72_8 *)(D_00DB5264 * 0x700 + (int)D_00DB36C0);
    if (D_0091065C == 5) {
        if (D_0099D7C1) {
            D_0099D7C1 = 0;
            D_00DB4B94 = 1;
        }
        if (!D_00DB4B94) {
            func_006EAF72(local_4i);
            if (!local_4i->f30) {
                if (func_006EB5B1(32)) {
                    D_00DB4B94 = 1;
                    local_10i = local_4i->f00 + local_4i->f04 + local_4i->f14;
                    if (D_00DB525C == 3 || D_00DB525C == 10) {
                        local_8e = local_Cd[local_10i].f04 & 2;
                    } else {
                        local_8e = local_Cd[local_10i].f04 & 8;
                    }
                    if (!local_8e && local_Cd[local_10i].f00 != 0xffff) {
                        func_0073B9CA(1);
                        D_00DB5260 = local_Cd[local_10i].f00;
                        D_00DB526C = local_Cd[local_10i].f03;
                        D_00DB523C = local_10i;
                        func_006DBE12();
                        D_0091065C = 0;
                        D_00910658 = 5;
                        D_00DB3670 = func_00419332(4, local_Cd[local_10i].f00);
                        if (D_00DB3670 != -1) {
                            func_006C6CB9(-1, -1, 21);
                        }
                    } else {
                        func_0073B9CA(3);
                    }
                } else {
                    if (func_006EB5B1(64)) {
                        func_0073B9CA(4);
                        D_00DB4B94 = 1;
                        D_0091065C = 1;
                        func_006C6DA1(5);
                    }
                }
            }
        }
    }
}

/* @draft 0x006CFC90 ff7 func_006CFC90 */
void func_006CFC90(void)
{
}

/* @draft 0x006CFC95 ff7 func_006CFC95 */
void func_006CFC95(void)
{
    S_006CFC95_m4 *local_4i;

    local_4i = (S_006CFC95_m4 *)(D_00DB5264 * 0x700 + (int)&D_00DB3688[0].f70);
    if (!D_00DB5244) {
        local_4i->f00 = 0;
        local_4i->f04 = 0;
        local_4i->f10 = 0;
        local_4i->f14 = 0;
    }
    local_4i->f08 = 3;
    local_4i->f0C = 3;
    local_4i->f18 = 3;
    local_4i->f1C = 18;
    local_4i->f28 = 2;
    local_4i->f2C = 0;
    local_4i->f20 = 0;
    local_4i->f24 = 0;
    local_4i->f30 = 0;
    local_4i->f34 = 1;
    func_004375E9(D_00DB5264, 1);
}

/* @draft 0x006CFD58 ff7 func_006CFD58 */
void func_006CFD58(void)
{
    int local_10i;
    S_006CFD58_mC *local_Cd;
    S_006EAF72_8 *local_8e;
    int local_4i;

    func_004375E9(D_00DB5264, 1);
    local_4i = (int)D_00DABA80;
    local_Cd = (S_006CFD58_mC *)(D_00DB5264 * 0x440 + (int)D_00DABB88);
    local_8e = (S_006EAF72_8 *)(D_00DB5264 * 0x700 + (int)&D_00DB3688[0].f70);
    if (D_0091065C == 6 && !D_00DB4B94) {
        func_006EAF72(local_8e);
        if (!local_8e->f30) {
            if (func_006EB5B1(32)) {
                D_00DB4B94 = 1;
                local_10i = local_8e->f00 + local_8e->f04 * 3 + local_8e->f14 * 3;
                if (!(local_Cd[local_10i].f06 & 2) && local_Cd[local_10i].f00 != 255) {
                    func_0073B9CA(1);
                    D_00DB5260 = local_Cd[local_10i].f00;
                    D_00DB526C = local_Cd[local_10i].f05;
                    D_00DB523C = local_10i;
                    if (0) {
                        D_0091065C = 20;
                        D_00910650 = 6;
                        func_006C6CB9(-1, -1, 20);
                        D_00DB51C4 = local_Cd[local_10i].f02;
                        D_00DB51C8 = local_Cd[local_10i].f03;
                        D_00DB4EB4 = local_Cd[local_10i].f06 >> 2 & 3;
                    } else {
                        func_006DBE12();
                        D_0091065C = 0;
                        D_00910658 = 6;
                        D_00DB3670 = func_00419332(0, local_Cd[local_10i].f00);
                        if (D_00DB3670 != -1) {
                            func_006C6CB9(-1, -1, 21);
                        }
                    }
                } else {
                    func_0073B9CA(3);
                }
            } else {
                if (func_006EB5B1(64)) {
                    func_0073B9CA(4);
                    D_00DB4B94 = 1;
                    D_0091065C = 1;
                    func_006C6DA1(6);
                }
            }
        }
    }
}

/* @draft 0x006CFF74 ff7 func_006CFF74 */
void func_006CFF74(void)
{
}

/* @draft 0x006CFF79 ff7 func_006CFF79 */
void func_006CFF79(void)
{
}

/* @draft 0x006CFF7E ff7 func_006CFF7E */
void func_006CFF7E(void)
{
    int local_4i;

    switch (D_00999E12) {
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        local_4i = 0;
        break;
    default:
        local_4i = 1;
    }
    if (D_0091065C == 2 && !D_00DB4B94) {
        if (func_006EB5B1(32)) {
            if (local_4i) {
                func_0073B9CA(1);
                D_00DB4B94 = 1;
                D_0091065C = 0xffff;
                func_00432A12(D_00DB5264, D_00DB5258, D_00DB5260, D_00DB5248);
                func_006C6DA1(1);
                func_006C6DA1(2);
            } else {
                func_0073B9CA(3);
            }
        } else {
            if (func_006EB5B1(64) || func_006EB5B1(0x2000)) {
                func_0073B9CA(4);
                D_00DB4B94 = 1;
                D_0091065C = 1;
                func_006C6DA1(2);
            }
        }
    }
}

/* @draft 0x006D008D ff7 func_006D008D */
void func_006D008D(void)
{
}

/* @draft 0x006D0092 ff7 func_006D0092 */
void func_006D0092(void)
{
}

/* @draft 0x006D0097 ff7 func_006D0097 */
void func_006D0097(void)
{
    if (D_0091065C == 3 && !D_00DB4B94) {
        if (func_006EB5B1(32)) {
            func_0073B9CA(1);
            D_00DB4B94 = 1;
            D_0091065C = 0xffff;
            func_00432A12(D_00DB5264, D_00DB5258, D_00DB5260, D_00DB5248);
            func_006C6DA1(3);
            func_006C6DA1(1);
        } else {
            if (func_006EB5B1(64) || func_006EB5B1(0x8000)) {
                func_0073B9CA(4);
                D_00DB4B94 = 1;
                D_0091065C = 1;
                func_006C6DA1(3);
            }
        }
    }
}

/* @draft 0x006D016A ff7 func_006D016A */
void func_006D016A(void)
{
}

/* @draft 0x006D016F ff7 func_006D016F */
void func_006D016F(void)
{
    S_006D016F_m4 *local_4i;

    local_4i = (S_006D016F_m4 *)(D_00DB5264 * 0x700 + (int)&D_00DB3688[0].fA8);
    if (!D_00DB5244) {
        local_4i->f00 = 0;
        local_4i->f04 = 0;
        local_4i->f10 = 0;
        local_4i->f14 = 0;
    }
    local_4i->f08 = 1;
    local_4i->f0C = 3;
    local_4i->f18 = 1;
    local_4i->f1C = 16;
    local_4i->f28 = 2;
    local_4i->f2C = 0;
    local_4i->f20 = 0;
    local_4i->f24 = 0;
    local_4i->f30 = 0;
    local_4i->f34 = 1;
    func_004375E9(D_00DB5264, 2);
}

/* @draft 0x006D0232 ff7 func_006D0232 */
void func_006D0232(void)
{
    int local_10i;
    S_006D0232_mC *local_Cd;
    S_006EAF72_8 *local_8e;
    int local_4i;

    local_4i = (int)D_00DABA80;
    local_Cd = (S_006D0232_mC *)(D_00DB5264 * 0x440 + (int)D_00DABD48);
    local_8e = (S_006EAF72_8 *)(D_00DB5264 * 0x700 + (int)&D_00DB3688[0].fA8);
    func_004375E9(D_00DB5264, 2);
    if (D_0091065C == 7 && !D_00DB4B94) {
        func_006EAF72(local_8e);
        if (!local_8e->f30) {
            if (func_006EB5B1(32)) {
                D_00DB4B94 = 1;
                local_10i = local_8e->f00 + local_8e->f04 + local_8e->f14;
                if (!(local_Cd[local_10i].f06 & 2) && local_Cd[local_10i].f00 != 255) {
                    func_0073B9CA(1);
                    D_00DB5260 = local_Cd[local_10i].f00;
                    D_00DB523C = local_10i;
                    D_00DB526C = local_Cd[local_10i].f05;
                    if (1) {
                        func_006DBE12();
                        D_0091065C = 0;
                        D_00910658 = 7;
                    } else {
                        D_00DB51C4 = local_Cd[local_10i].f02;
                        D_00DB51C8 = local_Cd[local_10i].f03;
                        D_0091065C = 20;
                        D_00910650 = 7;
                        func_006C6CB9(-1, -1, 20);
                    }
                } else {
                    func_0073B9CA(3);
                }
            } else {
                if (func_006EB5B1(64)) {
                    func_0073B9CA(4);
                    D_00DB4B94 = 1;
                    D_0091065C = 1;
                    func_006C6DA1(7);
                }
            }
        }
    }
}

/* @draft 0x006D03F7 ff7 func_006D03F7 */
void func_006D03F7(void)
{
}

/* @draft 0x006D03FC ff7 func_006D03FC */
void func_006D03FC(void)
{
    if (!D_00DB5244) {
        D_00DB3688[D_00DB5264].fE0 = 0;
        D_00DB3688[D_00DB5264].fE4 = 0;
        D_00DB3688[D_00DB5264].fF0 = 0;
        D_00DB3688[D_00DB5264].fF4 = 0;
    }
    D_00DB3688[D_00DB5264].fE8 = 2;
    D_00DB3688[D_00DB5264].fEC = 3;
    D_00DB3688[D_00DB5264].fF8 = 2;
    D_00DB3688[D_00DB5264].fFC = 12;
    D_00DB3688[D_00DB5264].f108 = 2;
    D_00DB3688[D_00DB5264].f10C = 0;
    D_00DB3688[D_00DB5264].f100 = 0;
    D_00DB3688[D_00DB5264].f104 = 0;
    D_00DB3688[D_00DB5264].f110 = 0;
    D_00DB3688[D_00DB5264].f114 = 1;
    func_004375E9(D_00DB5264, 3);
}

/* @draft 0x006D0568 ff7 func_006D0568 */
void func_006D0568(void)
{
    int local_10i;
    S_006D0568_mC *local_Cd;
    S_006EAF72_8 *local_8e;
    int local_4i;

    func_004375E9(D_00DB5264, 3);
    local_4i = (int)D_00DABA80;
    local_Cd = (S_006D0568_mC *)(D_00DB5264 * 0x440 + (int)D_00DABDC8);
    local_8e = (S_006EAF72_8 *)(D_00DB5264 * 0x700 + (int)&D_00DB3688[0].fE0);
    if (D_0091065C == 4 && !D_00DB4B94) {
        func_006EAF72(local_8e);
        if (!local_8e->f30) {
            if (func_006EB5B1(32)) {
                D_00DB4B94 = 1;
                local_10i = local_8e->f00 + local_8e->f04 * 2 + local_8e->f14 * 2;
                if (!(local_Cd[local_10i].f06 & 2) && local_Cd[local_10i].f00 != 255) {
                    func_0073B9CA(1);
                    D_00DB5260 = local_Cd[local_10i].f00;
                    D_00DB526C = local_Cd[local_10i].f05;
                    D_00DB523C = local_10i;
                    func_006DBE12();
                    D_0091065C = 0;
                    D_00910658 = 4;
                } else {
                    func_0073B9CA(3);
                }
            } else {
                if (func_006EB5B1(64)) {
                    D_00DB4B94 = 1;
                    D_0091065C = 1;
                    func_006C6DA1(4);
                }
            }
        }
    }
}

/* @draft 0x006D06D5 ff7 func_006D06D5 */
void func_006D06D5(void)
{
}

/* @draft 0x006D06DA ff7 func_006D06DA */
void func_006D06DA(void)
{
    s16 local_Cb;
    S_006D06DA_m8 *local_8;
    S_006D06DA_m4 *local_4i;

    local_8 = (S_006D06DA_m8 *)(D_00DB5264 * 0x440 + (int)&D_00DABA81[0].fAB);
    local_4i = (S_006D06DA_m4 *)(D_00DB5264 * 0x700 + (int)D_00DB37A0);
    local_Cb = local_8->f06;
    D_00DB4B8C = local_Cb;
    if (D_00DB1818[D_00DB5268] == 255) {
        D_00DB4B8C = 1;
    }
    local_Cb--;
    D_00DB4C18->fE46 = D_00DB4E54[local_Cb];
    D_00DB4C18->fE58 = D_00DB4E54[local_Cb] - 3;
    if (!D_00DB5244) {
        local_4i->f00 = 0;
        local_4i->f04 = 0;
        local_4i->f10 = 0;
        local_4i->f14 = 0;
    }
    local_4i->f08 = 1;
    local_4i->f0C = D_00DB4B8C;
    local_4i->f18 = 1;
    local_4i->f1C = D_00DB4B8C;
    local_4i->f28 = 0;
    if (D_00DB4B8C == 1) {
        local_4i->f2C = 0;
    } else {
        local_4i->f2C = 1;
    }
    local_4i->f20 = 0;
    local_4i->f24 = 0;
    local_4i->f30 = 0;
    local_4i->f34 = 0;
}

/* @draft 0x006D083E ff7 func_006D083E */
void func_006D083E(void)
{
    u8 *local_Cb;
    int unused_8g;
    S_006EAF72_8 *local_4i;

    local_Cb = (u8 *)(D_00DB5268 * 0x440 + (int)&D_00DABA81[0].fAB);
    local_4i = (S_006EAF72_8 *)(D_00DB5268 * 0x700 + (int)D_00DB37A0);
    if (D_0091065C == 24 && !D_00DB4B94) {
        func_006EAF72(local_4i);
        if (func_006EB5B1(32)) {
            func_0073B9CA(1);
            D_00DB526C = local_Cb[local_4i->f04 + 3];
            D_00DB5260 = local_Cb[local_4i->f04];
            D_00DB523C = local_4i->f04;
            func_006DBE12();
            D_0091065C = 0;
            D_00910658 = 24;
            D_00DB4B94 = 1;
        } else {
            if (func_006EB5B1(64)) {
                func_0073B9CA(4);
                D_00DB4B94 = 1;
                D_0091065C = 1;
                func_006C6DA1(24);
            }
        }
    }
}

/* @draft 0x006D0946 ff7 func_006D0946 */
void func_006D0946(void)
{
}

/* @draft 0x006D094B ff7 func_006D094B */
void func_006D094B(void)
{
    func_006D91CD();
}

/* @draft 0x006D0955 ff7 func_006D0955 */
void func_006D0955(void)
{
    S_006D0955_m8 *local_8a;
    int unused_4m;

    local_8a = (S_006D0955_m8 *)(D_00DB5268 * 0x440 + (int)&D_00DABA81[0].fAB);
    if (D_0091065C == 27 && !D_00DB4B94) {
        if (func_006EB5B1(32)) {
            if (func_006D92C1() == 2) {
                D_00DB4B94 = 1;
                func_0073B9CA(1);
                D_00DB526C = local_8a->f03;
                D_00DB5260 = local_8a->f00;
                D_00DB523C = 0;
                func_006DBE12();
                func_006CE892();
                func_006D98E4();
                func_006C6DA1(27);
                func_006C6DA1(1);
            }
        } else {
            if (func_006EB5B1(64) && !func_006D92C1()) {
                func_0073B320(64, 4, 4);
                D_00DB4B94 = 1;
                D_0091065C = 1;
                func_006C6DA1(27);
            }
        }
    }
}

/* @draft 0x006D0A49 ff7 func_006D0A49 */
void func_006D0A49(void)
{
}

/* @draft 0x006D0A4E ff7 func_006D0A4E */
void func_006D0A4E(void)
{
    func_006D82C2();
}

/* @draft 0x006D0A58 ff7 func_006D0A58 */
void func_006D0A58(void)
{
    S_006D0A58_m8 *local_8a;
    int unused_4m;

    local_8a = (S_006D0A58_m8 *)(D_00DB5268 * 0x440 + (int)&D_00DABA81[0].fAB);
    if (D_0091065C == 26 && !D_00DB4B94) {
        if (func_006EB5B1(32)) {
            D_00DB4B94 = 1;
            if (func_006D8303() == 2) {
                func_0073B9CA(1);
                D_00DB526C = local_8a->f03;
                D_00DB5260 = local_8a->f00;
                D_00DB523C = 0;
                func_006DBE12();
                func_006CE892();
                func_006D9169();
                func_006C6DA1(26);
                func_006C6DA1(1);
            }
        } else {
            if (func_006EB5B1(64) && !func_006D8303()) {
                func_0073B9CA(4);
                D_00DB4B94 = 1;
                D_0091065C = 1;
                func_006C6DA1(26);
            }
        }
    }
}

/* @draft 0x006D0B48 ff7 func_006D0B48 */
void func_006D0B48(void)
{
}

/* @draft 0x006D0B4D ff7 func_006D0B4D */
void func_006D0B4D(void)
{
    int local_8a;
    S_006EAEF0_8 *local_4i;

    local_4i = (S_006EAEF0_8 *)&D_00DB3688[0].f188;
    func_006EAEF0(local_4i, 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, 1, 0, 0, 0);
    for (local_8a = 1; local_8a < 28; local_8a++) {
        if (D_00DB3650[local_8a]) {
            func_006C6DA1(local_8a);
        }
    }
    D_00DB3684 = 5;
    func_006D9963();
}

/* @draft 0x006D0BC8 ff7 func_006D0BC8 */
void func_006D0BC8(void)
{
    S_006EAF72_8 *local_4i;

    local_4i = (S_006EAF72_8 *)&D_00DB3688[0].f188;
    if (D_0091065C == 28) {
        switch (D_00DB3684) {
        case 0:
            func_006EAF72(local_4i);
            if (func_0041AAE4(32)) {
                if (!D_00DB3688[0].f188) {
                    func_006D994B();
                    D_00DB3684 = 2;
                } else {
                    func_00431BF0(0);
                }
            }
            break;
        case 1:
            if (func_0041AAE4(32) && func_006D99F9()) {
                D_00DB3684 = 3;
            }
            break;
        case 2:
            if (func_0041AAE4(32)) {
                func_00430C6A(467);
                D_00DB3684 = 1;
            }
            break;
        case 3:
            if (func_0041AAE4(32)) {
                func_00431BF0(1);
                func_006C6DA1(28);
                D_00DB1F38 = D_00DB4E48;
                D_00DB4E48++;
                D_00DB3684 = 4;
            }
            break;
        case 5:
            if (func_0041AAE4(32)) {
                D_00DB3684 = 0;
            }
        }
    }
}

/* @draft 0x006D0CFF ff7 func_006D0CFF */
void func_006D0CFF(void)
{
}

/* @draft 0x006D0D04 ff7 func_006D0D04 */
void func_006D0D04(void)
{
    int local_8a;
    S_006EAEF0_8 *local_4i;

    local_4i = (S_006EAEF0_8 *)&D_00DB3688[0].f1C0;
    func_006EAEF0(local_4i, 0, 0, 2, 1, 0, 0, 2, 1, 0, 0, 1, 0, 0, 0);
    for (local_8a = 1; local_8a < 32; local_8a++) {
        if (local_8a == 9) {
            continue;
        }
        if (D_00DB3650[local_8a]) {
            func_006C6DA1(local_8a);
        }
    }
    D_00DB4EB0 = 1;
}

/* @draft 0x006D0D85 ff7 func_006D0D85 */
void func_006D0D85(void)
{
    S_006EAF72_8 *local_4i;

    local_4i = (S_006EAF72_8 *)&D_00DB3688[0].f1C0;
    if (D_0091065C == 9) {
        func_006EAF72(local_4i);
        if (func_0041AAE4(32)) {
            if (!D_00DB3688[0].f1C0) {
                func_00431BF0(1);
            } else {
                func_00431BF0(0);
            }
            func_006C6DA1(9);
            D_00DB4EB0 = 0;
        }
    }
}

/* @draft 0x006D0DED ff7 func_006D0DED */
void func_006D0DED(s16 arg0)
{
    if (!arg0) {
        *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 12) += *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 4) / 45;
        (*(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 14))++;
    } else {
        *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 12) += *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 4) / 5;
        *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 14) += *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 6) / 5;
    }
    if (*(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 12) > *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 4) && *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 14) > *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 6)) {
        D_00DB3650[arg0] = 2;
    }
    if (*(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 12) > *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 4)) {
        *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 12) = *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 4);
    }
    if (*(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 14) > *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 6)) {
        *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 14) = *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 6);
    }
    *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 8) = *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 4) / 2 - *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 12) / 2;
    *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 10) = *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 6) / 2 - *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 14) / 2;
}

/* @draft 0x006D10B0 ff7 func_006D10B0 */
void func_006D10B0(s16 arg0)
{
    *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 12) -= *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 4) / 4;
    *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 14) -= *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 6) / 4;
    if (*(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 12) < 1 && *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 14) < 1) {
        D_00DB3650[arg0] = 0;
    }
    if (*(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 12) < 1) {
        *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 12) = 1;
    }
    if (*(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 14) < 1) {
        *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 14) = 1;
    }
    *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 8) = *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 4) / 2 - *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 12) / 2;
    *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 10) = *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 6) / 2 - *(s16 *)((char *)D_00DB4C18 + arg0 * 152 + 14) / 2;
}

/* @draft 0x006D127C ff7 func_006D127C */
void func_006D127C(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 32; local_4i++) {
        D_00DB3650[local_4i] = 0;
    }
}

/* WHAT IT DOES: Runs the windows of the battle menu for one frame, and the choice of a target while no
 *      window takes the input.
 * HOW: State 1 of a window opens it, 2 runs its own routine from D_0090FD78, 3 closes it; 0 is a closed
 *      one. Window 28 runs always, the others only while D_00DB366C is clear. Button 32 confirms: with
 *      D_00DB525C 10, and with 3 or 5 when D_00DB5270 is 0, the entry's count goes down and the entry is
 *      emptied (0xFFFF) at 0. Button 64 cancels, and gives back an item that the first of two choices took.
 * Entry: nothing. Exit: nothing; D_0091065C is the window that has the input next, D_00DB4B94 is set when
 *      a button was used. */
/* @implements 0x006D12AE ff7 func_006D12AE */
void func_006D12AE(void)
{
    int unused_10c;
    S_006D12AE_mC *local_Cd;
    s16 local_8e;
    S_006D12AE_m4 *local_4i;

    if (D_00DB3651 && D_00DB1818[D_00DB5264] == 255) {
        for (local_8e = 1; local_8e < 32; local_8e++) {
            if (D_00DB3650[local_8e]) {
                func_006C6DA1(local_8e);
            }
        }
    }
    local_4i = (S_006D12AE_m4 *)(D_00DB5264 * 0x700 + (int)D_00DB36C0);
    local_Cd = (S_006D12AE_mC *)&D_0099DA04[0].f00;
    if (func_0041AAD7(128)) {
        D_00DB4B94 = 1;
    } else {
        D_00DB4B94 = 0;
    }
    if (!D_00DB4B94 && ((D_00DB3651 == 2 || D_00DB3663 == 2) && (D_00DB366A != 2 && (D_00DB366B != 2 && func_0041AAE4(16))))) {
        func_0073B9CA(1);
        func_004374FA();
        D_00DB4B94 = 1;
        D_0091065C = 0xffff;
        for (local_8e = 1; local_8e < 32; local_8e++) {
            if (D_00DB3650[local_8e]) {
                func_006C6DA1(local_8e);
            }
        }
    }
    for (local_8e = 0; local_8e < 32; local_8e++) {
        switch ((u32)D_00DB3650[local_8e]) {
        case 1:
            func_006D0DED(local_8e);
            break;
        case 2:
            if (local_8e == 28) {
                ((int (*)())D_0090FD78[local_8e])();
            } else if (!D_00DB366C) {
                ((int (*)())D_0090FD78[local_8e])();
            }
            break;
        case 3:
            func_006D10B0(local_8e);
            break;
        case 0:
            break;
        }
    }
    if (!D_0091065C) {
        func_006DBB40();
        func_006DC451();
        D_00DB4EB8 = 0;
        if (!(D_00DB5248 & 1 << D_00DB5284)) {
            D_00DB4EB8 = 1;
        }
        if (D_0099D7C1 && (D_00DB525C == 10 || (D_00DB525C == 3 || D_00DB525C == 5))) {
            D_0099D7C1 = 0;
            D_0091065C = D_00910658;
            D_00DB4EC8 = 1;
            D_00DB4B94 = 1;
            if (D_00DB3665) {
                func_006C6DA1(21);
            }
        } else if (!D_00DB4B94) {
            if (func_006EB5B1(32)) {
                if (D_00BEC99C || D_00DB4EB8) {
                    func_0073B9CA(3);
                    D_00DB4B94 = 1;
                } else if (D_00DB5270) {
                    if (D_00DB5270 == 2) {
                        if (D_00DB525C == 10) {
                            local_Cd[local_4i->f04 + local_4i->f14].f02--;
                            if (!local_Cd[local_4i->f04 + local_4i->f14].f02) {
                                local_Cd[local_4i->f04 + local_4i->f14].f00 = 0xffff;
                            }
                        }
                        func_006CEB23();
                    } else {
                        if (D_00DB525C == 10) {
                            local_Cd[local_4i->f04 + local_4i->f14].f02--;
                            if (!local_Cd[local_4i->f04 + local_4i->f14].f02) {
                                local_Cd[local_4i->f04 + local_4i->f14].f00 = 0xffff;
                            }
                        }
                        D_00DB5270++;
                        D_00DB4EDC = D_00DB5260;
                        D_00DB4C20 = D_00DB523C;
                        D_00DB4BA8 = D_00DB5278;
                        D_00DB4B98 = D_00DB5248;
                        D_00DB3540 = D_00DB527C;
                        D_00DB4BA4 = D_00DB5240;
                        D_0091065C = D_00910658;
                        D_00DB4EC8 = 1;
                        D_00DB4B94 = 1;
                        if (D_00DB3665) {
                            func_006C6DA1(21);
                        }
                    }
                } else {
                    if (D_00DB525C == 3 || (D_00DB525C == 10 || D_00DB525C == 5)) {
                        local_Cd[local_4i->f04 + local_4i->f14].f02--;
                        if (!local_Cd[local_4i->f04 + local_4i->f14].f02) {
                            local_Cd[local_4i->f04 + local_4i->f14].f00 = 0xffff;
                        }
                    }
                    func_006CE892();
                }
            } else {
                if (func_006EB5B1(64)) {
                    if (D_00DB5270 == 2 && D_00DB525C == 10) {
                        if (!local_Cd[D_00DB4C20].f02) {
                            local_Cd[D_00DB4C20].f00 = D_00DB4EDC;
                        }
                        local_Cd[D_00DB4C20].f02++;
                        if (local_Cd[D_00DB4C20].f02 > 99) {
                            local_Cd[D_00DB4C20].f02 = 99;
                        }
                    }
                    func_0073B9CA(4);
                    D_0091065C = D_00910658;
                    D_00DB4EC8 = 1;
                    D_00DB4B94 = 1;
                    if (D_00DB3665) {
                        func_006C6DA1(21);
                    }
                }
            }
        }
    }
}

/* @draft 0x006D18D6 ff7 func_006D18D6 */
void func_006D18D6(void)
{
    int unused_4m;

    D_00DB52FC = 1;
    D_00DB4E48 = 0;
    D_00DB4C38 = D_00DB1EA0 & 0x7f;
    D_00DB4E4C = 0;
    func_006D2D6A();
    D_00DB4EE0 = D_00999F4E;
    D_00DB4EBC = 1;
    D_0091065C = 0xffff;
    func_006D127C();
    if (D_00DB4EBC) {
        D_00DB4EBC = 0;
    }
    D_00DB2454 = 0;
    D_00DB2458 = 0;
    D_00DB3524 = D_00999F4E;
    D_00DB5244 = D_00DB23FA >> 4 & 3;
}

/* WHAT IT DOES: Draws a time in seconds as minutes and seconds, in the battle.
 * HOW: Draws the colon first, one of two pictures by the lowest bit of the time, so it blinks. Then takes
 *      the four digits with the divisors 600, 60, 10 and 1 and writes four vertices for each. The time
 *      stops at 5999 (99:59). One half is for the 640 by 480 screen, the other for the 320 by 240 one.
 * Entry: a value that is not used, x and y (x is doubled for the larger screen), the time in seconds.
 *      Exit: nothing; the vertices are added to a list that D_0099F688 points to. */
/* @implements 0x006D196B ff7 func_006D196B */
void func_006D196B(int arg0, int arg1, int arg2, int arg3)
{
    S_006D196B_m6C *local_6Cl;
    S_006D196B_m68 *local_68j;
    S_006D196B_m64 *local_64j;
    S_006D196B_m60 *local_60g;
    S_006D196B_m5C *local_5Ck;
    S_006D196B_m58 *local_58h;
    S_006D196B_m54 *local_54e;
    S_006D196B_m50 *local_50f;
    S_006D196B_m4C *local_4Ci;
    S_006D196B_m48 *local_48c;
    S_006D196B_m44 *local_44d;
    S_006D196B_m40 *local_40e;
    S_006D196B_m3C *local_3Ce;
    S_006D196B_m38 *local_38b;
    S_006D196B_m34 *local_34c;
    S_006D196B_m30 *local_30p;
    int local_2Cd;
    float local_28a;
    float local_24n;
    float local_20o;
    int local_1C;
    float local_18l;
    float local_14m;
    int unused_10g[4];

    if (!func_006C3DB2()) {
        return;
    }
    if (D_00DB28F4 != 1) {
        arg1 *= 2;
        if (func_0066DC3B(5, (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 44))) {
            local_28a = (float)arg1 + 64.0f;
            local_14m = arg3 & 1 ? 0.3125f : 0.25f;
            local_18l = 0.625f;
            local_20o = 0.0625f;
            local_24n = 0.1640625f;
            local_30p = (S_006D196B_m30 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112);
            local_30p->f00 = *(int *)&local_28a;
            local_30p->f04 = (float)arg2;
            local_30p->f08 = 0x3dcccccd;
            local_30p->f0C = 0x3f800000;
            local_30p->f10 = -0x7f000001;
            local_30p->f14 = -0x1000000;
            local_30p->f18 = *(int *)&local_14m;
            local_30p->f1C = *(int *)&local_18l;
            local_34c = (S_006D196B_m34 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 32);
            local_34c->f00 = *(int *)&local_28a;
            local_34c->f04 = (float)arg2 + 42.0f;
            local_34c->f08 = 0x3dcccccd;
            local_34c->f0C = 0x3f800000;
            local_34c->f10 = -0x7f000001;
            local_34c->f14 = -0x1000000;
            local_34c->f18 = *(int *)&local_14m;
            local_34c->f1C = local_18l + local_24n;
            local_38b = (S_006D196B_m38 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 64);
            local_38b->f00 = local_28a + 16.0f;
            local_38b->f04 = (float)arg2;
            local_38b->f08 = 0x3dcccccd;
            local_38b->f0C = 0x3f800000;
            local_38b->f10 = -0x7f000001;
            local_38b->f14 = -0x1000000;
            local_38b->f18 = local_14m + local_20o;
            local_38b->f1C = *(int *)&local_18l;
            local_3Ce = (S_006D196B_m3C *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 96);
            local_3Ce->f00 = local_28a + 16.0f;
            local_3Ce->f04 = (float)arg2 + 42.0f;
            local_3Ce->f08 = 0x3dcccccd;
            local_3Ce->f0C = 0x3f800000;
            local_3Ce->f10 = -0x7f000001;
            local_3Ce->f14 = -0x1000000;
            local_3Ce->f18 = local_14m + local_20o;
            local_3Ce->f1C = local_18l + local_24n;
            *(u8 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120) = 12;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 124) = 12;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) += *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 64);
            (*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120))++;
            if (arg3 > 0x176f) {
                arg3 = 0x176f;
            }
            for (local_1C = 0; local_1C < 4; local_1C++) {
                local_2Cd = arg3 / D_0090FED0[local_1C];
                local_14m = (float)(local_2Cd % 5 * 32 + 96) * 0.00390625f;
                local_18l = local_2Cd > 4 ? 0.8125f : 0.625f;
                local_20o = 0.125f;
                local_40e = (S_006D196B_m40 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112);
                local_40e->f00 = (float)arg1;
                local_40e->f04 = (float)arg2;
                local_40e->f08 = 0x3dcccccd;
                local_40e->f0C = 0x3f800000;
                local_40e->f10 = -0x7f000001;
                local_40e->f14 = -0x1000000;
                local_40e->f18 = *(int *)&local_14m;
                local_40e->f1C = *(int *)&local_18l;
                local_44d = (S_006D196B_m44 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 32);
                local_44d->f00 = (float)arg1;
                local_44d->f04 = (float)arg2 + 42.0f;
                local_44d->f08 = 0x3dcccccd;
                local_44d->f0C = 0x3f800000;
                local_44d->f10 = -0x7f000001;
                local_44d->f14 = -0x1000000;
                local_44d->f18 = *(int *)&local_14m;
                local_44d->f1C = local_18l + local_24n;
                local_48c = (S_006D196B_m48 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 64);
                local_48c->f00 = (float)arg1 + 32.0f;
                local_48c->f04 = (float)arg2;
                local_48c->f08 = 0x3dcccccd;
                local_48c->f0C = 0x3f800000;
                local_48c->f10 = -0x7f000001;
                local_48c->f14 = -0x1000000;
                local_48c->f18 = local_14m + local_20o;
                local_48c->f1C = *(int *)&local_18l;
                local_4Ci = (S_006D196B_m4C *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 96);
                local_4Ci->f00 = (float)arg1 + 32.0f;
                local_4Ci->f04 = (float)arg2 + 42.0f;
                local_4Ci->f08 = 0x3dcccccd;
                local_4Ci->f0C = 0x3f800000;
                local_4Ci->f10 = -0x7f000001;
                local_4Ci->f14 = -0x1000000;
                local_4Ci->f18 = local_14m + local_20o;
                local_4Ci->f1C = local_18l + local_24n;
                *(u8 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120) = 12;
                *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 124) = 12;
                *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) += *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 64);
                (*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120))++;
                if (local_1C == 1) {
                    arg1 += 16;
                }
                arg3 %= D_0090FED0[local_1C];
                arg1 += 32;
            }
        }
    } else {
        if (func_0066DC3B(5, (S_00428FFC_mC *)*(int *)((char *)D_0099F688 + 44))) {
            local_28a = (float)arg1 + 32.0f + (float)D_00DB2644;
            arg2 = arg2 + D_00DB2648 + (-8);
            local_14m = arg3 & 1 ? 0.65625f : 0.625f;
            local_18l = 0.3125f;
            local_20o = 0.03125f;
            local_24n = 0.08203125f;
            local_50f = (S_006D196B_m50 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112);
            local_50f->f00 = *(int *)&local_28a;
            local_50f->f04 = (float)arg2;
            local_50f->f08 = 0x3dcccccd;
            local_50f->f0C = 0x3f800000;
            local_50f->f10 = -0x7f000001;
            local_50f->f14 = -0x1000000;
            local_50f->f18 = *(int *)&local_14m;
            local_50f->f1C = *(int *)&local_18l;
            local_54e = (S_006D196B_m54 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 32);
            local_54e->f00 = *(int *)&local_28a;
            local_54e->f04 = (float)arg2 + 21.0f;
            local_54e->f08 = 0x3dcccccd;
            local_54e->f0C = 0x3f800000;
            local_54e->f10 = -0x7f000001;
            local_54e->f14 = -0x1000000;
            local_54e->f18 = *(int *)&local_14m;
            local_54e->f1C = local_18l + local_24n;
            local_58h = (S_006D196B_m58 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 64);
            local_58h->f00 = local_28a + 8.0f;
            local_58h->f04 = (float)arg2;
            local_58h->f08 = 0x3dcccccd;
            local_58h->f0C = 0x3f800000;
            local_58h->f10 = -0x7f000001;
            local_58h->f14 = -0x1000000;
            local_58h->f18 = local_14m + local_20o;
            local_58h->f1C = *(int *)&local_18l;
            local_5Ck = (S_006D196B_m5C *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 96);
            local_5Ck->f00 = local_28a + 8.0f;
            local_5Ck->f04 = (float)arg2 + 21.0f;
            local_5Ck->f08 = 0x3dcccccd;
            local_5Ck->f0C = 0x3f800000;
            local_5Ck->f10 = -0x7f000001;
            local_5Ck->f14 = -0x1000000;
            local_5Ck->f18 = local_14m + local_20o;
            local_5Ck->f1C = local_18l + local_24n;
            *(u8 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120) = 12;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 124) = 12;
            *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) += *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 64);
            (*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120))++;
            if (arg3 > 0x176f) {
                arg3 = 0x176f;
            }
            for (local_1C = 0; local_1C < 4; local_1C++) {
                local_2Cd = arg3 / D_0090FED0[local_1C];
                local_14m = (float)(local_2Cd % 5 * 16 + 176) * 0.00390625f;
                local_18l = local_2Cd > 4 ? 0.40625f : 0.3125f;
                local_20o = 0.0625f;
                local_60g = (S_006D196B_m60 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112);
                local_60g->f00 = (float)arg1 + (float)D_00DB2644;
                local_60g->f04 = (float)arg2;
                local_60g->f08 = 0x3dcccccd;
                local_60g->f0C = 0x3f800000;
                local_60g->f10 = -0x7f000001;
                local_60g->f14 = -0x1000000;
                local_60g->f18 = *(int *)&local_14m;
                local_60g->f1C = *(int *)&local_18l;
                local_64j = (S_006D196B_m64 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 32);
                local_64j->f00 = (float)arg1 + (float)D_00DB2644;
                local_64j->f04 = (float)arg2 + 21.0f;
                local_64j->f08 = 0x3dcccccd;
                local_64j->f0C = 0x3f800000;
                local_64j->f10 = -0x7f000001;
                local_64j->f14 = -0x1000000;
                local_64j->f18 = *(int *)&local_14m;
                local_64j->f1C = local_18l + local_24n;
                local_68j = (S_006D196B_m68 *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 64);
                local_68j->f00 = (float)arg1 + 16.0f + (float)D_00DB2644;
                local_68j->f04 = (float)arg2;
                local_68j->f08 = 0x3dcccccd;
                local_68j->f0C = 0x3f800000;
                local_68j->f10 = -0x7f000001;
                local_68j->f14 = -0x1000000;
                local_68j->f18 = local_14m + local_20o;
                local_68j->f1C = *(int *)&local_18l;
                local_6Cl = (S_006D196B_m6C *)(*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) + 96);
                local_6Cl->f00 = (float)arg1 + 16.0f + (float)D_00DB2644;
                local_6Cl->f04 = (float)arg2 + 21.0f;
                local_6Cl->f08 = 0x3dcccccd;
                local_6Cl->f0C = 0x3f800000;
                local_6Cl->f10 = -0x7f000001;
                local_6Cl->f14 = -0x1000000;
                local_6Cl->f18 = local_14m + local_20o;
                local_6Cl->f1C = local_18l + local_24n;
                *(u8 *)*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120) = 12;
                *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 124) = 12;
                *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 112) += *(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 64);
                (*(int *)((char *)*(int *)((char *)D_0099F688 + 44) + 120))++;
                if (local_1C == 1) {
                    arg1 += 8;
                }
                arg3 %= D_0090FED0[local_1C];
                arg1 += 16;
            }
        }
    }
}

/* @draft 0x006D23AB ff7 func_006D23AB */
void func_006D23AB(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_00660965(0, local_4i);
    func_0066070A(2, 0, local_4i);
    func_0066E00A(D_00DB25D8, local_4i);
    func_0066093A((int)D_00DB25E4, local_4i);
    func_0066E00A(D_00DB25F4, local_4i);
    func_0066E00A(D_00DB25F8, local_4i);
    func_0066E00A(D_00DB25B0, local_4i);
    func_0066E00A(D_00DB25B4, local_4i);
    func_0066E00A(D_00DB25B8, local_4i);
    func_0066E00A(D_00DB25C0, local_4i);
    func_0066E00A(D_00DB25BC, local_4i);
    func_0066E00A(D_00DB2F80, local_4i);
    func_0066E00A(D_00DB2CC4, local_4i);
    func_0066E00A(D_00DB2F78, local_4i);
    func_0066E00A(D_00DB2F7C, local_4i);
    func_0066E00A(D_00DB2CCC, local_4i);
    func_0066E00A(D_00DB2CC0, local_4i);
    func_00660965(1, local_4i);
    func_0066070A(2, 0, local_4i);
    func_0066E00A(D_00DB25E8, local_4i);
    func_0066E00A(D_00DB25EC, local_4i);
    func_0066E00A(D_00DB25DC, local_4i);
    func_0066E00A(D_00DB25E0, local_4i);
    func_0066E00A(D_00DB25C4, local_4i);
    func_0066E00A(D_00DB25F0, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB2F7C);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB2CCC);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB2CC0);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB2F80);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB2CC4);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB2F78);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25F4);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25F8);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25E8);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25EC);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25DC);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25E0);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25B0);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25B4);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25B8);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25C0);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25BC);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25C4);
    func_006710B8(D_00DB25E4);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25D8);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25F0);
    func_0066014A(0, 0, 640, 480, local_4i);
}

/* @draft 0x006D26CD ff7 func_006D26CD */
void func_006D26CD(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    func_00660965(0, local_4i);
    func_0066070A(2, 0, local_4i);
    func_0066E00A(D_00DB25D8, local_4i);
    func_0066093A((int)D_00DB25E4, local_4i);
    func_0066E00A(D_00DB2630, local_4i);
    func_0066E00A(D_00DB2634, local_4i);
    func_0066E00A(D_00DB25C0, local_4i);
    func_0066E00A(D_00DB2CC8, local_4i);
    func_0066E00A(D_00DB2F78, local_4i);
    func_0066E00A(D_00DB2D70, local_4i);
    func_00660965(1, local_4i);
    func_0066070A(2, 0, local_4i);
    func_0066E00A(D_00DB25E8, local_4i);
    func_0066E00A(D_00DB25EC, local_4i);
    func_0066E00A(D_00DB25DC, local_4i);
    func_0066E00A(D_00DB25E0, local_4i);
    func_0066E00A(D_00DB2638, local_4i);
    func_0066E00A(D_00DB25F0, local_4i);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB2D70);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB2CC8);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB2F78);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB2630);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25E8);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25EC);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25DC);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25E0);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB2634);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB2638);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25C0);
    func_006710B8(D_00DB25E4);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25D8);
    func_0066DFF5((S_0066EFC8_8 *)D_00DB25F0);
    func_0066014A(D_00DB2644, D_00DB2648, D_00DB264C, D_00DB2650, local_4i);
}

/* @draft 0x006D2912 ff7 func_006D2912 */
void func_006D2912(void)
{
    D_00DB4E50 = 0;
    D_00DB3670 = 0;
    D_00DB4C1C = 0;
    D_00DB4E98 = 0;
    D_00DB4E9C = 0;
    D_00DB4EA0 = 0;
    D_00DB4EA4 = 0;
    D_00DB4EA8 = 0;
    D_00DB4C38 = 0;
    D_00DB4E48 = D_00DB4C38;
    D_00DB3684 = D_00DB4E48;
    D_00DB4B94 = 0;
    D_00DB4EB4 = 0;
    D_00DB4EB8 = 0;
    D_00DB4EBC = 0;
    D_00DB4EC0 = 0;
    D_00DB4EC4 = 0;
    D_0090FE78 = -1;
    D_00DB3680 = 0;
    D_00DB367C = D_00DB3680;
    D_00DB4EC8 = 0;
    D_00DB4CC0 = 0;
    D_00DB4ECC = 0;
    D_00DB4ED0 = 0;
    D_00DB4ED4 = 0;
    D_00DB4ED8 = 0;
    D_00DB4C3C = 0;
    D_00DB4EDC = 0;
    D_00DB4C20 = 0;
    D_00DB4BA8 = 0;
    D_00DB4B98 = 0;
    D_00DB3540 = 0;
    D_00DB4BA4 = 0;
    D_00DB4B90 = 0;
    D_00DB4E4C = 0;
    D_00DB4EE0 = 0;
    D_00DB4C24 = 0;
}

/* @draft 0x006D2A5A ff7 func_006D2A5A */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_006D2A5A(void)
{
    if (func_00404D80() == 2) {
        D_00DB4C18 = (P_00DB4C18 *)D_0090DA00;
        D_00DB3678 = (s16 *)D_0090FEB8;
        D_00DB4E54 = (u8 *)"8Xx";
    } else {
        D_00DB4C18 = (P_00DB4C18 *)D_0090EB38;
        D_00DB3678 = (s16 *)D_0090FEC0;
        D_00DB4E54 = (u8 *)D_0090FECC;
    }
    func_006DB98E();
    func_006D2912();
    memset((char *)&D_00DB3688[0].f00, 0, 0x1500);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
