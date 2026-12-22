#include "game.h"

/* @draft 0x006F3E60 ff7 func_006F3E60 */
void func_006F3E60(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 96; local_4i++) {
        D_00DB5400[local_4i] = local_4i + 32;
    }
    D_00DB5580 = 196;
    D_00DB5584 = 197;
    D_00DB5588 = 199;
    D_00DB558C = 201;
    D_00DB5590 = 209;
    D_00DB5594 = 214;
    D_00DB5598 = 220;
    D_00DB559C = 225;
    D_00DB55A0 = 224;
    D_00DB55A4 = 226;
    D_00DB55A8 = 228;
    D_00DB55AC = 227;
    D_00DB55B0 = 229;
    D_00DB55B4 = 231;
    D_00DB55B8 = 233;
    D_00DB55BC = 232;
    D_00DB55C0 = 234;
    D_00DB55C4 = 235;
    D_00DB55C8 = 237;
    D_00DB55CC = 236;
    D_00DB55D0 = 238;
    D_00DB55D4 = 239;
    D_00DB55D8 = 241;
    D_00DB55DC = 243;
    D_00DB55E0 = 242;
    D_00DB55E4 = 244;
    D_00DB55E8 = 246;
    D_00DB55EC = 245;
    D_00DB55F0 = 250;
    D_00DB55F4 = 249;
    D_00DB55F8 = 251;
    D_00DB55FC = 252;
    D_00DB5600 = 32;
    D_00DB5604 = 176;
    D_00DB5608 = 162;
    D_00DB560C = 163;
    D_00DB5610 = 32;
    D_00DB5614 = 32;
    D_00DB5618 = 32;
    D_00DB561C = 223;
    D_00DB5620 = 32;
    D_00DB5624 = 32;
    D_00DB5628 = 32;
    D_00DB562C = 180;
    D_00DB5630 = 168;
    D_00DB5634 = 32;
    D_00DB5638 = 198;
    D_00DB563C = 216;
    D_00DB5640 = 32;
    D_00DB5644 = 177;
    D_00DB5648 = 32;
    D_00DB564C = 32;
    D_00DB5650 = 165;
    D_00DB5654 = 181;
    D_00DB5658 = 32;
    D_00DB565C = 32;
    D_00DB5660 = 32;
    D_00DB5664 = 32;
    D_00DB5668 = 32;
    D_00DB566C = 170;
    D_00DB5670 = 186;
    D_00DB5674 = 32;
    D_00DB5678 = 230;
    D_00DB567C = 248;
    D_00DB5680 = 191;
    D_00DB5684 = 161;
    D_00DB5688 = 172;
    D_00DB568C = 32;
    D_00DB5690 = 131;
    D_00DB5694 = 32;
    D_00DB5698 = 32;
    D_00DB569C = 171;
    D_00DB56A0 = 187;
    D_00DB56A4 = 133;
    D_00DB56A8 = 32;
    D_00DB56AC = 192;
    D_00DB56B0 = 195;
    D_00DB56B4 = 213;
    D_00DB56B8 = 140;
    D_00DB56BC = 156;
    D_00DB56C0 = 150;
    D_00DB56C4 = 151;
    D_00DB56C8 = 147;
    D_00DB56CC = 148;
    D_00DB56D0 = 145;
    D_00DB56D4 = 146;
    D_00DB56D8 = 247;
    D_00DB56DC = 32;
    D_00DB56E0 = 255;
    D_00DB56E4 = 159;
    D_00DB56E8 = 32;
    D_00DB56EC = 32;
    D_00DB56F0 = 139;
    D_00DB56F4 = 155;
    D_00DB56F8 = 32;
    D_00DB56FC = 32;
    D_00DB5700 = 32;
    D_00DB5704 = 149;
    D_00DB5708 = 130;
    D_00DB570C = 132;
    D_00DB5710 = 137;
    D_00DB5714 = 197;
    D_00DB5718 = 202;
    D_00DB571C = 193;
    D_00DB5720 = 203;
    D_00DB5724 = 200;
    D_00DB5728 = 205;
    D_00DB572C = 206;
    D_00DB5730 = 207;
    D_00DB5734 = 204;
    D_00DB5738 = 211;
    D_00DB573C = 212;
    D_00DB5740 = 32;
    D_00DB5744 = 210;
    D_00DB5748 = 218;
    D_00DB574C = 219;
    D_00DB5750 = 217;
    D_00DB5754 = 32;
    D_00DB5758 = 136;
    D_00DB575C = 152;
    D_00DB5760 = 32;
    D_00DB5764 = 32;
    D_00DB5768 = 32;
    D_00DB576C = 32;
    D_00DB5770 = 184;
    D_00DB5774 = 32;
    D_00DB5778 = 32;
    D_00DB577C = 32;
    D_00DB5780 = 32;
}

/* @draft 0x006F439C ff7 func_006F439C */
void func_006F439C(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 225; local_4i++) {
        D_00DB5300[D_00DB5400[local_4i]] = local_4i;
    }
    D_00DB5320 = 0;
}

/* @draft 0x006F43DB ff7 func_006F43DB */
void func_006F43DB(void)
{
    func_006F3E60();
    func_006F439C();
}

/* @draft 0x006F43EA ff7 func_006F43EA */
void func_006F43EA(u8 *arg0, s8 *arg1)
{
    while (*arg1) {
        *arg0 = D_00DB5300[*(u8 *)arg1];
        arg0++;
        arg1++;
    }
    *arg0 = 255;
}

/* @draft 0x006F4425 ff7 func_006F4425 */
void func_006F4425(u8 *arg0, s8 *arg1)
{
    func_006F3E60();
    func_006F439C();
    while (*arg1) {
        *arg0 = D_00DB5300[*(u8 *)arg1];
        arg0++;
        arg1++;
    }
    *arg0 = 255;
}
