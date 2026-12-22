#include "game.h"

/* @draft 0x005D3840 ff7 func_005D3840 */
S_0044246C_m50 *func_005D3840(S_005D3840_8 *arg0, int arg1, int arg2, S_0044246C_m50 *arg3, S_00428FFC_mC *arg4, S_00428FFC_mC *arg5, S_00428FFC_mC *arg6, S_00428FFC_mC *arg7)
{
    int local_68i;
    S_005D3840_m64 *local_64j;
    S_005D3840_m60 *local_60j;
    int local_5Cj;
    S_005D3840_m58 *local_58h;
    s16 local_54h[2];
    s16 local_50e;
    S_005D3840_m4C *local_4Ch;
    s16 local_48f[2];
    s16 local_44c;
    int local_40;
    int local_3Ch;
    S_005D3840_m38 *local_38d;
    int local_34b;
    S_005D3840_m30 *local_30c;
    s16 local_2Cf[2];
    s16 local_28p;
    S_005D3840_m24 *local_24a;
    int local_20a;
    P_00A488B4 *local_1Ca;
    int local_18n;
    s16 local_14o;
    P_00A488B4 *local_10l;
    s16 local_Ck[2];
    s16 local_8i;
    P_00A9D7E0 *local_4i;

    if (arg0->f00) {
        local_30c = arg0->f10;
        func_00666D40();
        func_00666D6A(9, 4, arg4);
        func_00666D6A(9, 1, arg5);
        func_00666D6A(11, 4, arg6);
        func_00666D6A(11, 1, arg7);
        local_18n = (int)arg0->f00 + 4;
        local_58h = (S_005D3840_m58 *)(local_18n + *arg0->f00);
        local_60j = (S_005D3840_m60 *)func_00666D07();
        local_20a = local_58h->f00;
        *(int *)&local_58h += 2;
        local_14o = local_58h->f00 & 0x19f | arg0->f0C;
        *(int *)&local_58h += 2;
        local_4i = (P_00A9D7E0 *)(local_18n + local_58h->f00);
        local_10l = (P_00A488B4 *)(local_18n + local_58h->f02);
        local_1Ca = (P_00A488B4 *)(local_18n + local_58h->f04);
        for (local_5Cj = 0; local_5Cj < local_20a; local_5Cj++) {
            func_0066749B(local_4i, local_10l, local_1Ca);
            func_006674CD();
            local_4i = (P_00A9D7E0 *)(local_18n + *(s16 *)((char *)local_58h + 16));
            local_10l = (P_00A488B4 *)(local_18n + *(s16 *)((char *)local_58h + 18));
            local_1Ca = (P_00A488B4 *)(local_18n + local_58h->f14);
            func_0066750E((int *)(int)&local_40);
            if (!(local_40 & 0x60000)) {
                if (arg0->f04 & 0x20) {
                    local_3Ch = 1;
                } else {
                    func_00667540((int *)(int)&local_3Ch);
                }
                if (local_3Ch > 0) {
                    local_60j->f00 = 0x7000000;
                    func_0066752E((int *)(int)&local_68i);
                    local_60j->f0C = local_58h->f08;
                    local_60j->f14 = local_58h->f0C;
                    local_60j->f1C = *(s16 *)((char *)local_58h + 14);
                    local_60j->f16 = local_14o;
                    if (arg0->f04 & 0x80) {
                        local_34b = local_58h->f06 & 0xff;
                        local_34b = local_34b << 16 | 0x24000000 | local_34b * 256 | local_34b;
                        if (arg0->f0A) {
                            func_0066BCF7((S_0066BCF7_8 *)(int)&local_34b, arg0->f0A, (P_00A76A28 *)((int)local_60j + 4));
                            *(u8 *)((char *)local_60j + 7) = 36;
                        } else {
                            local_60j->f04 = local_34b;
                        }
                    } else {
                        local_60j->f04 = local_34b << 16 | 0x24000000 | local_34b * 256 | local_34b;
                    }
                    if (arg0->f04 & 8) {
                        *(u8 *)((char *)local_60j + 7) |= 2;
                    }
                    func_00669EEE((S_00669EEE_m64 *)local_60j);
                }
            }
            *(int *)&local_58h += 16;
        }
        local_20a = local_58h->f00;
        *(int *)&local_58h += 4;
        local_64j = (S_005D3840_m64 *)func_00666D07();
        local_4i = (P_00A9D7E0 *)(local_18n + local_58h->f00);
        local_10l = (P_00A488B4 *)(local_18n + local_58h->f02);
        local_1Ca = (P_00A488B4 *)(local_18n + local_58h->f04);
        for (local_5Cj = 0; local_5Cj < local_20a; local_5Cj++) {
            local_Ck[0] = local_4i->f00 + local_30c->f00;
            local_Ck[1] = local_4i->f02 + local_30c->f02;
            local_8i = local_4i->f04 + local_30c->f04;
            local_48f[0] = local_10l->f00 + local_30c->f00;
            local_48f[1] = local_10l->f02 + local_30c->f02;
            local_44c = local_10l->f04 + local_30c->f04;
            local_54h[0] = local_1Ca->f00 + local_30c->f00;
            local_54h[1] = local_1Ca->f02 + local_30c->f02;
            local_50e = local_1Ca->f04 + local_30c->f04;
            func_0066749B((P_00A9D7E0 *)(int)local_Ck, (P_00A488B4 *)(int)local_48f, (P_00A488B4 *)(int)local_54h);
            func_006674CD();
            local_4i = (P_00A9D7E0 *)(local_18n + local_58h->f14);
            local_10l = (P_00A488B4 *)(local_18n + local_58h->f16);
            local_1Ca = (P_00A488B4 *)(local_18n + local_58h->f18);
            func_0066750E((int *)(int)&local_40);
            if (!(local_40 & 0x60000)) {
                if (arg0->f04 & 0x20) {
                    local_3Ch = 1;
                } else {
                    func_00667540((int *)(int)&local_3Ch);
                }
                if (local_3Ch >= 0) {
                    local_24a = (S_005D3840_m24 *)(local_18n + local_58h->f06);
                    local_2Cf[0] = local_24a->f00 + local_30c->f00;
                    local_2Cf[1] = local_24a->f02 + local_30c->f02;
                    local_28p = local_24a->f04 + local_30c->f04;
                    func_006674EE((S_006670D7_8 *)(int)local_2Cf);
                    func_006674FB();
                    func_0066752E((int *)(int)&local_68i);
                    local_64j->f00 = 0x9000000;
                    local_64j->f0C = local_58h->f08;
                    local_64j->f14 = local_58h->f0C;
                    local_64j->f1C = *(s16 *)((char *)local_58h + 14);
                    local_64j->f24 = local_58h->f10;
                    local_64j->f16 = local_14o;
                    if (arg0->f04 & 0x80) {
                        local_34b = *(s16 *)((char *)local_58h + 18) & 0xff;
                        local_34b = local_34b << 16 | 0x2c000000 | local_34b * 256 | local_34b;
                        if (arg0->f0A) {
                            func_0066BCF7((S_0066BCF7_8 *)(int)&local_34b, arg0->f0A, (P_00A76A28 *)((int)local_64j + 4));
                            *(u8 *)((char *)local_64j + 7) = 44;
                        } else {
                            local_64j->f04 = local_34b;
                        }
                    } else {
                        local_34b = arg0->f0A & 0xff;
                        local_64j->f04 = local_34b << 16 | 0x2c000000 | local_34b * 256 | local_34b;
                    }
                    if (arg0->f04 & 8) {
                        *(u8 *)((char *)local_64j + 7) |= 2;
                    }
                    func_00669EEE((S_00669EEE_m64 *)local_64j);
                }
            }
            *(int *)&local_58h += 20;
            local_30c++;
        }
        local_20a = local_58h->f00;
        *(int *)&local_58h += 4;
        local_38d = (S_005D3840_m38 *)func_00666D07();
        local_4i = (P_00A9D7E0 *)(local_18n + local_58h->f00);
        local_10l = (P_00A488B4 *)(local_18n + local_58h->f02);
        local_1Ca = (P_00A488B4 *)(local_18n + local_58h->f04);
        for (local_5Cj = 0; local_5Cj < local_20a; local_5Cj++) {
            func_0066749B(local_4i, local_10l, local_1Ca);
            func_006674CD();
            local_4i = (P_00A9D7E0 *)(local_18n + local_58h->f14);
            local_10l = (P_00A488B4 *)(local_18n + local_58h->f16);
            local_1Ca = (P_00A488B4 *)(local_18n + local_58h->f18);
            func_0066750E((int *)(int)&local_40);
            if (!(local_40 & 0x60000)) {
                if (arg0->f04 & 0x20) {
                    local_3Ch = 1;
                } else {
                    func_00667540((int *)(int)&local_3Ch);
                }
                if (local_3Ch >= 0) {
                    local_38d->f00 = 0x6000000;
                    func_0066752E((int *)(int)&local_68i);
                    if (arg0->f0A) {
                        func_0066BDE1((S_0066BCF7_8 *)((int)local_58h + 8), (S_0066BCF7_8 *)((int)local_58h + 12), (S_0066BCF7_8 *)((int)local_58h + 16), arg0->f0A, (P_00A76A28 *)((int)local_38d + 4), (P_00A76A28 *)((int)local_38d + 12), (P_00A76A28 *)((int)local_38d + 20));
                    } else {
                        local_38d->f04 = local_58h->f08;
                        local_38d->f0C = local_58h->f0C;
                        local_38d->f14 = local_58h->f10;
                    }
                    if (arg0->f04 & 8) {
                        *(u8 *)((char *)local_38d + 7) |= 2;
                    }
                    func_00669EEE((S_00669EEE_m64 *)local_38d);
                }
            }
            *(int *)&local_58h += 20;
        }
        local_20a = local_58h->f00;
        *(int *)&local_58h += 4;
        local_4Ch = (S_005D3840_m4C *)func_00666D07();
        local_4i = (P_00A9D7E0 *)(local_18n + local_58h->f00);
        local_10l = (P_00A488B4 *)(local_18n + local_58h->f02);
        local_1Ca = (P_00A488B4 *)(local_18n + local_58h->f04);
        for (local_5Cj = 0; local_5Cj < local_20a; local_5Cj++) {
            func_0066749B(local_4i, local_10l, local_1Ca);
            func_006674CD();
            local_4i = (P_00A9D7E0 *)(local_18n + local_58h->f18);
            local_10l = (P_00A488B4 *)(local_18n + local_58h->f1A);
            local_1Ca = (P_00A488B4 *)(local_18n + local_58h->f1C);
            func_0066750E((int *)(int)&local_40);
            if (!(local_40 & 0x60000)) {
                if (arg0->f04 & 0x20) {
                    local_3Ch = 1;
                } else {
                    func_00667540((int *)(int)&local_3Ch);
                }
                if (local_3Ch >= 0) {
                    func_006674EE((S_006670D7_8 *)(local_18n + local_58h->f06));
                    func_006674FB();
                    func_0066752E((int *)(int)&local_68i);
                    local_4Ch->f00 = 0x8000000;
                    if (arg0->f0A) {
                        func_0066BDE1((S_0066BCF7_8 *)((int)local_58h + 8), (S_0066BCF7_8 *)((int)local_58h + 12), (S_0066BCF7_8 *)((int)local_58h + 16), arg0->f0A, (P_00A76A28 *)((int)local_4Ch + 4), (P_00A76A28 *)((int)local_4Ch + 12), (P_00A76A28 *)((int)local_4Ch + 20));
                        func_0066BCF7((S_0066BCF7_8 *)((int)local_58h + 20), arg0->f0A, (P_00A76A28 *)((int)local_4Ch + 28));
                    } else {
                        local_4Ch->f04 = local_58h->f08;
                        local_4Ch->f0C = local_58h->f0C;
                        local_4Ch->f14 = local_58h->f10;
                        local_4Ch->f1C = *(int *)((char *)local_58h + 20);
                    }
                    if (arg0->f04 & 8) {
                        *(u8 *)((char *)local_4Ch + 7) |= 2;
                    }
                    func_00669EEE((S_00669EEE_m64 *)local_4Ch);
                }
            }
            *(int *)&local_58h += 24;
        }
        return (S_0044246C_m50 *)local_4Ch;
    }
    return arg3;
}
