#include "game.h"

/* @draft 0x00666570 ff7 func_00666570 */
void func_00666570(int arg0, S_00666570_C *arg1)
{
    func_0065FBC2(36, (int)arg1);
    arg1->f00 = arg0;
    arg1->f08 = (int)"new_dll_graphics_driver";
}

/* @draft 0x00666595 ff7 func_00666595 */
int func_00666595(S_00666595_8 *arg0, S_0040AA70_m8 *arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = 0;
    if (arg1) {
        arg1->fA60 = arg0->f00;
        *(Block36 *)((char *)arg1 + 0xa68) = *(Block36 *)arg0;
        if (arg0->f00 == 2) {
            local_8 = LoadLibraryA(arg0->f04);
            if (local_8) {
                local_Cb = GetProcAddress(local_8, arg0->f08);
                if (local_Cb) {
                    arg1->fA80 = 1;
                    arg1->fA84 = local_8;
                    arg1->fA88 = local_Cb;
                    local_4i = 1;
                }
            }
        } else {
            local_4i = 1;
        }
    }
    return local_4i;
}

/* @draft 0x00666645 ff7 func_00666645 */
void func_00666645(S_00428FFC_mC *arg0, S_0040AA70_m8 *arg1)
{
    arg1->f930 = arg0;
}

/* @draft 0x00666656 ff7 func_00666656 */
S_00428FFC_mC *func_00666656(S_0040AA70_m8 *arg0)
{
    S_00428FFC_mC *local_4i;

    local_4i = arg0->f930;
    return local_4i;
}

/* @draft 0x0066666D ff7 func_0066666D */
void func_0066666D(int arg0, S_0066666D_C *arg1)
{
    arg1->f934 = arg0;
}

/* @draft 0x0066667E ff7 func_0066667E */
S_0066003E_m8 *func_0066667E(S_0040AA70_m8 *arg0)
{
    return arg0->f934;
}

/* @draft 0x0066668C ff7 func_0066668C */
int func_0066668C(S_0040AA70_m8 *arg0)
{
    int local_4i;

    local_4i = 0;
    if (arg0) {
        local_4i = arg0->f838;
    }
    return local_4i;
}

/* @draft 0x006666B0 ff7 func_006666B0 */
void func_006666B0(int arg0, S_0040AA70_m8 *arg1)
{
    if (arg1) {
        arg1->f838 = arg0;
        arg1->f834 = arg0;
    }
}

/* @draft 0x006666D3 ff7 func_006666D3 */
void func_006666D3(S_0040AA70_m8 *arg0)
{
    if (arg0) {
        arg0->f9F8 = arg0->fA14;
        arg0->f9FC = arg0->fA18;
        arg0->fA00 = arg0->fA1C;
        arg0->fA04 = arg0->fA20;
        arg0->fA08 = arg0->fA24;
    }
}

/* @draft 0x00666738 ff7 func_00666738 */
void func_00666738(S_0040AA70_m8 *arg0)
{
    if (arg0 && arg0->f924) {
        if (arg0->f9FC) {
            ((int (*)(int))arg0->f9FC)((int)arg0);
        }
        func_006666D3(arg0);
        func_0067095E(arg0->f910);
        if (arg0->f9F8) {
            ((int (*)(int))arg0->f9F8)((int)arg0);
        }
        arg0->f924 = 0;
    }
}

/* @draft 0x006667B2 ff7 func_006667B2 */
int func_006667B2(int arg0, S_0040AA70_m8 *arg1)
{
    int local_4i;

    local_4i = 0;
    if (arg0 && (arg1 && !arg1->f924)) {
        *(Block28 *)((char *)arg1 + 0xa0c) = *(Block28 *)arg0;
        arg1->f924 = 1;
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x00666807 ff7 func_00666807 */
void func_00666807(S_00666807_8 *arg0, S_0040AA70_m8 *arg1)
{
    if (arg0 && arg1) {
        arg0->f08 = arg1->f9F8;
        arg0->f0C = arg1->f9FC;
        arg0->f10 = arg1->fA00;
        arg0->f14 = arg1->fA04;
        arg0->f18 = arg1->fA08;
    }
}

/* @draft 0x00666863 ff7 func_00666863 */
void func_00666863(S_0040AA70_m8 *arg0)
{
    if (arg0) {
        func_0068DF39((S_0068DF39_8 *)arg0->f300);
    }
}

/* @draft 0x00666880 ff7 func_00666880 */
void func_00666880(S_0040AA70_m8 *arg0)
{
    if (arg0) {
        func_00670912(arg0->f910);
    }
}

/* @draft 0x0066689D ff7 func_0066689D */
void func_0066689D(S_0040AA70_m8 *arg0)
{
    func_0069E200(arg0->f938);
}

/* @draft 0x006668B4 ff7 func_006668B4 */
void func_006668B4(S_0040AA70_m8 *arg0)
{
    func_00660866(arg0->f938, arg0);
}

/* @draft 0x006668CF ff7 func_006668CF */
void func_006668CF(int arg0, S_0040AA70_m8 *arg1)
{
    if (arg0 >= 0 && arg0 < 5) {
        arg1->f93C = 1;
        arg1->f940 = (S_00680F57_C_940 *)*(int *)((char *)arg1 + arg0 * 4 + 0x820);
    }
}

/* @draft 0x00666903 ff7 func_00666903 */
void func_00666903(S_0040AA70_m8 *arg0)
{
    arg0->f93C = 0;
}

/* @draft 0x00666915 ff7 func_00666915 */
void func_00666915(int arg0, S_00666915_C *arg1)
{
    arg1->f864 = arg0;
}

/* @draft 0x00666926 ff7 func_00666926 */
void func_00666926(int arg0, int arg1, int arg2, int arg3, S_00428FFC_mC *arg4, S_0040AA70_m8 *arg5)
{
    S_00666926_m4 *local_4i;

    if (arg0 >= 0 && arg0 < 2) {
        local_4i = (S_00666926_m4 *)((int)arg5 + arg0 * 20 + 0x868);
        local_4i->f04 = arg1;
        local_4i->f08 = arg2;
        local_4i->f0C = arg3;
        local_4i->f10 = arg4;
    }
}

/* @draft 0x00666971 ff7 func_00666971 */
void func_00666971(S_0040AA70_m8 *arg0)
{
    if (arg0->f930) {
        arg0->f930->f54A60->f00 = 0;
    }
}

/* @draft 0x00666997 ff7 func_00666997 */
int func_00666997(S_0040AA70_m8 *arg0)
{
    int local_4i;

    local_4i = 0;
    if (arg0->f930) {
        local_4i = arg0->f930->f54A60->f00;
    }
    return local_4i;
}
