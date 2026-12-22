#include "game.h"

/* @draft 0x0064E730 ff7 func_0064E730 */
int func_0064E730(S_00428FFC_mC *arg0, S_0064EA90_C *arg1)
{
    int local_5F0;
    int local_5ECa[13];
    u8 local_5B8k[4];
    int local_5B4l[16];
    int local_574p[333];
    s16 local_40g[2];
    s16 local_3Cg[2];
    s16 local_38d[2];
    s16 local_34b[2];
    s16 local_30c[4];
    int local_28p[2];
    s16 local_20a[2];
    s16 local_1Ca[2];
    s16 local_18o[2];
    s16 local_14[2];
    s16 local_10m[4];
    int local_8i[2];

    local_5B8k[2] = arg1->f00;
    local_5B8k[1] = arg1->f01;
    local_5B8k[0] = arg1->f02;
    local_20a[0] = arg1->f03 * 16;
    local_1Ca[1] = arg1->f04 * 16;
    local_14[0] = arg1->f05 * 16;
    local_20a[1] = arg1->f06 * 16;
    local_18o[0] = arg1->f07 * 16;
    local_14[1] = arg1->f08 * 16;
    local_1Ca[0] = arg1->f09 * 16;
    local_18o[1] = arg1->f0A * 16;
    local_10m[0] = arg1->f0B * 16;
    *(int *)((char *)local_8i + 2) = 0;
    *(int *)((char *)local_10m + 6) = *(int *)((char *)local_8i + 2);
    *(int *)((char *)local_10m + 2) = *(int *)((char *)local_10m + 6);
    func_006612A9((S_00663133_8 *)(int)local_20a, (S_006612A9_C *)(int)local_574p);
    local_40g[0] = arg1->f0D * 256 & 0xff00 | arg1->f0C & 0xff;
    local_40g[1] = arg1->f0F * 256 & 0xff00 | arg1->f0E & 0xff;
    local_3Cg[0] = arg1->f11 * 256 & 0xff00 | arg1->f10 & 0xff;
    local_3Cg[1] = arg1->f13 * 256 & 0xff00 | arg1->f12 & 0xff;
    local_38d[0] = arg1->f15 * 256 & 0xff00 | arg1->f14 & 0xff;
    local_38d[1] = arg1->f17 * 256 & 0xff00 | arg1->f16 & 0xff;
    local_34b[0] = arg1->f19 * 256 & 0xff00 | arg1->f18 & 0xff;
    local_34b[1] = arg1->f1B * 256 & 0xff00 | arg1->f1A & 0xff;
    local_30c[0] = arg1->f1D * 256 & 0xff00 | arg1->f1C & 0xff;
    *(int *)((char *)local_28p + 2) = 0;
    *(int *)((char *)local_30c + 6) = *(int *)((char *)local_28p + 2);
    *(int *)((char *)local_30c + 2) = *(int *)((char *)local_30c + 6);
    func_006612A9((S_00663133_8 *)(int)local_40g, (S_006612A9_C *)(int)local_5B4l);
    local_5ECa[0] = 1;
    local_5F0 = (int)local_5ECa;
    func_006846B8(local_5F0, (int)func_0064B033, arg0);
    return 1;
}
