#include "game.h"

/* @draft 0x005DF060 ff7 func_005DF060 */
void func_005DF060(void)
{
    int local_18;
    int local_14g;
    int local_10e;
    int local_Cg;
    S_005DF060_m8 *local_8g;
    int local_4i;

    local_8g = (S_005DF060_m8 *)(D_0098E4BC->f208 * 104 + (int)&D_0099C78C[0].f00);
    local_4i = D_0098E4BC->f220 & 1;
    if (D_0098E4BC->f214) {
        if (D_0098E4BC->f220 & 4) {
            local_Cg = local_8g->f28;
            local_8g->f28 = func_005C8096(local_Cg, D_0098E4BC->f214, local_8g->f2A, local_4i);
        } else {
            local_Cg = local_8g->f2C;
            local_8g->f2C = func_005C8096(local_Cg, D_0098E4BC->f214, local_8g->f30, local_4i);
            if (!local_8g->f2C && local_Cg) {
                local_8g->f00 |= 1;
                if (D_0098E4BC->f90 & 0x2000) {
                    func_005CABC5();
                }
            }
            if (D_0098E4BC->f208 < 3 && (D_0098E4BC->f00 >= 4 && (!local_4i && (D_0098E4BC->f204->f05 < 4 && !(D_0099A1C0[D_0098E4BC->f208].f29 & 8))))) {
                local_10e = D_0098E4BC->f204->f08;
                local_14g = 256;
                local_18 = (u32)(D_0098E4BC->f214 * 300) / local_8g->f30;
                if (D_0098E4BC->f228 & 0x20) {
                    local_14g *= 2;
                } else if (D_0098E4BC->f228 & 0x10) {
                    local_14g >>= 1;
                }
                local_10e += (u32)(local_18 * local_14g) / D_0098E4BC->f204->f1C;
                if (local_10e > 255) {
                    local_10e = 255;
                }
                D_0098E4BC->f204->f08 = local_10e;
            }
        }
    }
}

/* @draft 0x005DF27B ff7 func_005DF27B */
void func_005DF27B(int arg0, int arg1, int arg2, int arg3)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = D_0098E4BC->f220 & 1 ? 1 : 0;
    if (arg3 & 1) {
        if (arg1 == D_0098E4BC->f208) {
            local_8 = D_0098E4BC->f25C;
            if (local_8 < arg2) {
                arg2 = local_8;
            }
        }
        if (local_4i) {
            arg2 = -arg2;
        }
        D_0099A1C0[arg0].f30 -= arg2;
    }
    if (arg3 & 2) {
        if (arg1 == D_0098E4BC->f208) {
            local_Cb = D_0098E4BC->f258;
            if (local_Cb < arg2) {
                arg2 = local_Cb;
            }
        }
        if (local_4i) {
            arg2 = -arg2;
        }
        D_0099A1C0[arg0].f2C -= arg2;
    }
}

/* @draft 0x005DF35D ff7 func_005DF35D */
void func_005DF35D(void)
{
    int local_8a;
    int local_4i;

    local_4i = D_0098E4BC->f220 & 4 ? 1 : 2;
    local_8a = D_0098E4BC->f6C & 0x20 ? 0 : 3;
    func_005DF27B(D_0098E4BC->fF4, D_0098E4BC->f208, D_0098E4BC->f214, local_4i | local_8a);
}
