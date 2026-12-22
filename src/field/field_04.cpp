#include "game.h"

/* @draft 0x0064D140 ff7 func_0064D140 */
void func_0064D140(void)
{
    func_0064D14A();
}

/* @draft 0x0064D14A ff7 func_0064D14A */
void func_0064D14A(void)
{
    D_00D76620[0].f00 = (int)D_00CF0B40;
    D_00D76620[0].f04 = 0.0f;
    D_00D76620[0].f08 = 0.0f;
    D_00D76620[0].f0C = 0;
    D_00D76620[0].f10 = 0.0f;
    D_00D76620[0].f14 = 0.0f;
    D_00D76620[0].f18 = 0;
    D_00D76620[0].f1C = 0;
    D_00D76620[0].f20 = 0;
    D_00D76620[0].f24 = 0x3e000000;
    D_00D76620[0].f28 = 0;
    D_00D76620[0].f2C = 0x3e000000;
    D_00D76620[0].f30 = 0x3f781062;
    D_00D76620[0].f34 = 0x3e7be76d;
    D_00D76620[0].f38 = 0;
    D_00D76620[0].f3C = 0x3e7be76d;
    D_00D76620[0].f40 = 0x3f781062;
    D_00D76620[0].f44 = 0x37a7c5ac;
    D_00D76620[0].f48 = 9;
    D_00D7666C = D_00CF0B40;
    D_00D76670 = 0;
    D_00D76674 = 0;
    D_00D76678 = 0;
    D_00D7667C = 0;
    D_00D76680 = 0;
    D_00D76684 = 0;
    D_00D76688 = 0;
    D_00D7668C = 0;
    D_00D76690 = 0x3e800000;
    D_00D76694 = 0;
    D_00D76698 = 0x3e800000;
    D_00D7669C = 0x3f781062;
    D_00D766A0 = 0x3ebdf3b6;
    D_00D766A4 = 0;
    D_00D766A8 = 0x3ebdf3b6;
    D_00D766AC = 0x3f781062;
    D_00D766B0 = 0x3727c5ac;
    D_00D766B4 = 9;
    D_00D766B8 = D_00CF0B40;
    D_00D766BC = 0;
    D_00D766C0 = 0;
    D_00D766C4 = 0;
    D_00D766C8 = 0;
    D_00D766CC = 0;
    D_00D766D0 = 0;
    D_00D766D4 = 0;
    D_00D766D8 = 0;
    D_00D766DC = 0x3ec00000;
    D_00D766E0 = 0;
    D_00D766E4 = 0x3ec00000;
    D_00D766E8 = 0x3f781062;
    D_00D766EC = 0x3efdf3b6;
    D_00D766F0 = 0;
    D_00D766F4 = 0x3efdf3b6;
    D_00D766F8 = 0x3f781062;
    D_00D766FC = 0x3727c5ac;
    D_00D76700 = 9;
    D_00D76704 = D_00CF0B40;
    D_00D76708 = 0;
    D_00D7670C = 0;
    D_00D76710 = 0;
    D_00D76714 = 0;
    D_00D76718 = 0;
    D_00D7671C = 0;
    D_00D76720 = 0;
    D_00D76724 = 0;
    D_00D76728 = 0x3f000000;
    D_00D7672C = 0;
    D_00D76730 = 0x3f000000;
    D_00D76734 = 0x3f781062;
    D_00D76738 = 0x3f1ef9db;
    D_00D7673C = 0;
    D_00D76740 = 0x3f1ef9db;
    D_00D76744 = 0x3f781062;
    D_00D76748 = 0x3727c5ac;
    D_00D7674C = 9;
    D_00D76750 = D_00CF0B40;
    D_00D76754 = 0;
    D_00D76758 = 0;
    D_00D7675C = 0;
    D_00D76760 = 0;
    D_00D76764 = 0;
    D_00D76768 = 0;
    D_00D7676C = 0;
    D_00D76770 = 0;
    D_00D76774 = 0x3f200000;
    D_00D76778 = 0;
    D_00D7677C = 0x3f200000;
    D_00D76780 = 0x3f781062;
    D_00D76784 = 0x3f3ef9db;
    D_00D76788 = 0;
    D_00D7678C = 0x3f3ef9db;
    D_00D76790 = 0x3f781062;
    D_00D76794 = 0x3727c5ac;
    D_00D76798 = 9;
}

