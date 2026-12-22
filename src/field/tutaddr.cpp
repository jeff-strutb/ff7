#include "game.h"

/* @draft 0x0063A820 ff7 func_0063A820 */
void func_0063A820(int arg0)
{
    int unused_Cj;
    S_00428FFC_mC *local_8;
    int local_4i;

    D_00CF115C = 0;
    if (arg0 == 149) {
        local_8 = func_006750F2("mds7_w.tut", 1);
        if (local_8) {
            local_4i = func_00675A0A(local_8, 1);
            D_00CF115C = func_0065F871(local_4i + 10, "C:\\FF7\\field\\src\\tutaddr.cpp", 59);
            if (!D_00CF115C) {
                return;
            }
            func_00675A5E(local_8, 1, (int)D_00CF115C, local_4i);
            *(u8 *)((char *)D_00CF115C + local_4i) = 0;
        }
    } else if (arg0 == 154) {
        local_8 = func_006750F2("mds7pb.tut", 1);
        if (local_8) {
            local_4i = func_00675A0A(local_8, 1);
            D_00CF115C = func_0065F871(local_4i + 10, "C:\\FF7\\field\\src\\tutaddr.cpp", 98);
            if (!D_00CF115C) {
                return;
            }
            func_00675A5E(local_8, 1, (int)D_00CF115C, local_4i);
            *(u8 *)((char *)D_00CF115C + local_4i) = 0;
        }
    } else if (arg0 == 378) {
        local_8 = func_006750F2("junpb.tut", 1);
        if (local_8) {
            local_4i = func_00675A0A(local_8, 1);
            D_00CF115C = func_0065F871(local_4i + 10, "C:\\FF7\\field\\src\\tutaddr.cpp", 136);
            if (!D_00CF115C) {
                return;
            }
            func_00675A5E(local_8, 1, (int)D_00CF115C, local_4i);
            *(u8 *)((char *)D_00CF115C + local_4i) = 0;
        }
    }
}

/* @draft 0x0063A9B8 ff7 func_0063A9B8 */
void func_0063A9B8(void)
{
    if (D_00CF115C) {
        func_0065F610((int)D_00CF115C, "C:\\FF7\\field\\src\\tutaddr.cpp", 156);
        D_00CF115C = 0;
    }
}

/* @draft 0x0063A9E8 ff7 func_0063A9E8 */
S_006EBCC3_10 *func_0063A9E8(s16 *arg0, int arg1)
{
    s16 local_8a;
    s16 *local_4i;

    local_4i = arg0;
    local_8a = local_4i[arg1];
    return (S_006EBCC3_10 *)((int)arg0 + local_8a);
}