/* @draft 0x0064D50B ff7 func_0064D50B */
void func_0064D50B(S_00663133_8 *arg0, S_0064D50B_C *arg1)
{
    int local_18;
    int local_14g;
    s16 local_10e;
    s16 local_Cg[2];
    s16 local_8g;
    int local_4i;

    local_14g = 0;
    if ((D_00DB21E2 == 1 && !D_00CB246A) || D_00DB21E2 == 2) {
        func_00661F59();
        func_00663133(arg0);
        func_006631C7((S_00660E0B_8 *)arg0);
        func_00661436(D_00CF08B4, D_00CF08B8);
        for (local_10e = 0; local_10e < 12; local_10e++) {
            if (*(u8 *)((char *)D_00CF0B04 + local_10e + 536) == 1) {
                local_Cg[0] = (arg1[local_10e].f00 + arg1[local_10e].f06) / 2;
                local_Cg[1] = (arg1[local_10e].f02 + arg1[local_10e].f08) / 2;
                local_8g = (arg1[local_10e].f04 + arg1[local_10e].f0A) / 2;
                if (local_Cg[0] || local_Cg[1]) {
                    func_00662B3D((P_009E5084 *)(int)local_Cg, (S_00662B3D_C *)(int)local_Cg, (int *)(int)&local_4i, (int *)(int)&local_18);
                    local_14g = D_00D76618 >> 2 & 3;
                    D_00D76620[local_14g].f00 = (int)D_00CF0B40;
                    D_00D76620[0].f00 = (int)D_00CF0B40;
                    D_00D76620[local_14g].f04 = (float)(local_Cg[0] * D_00CF08A0 - D_00CF08A0 * 7 + D_00CF0C18 * D_00CF08A0 + D_00CF08AC);
                    D_00D76620[0].f04 = D_00D76620[local_14g].f04;
                    D_00D76620[local_14g].f08 = (float)(local_Cg[1] * D_00CF08A0 - D_00CF08A0 * 8 + D_00CF0C1C * D_00CF08A0 + D_00CF08B0) - (float)(D_00CF08A0 * 4);
                    D_00D76620[0].f08 = D_00D76620[local_14g].f08;
                    D_00D76620[local_14g].f0C = *(int *)((char *)D_00D76620 + local_14g * 76 + 4);
                    D_00D76620[0].f0C = D_00D76620[local_14g].f0C;
                    D_00D76620[local_14g].f10 = D_00D76620[local_14g].f08 + D_00CF08C4;
                    D_00D76620[0].f10 = D_00D76620[local_14g].f10;
                    D_00D76620[local_14g].f14 = D_00D76620[local_14g].f04 + D_00CF08C4;
                    D_00D76620[0].f14 = D_00D76620[local_14g].f14;
                    D_00D76620[local_14g].f18 = *(int *)((char *)D_00D76620 + local_14g * 76 + 8);
                    D_00D76620[0].f18 = D_00D76620[local_14g].f18;
                    D_00D76620[local_14g].f1C = *(int *)((char *)D_00D76620 + local_14g * 76 + 20);
                    D_00D76620[0].f1C = D_00D76620[local_14g].f1C;
                    D_00D76620[local_14g].f20 = *(int *)((char *)D_00D76620 + local_14g * 76 + 16);
                    D_00D76620[0].f20 = D_00D76620[local_14g].f20;
                    D_00D76620[0].f48 = 9;
                    D_00D76620[local_14g].f48 = 9;
                    func_00639F5F((S_00639F5F_8 *)(local_14g * 76 + (int)&D_00D76620[0].f00));
                    D_00CF0B44 = 1;
                }
            }
        }
        for (local_10e = 0; local_10e < 12; local_10e++) {
            if (*(int *)((char *)D_00CF0B04 + local_10e * 16 + 560)) {
                local_Cg[0] = *(s16 *)((char *)D_00CF0B04 + local_10e * 16 + 548);
                local_Cg[1] = *(s16 *)((char *)D_00CF0B04 + local_10e * 16 + 552);
                local_8g = *(s16 *)((char *)D_00CF0B04 + local_10e * 16 + 556);
                func_00662B3D((P_009E5084 *)(int)local_Cg, (S_00662B3D_C *)(int)local_Cg, (int *)(int)&local_4i, (int *)(int)&local_18);
                local_14g = D_00D76618 >> 2 & 3;
                D_00D76620[local_14g].f00 = (int)D_00CF0B40;
                D_00D76620[0].f00 = (int)D_00CF0B40;
                D_00D76620[local_14g].f04 = (float)(local_Cg[0] * D_00CF08A0 - D_00CF08A0 * 7 + D_00CF0C18 * D_00CF08A0 + D_00CF08AC);
                D_00D76620[0].f04 = D_00D76620[local_14g].f04;
                D_00D76620[local_14g].f08 = (float)(local_Cg[1] * D_00CF08A0 - D_00CF08A0 * 8 + D_00CF0C1C * D_00CF08A0 + D_00CF08B0 - D_00CF08A0 * 4);
                D_00D76620[0].f08 = D_00D76620[local_14g].f08;
                D_00D76620[local_14g].f0C = *(int *)((char *)D_00D76620 + local_14g * 76 + 4);
                D_00D76620[0].f0C = D_00D76620[local_14g].f0C;
                D_00D76620[local_14g].f10 = D_00D76620[local_14g].f08 + D_00CF08C4;
                D_00D76620[0].f10 = D_00D76620[local_14g].f10;
                D_00D76620[local_14g].f14 = D_00D76620[local_14g].f04 + D_00CF08C4;
                D_00D76620[0].f14 = D_00D76620[local_14g].f14;
                D_00D76620[local_14g].f18 = *(int *)((char *)D_00D76620 + local_14g * 76 + 8);
                D_00D76620[0].f18 = D_00D76620[local_14g].f18;
                D_00D76620[local_14g].f1C = *(int *)((char *)D_00D76620 + local_14g * 76 + 20);
                D_00D76620[0].f1C = D_00D76620[local_14g].f1C;
                D_00D76620[local_14g].f20 = *(int *)((char *)D_00D76620 + local_14g * 76 + 16);
                D_00D76620[0].f20 = D_00D76620[local_14g].f20;
                D_00D76620[local_14g].f48 = 9;
                if (*(int *)((char *)D_00CF0B04 + local_10e * 16 + 560) == 2) {
                    D_00D76620[0].f48 = 4;
                    D_00D76620[local_14g].f48 = 4;
                }
                func_00639F5F((S_00639F5F_8 *)(local_14g * 76 + (int)&D_00D76620[0].f00));
                D_00CF0B44 = 1;
            }
        }
        func_00661F07();
        func_00661436(D_00CF08A4, D_00CF08A8);
        D_00D76618++;
    }
}
