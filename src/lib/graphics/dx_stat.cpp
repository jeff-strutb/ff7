#include "game.h"

/* @draft 0x006847A0 ff7 func_006847A0 */
void func_006847A0(S_00684817_18 *arg0)
{
    func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\dx_stat.cpp", 14);
}

/* @draft 0x006847B8 ff7 func_006847B8 */
S_00428FFC_mC *func_006847B8(void)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 252, "C:\\lib\\src\\graphics\\dx_stat.cpp", 21);
    if (local_4i) {
        local_4i->f00 = 1e-45f;
    }
    return local_4i;
}

/* @draft 0x006847EB ff7 func_006847EB */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_006847EB(S_00684817_18 *arg0)
{
    int local_4i;

    if (arg0) {
        local_4i = arg0->f00;
        memset((char *)arg0, 0, 252);
        arg0->f00 = local_4i;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00684817 ff7 func_00684817 */
void func_00684817(int arg0, int arg1, int arg2, int arg3, S_00684817_18 *arg4)
{
    double local_190l;
    double local_188m[1];
    double local_180m[1];
    int local_178j;
    double local_174j;
    double local_16Co[1];
    float local_164k;
    double local_160i;
    double local_158h[1];
    double local_150j[1];
    double local_148g[1];
    double local_140g[1];
    double local_138h[1];
    double local_130h;
    float local_128e;
    double local_124e[1];
    double local_11Cj[1];
    double local_114g[1];
    float local_10Cg;
    float local_108e;
    double local_104e[1];
    double local_FCh[1];
    double local_F4e[1];
    double local_ECi;
    double local_E4f;
    double local_DCf[1];
    double local_D4c[1];
    float local_CCh;
    int local_C8d[50];

    if (arg4 && (arg4->f00 && arg3)) {
        local_F4e[0] = func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 152));
        local_ECi = func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 80));
        local_174j = func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 88));
        local_160i = func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 96));
        local_130h = func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 104));
        local_E4f = func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 112));
        if (arg4->f18 > 0) {
            local_FCh[0] = local_ECi / (float)arg4->f18;
        } else {
            *(int *)local_FCh = 0;
            *(int *)((char *)local_FCh + 4) = 0;
        }
        if (arg4->f1C > 0) {
            local_188m[0] = local_174j / (float)arg4->f1C;
        } else {
            *(int *)local_188m = 0;
            *(int *)((char *)local_188m + 4) = 0;
        }
        if (arg4->f20 > 0) {
            local_180m[0] = local_160i / (float)arg4->f20;
        } else {
            *(int *)local_180m = 0;
            *(int *)((char *)local_180m + 4) = 0;
        }
        if (arg4->f24 > 0) {
            local_104e[0] = local_130h / (float)arg4->f24;
        } else {
            *(int *)local_104e = 0;
            *(int *)((char *)local_104e + 4) = 0;
        }
        if (arg4->f28 > 0) {
            local_124e[0] = local_E4f / (float)arg4->f28;
        } else {
            *(int *)local_124e = 0;
            *(int *)((char *)local_124e + 4) = 0;
        }
        sprintf((int)local_C8d, (int)D_00905968, arg4->f0C, arg4->f04, arg4->f08, arg4->f18, *(int *)local_FCh, *(int *)((char *)local_FCh + 4), arg4->f1C, *(int *)local_188m, *(int *)((char *)local_188m + 4), arg4->f20, *(int *)local_180m, *(int *)((char *)local_180m + 4), arg4->f24, *(int *)local_104e, *(int *)((char *)local_104e + 4), arg4->f28, *(int *)local_124e, *(int *)((char *)local_124e + 4), arg4->f10, arg4->f14);
        ((int (*)(int, int, int, int))arg3)(arg0, arg1, (int)local_C8d, arg2);
        *(int *)local_150j = 0;
        *(int *)((char *)local_150j + 4) = 0;
        if (arg4->f04 > 0) {
            local_150j[0] = func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 128)) / (float)arg4->f04;
        }
        if (arg4->fA4 < 0) {
            *(int *)local_D4c = 0;
            *(int *)((char *)local_D4c + 4) = 0;
        } else {
            local_D4c[0] = func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 160));
        }
        sprintf((int)local_C8d, (int)D_009059C0, func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 120)), func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 128)), func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 136)), *(int *)local_150j, *(int *)((char *)local_150j + 4), func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 144)), *(int *)local_F4e, *(int *)((char *)local_F4e + 4), *(int *)local_D4c, *(int *)((char *)local_D4c + 4), func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 168)));
        ((int (*)(int, int, int, int))arg3)(arg0, arg1 + 20, (int)local_C8d, arg2);
        if (local_F4e[0] > 0.0) {
            local_190l = func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 168));
            sprintf((int)local_C8d, (int)D_00905A04, func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 120)) / local_F4e[0], func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 136)) / local_F4e[0], local_D4c[0] / local_F4e[0], local_190l / local_F4e[0], func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 120)) / (local_F4e[0] - local_190l), func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 136)) / (local_F4e[0] - local_190l), local_D4c[0] / (local_F4e[0] - local_190l), local_ECi / (local_F4e[0] - local_190l), local_174j / (local_F4e[0] - local_190l), local_130h / (local_F4e[0] - local_190l), local_E4f / (local_F4e[0] - local_190l));
            ((int (*)(int, int, int, int))arg3)(arg0, arg1 + 40, (int)local_C8d, arg2);
        }
        local_140g[0] = func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 176));
        if (arg4->f2C > 0) {
            local_148g[0] = local_140g[0] / (float)arg4->f2C;
        } else {
            *(int *)local_148g = 0;
            *(int *)((char *)local_148g + 4) = 0;
        }
        local_138h[0] = func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 184));
        local_11Cj[0] = func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 192));
        if (arg4->f30 > 0) {
            local_DCf[0] = local_138h[0] / (float)arg4->f30;
        } else {
            *(int *)local_DCf = 0;
            *(int *)((char *)local_DCf + 4) = 0;
        }
        if (arg4->f34 > 0) {
            local_114g[0] = local_11Cj[0] / (float)arg4->f34;
        } else {
            *(int *)local_114g = 0;
            *(int *)((char *)local_114g + 4) = 0;
        }
        sprintf((int)local_C8d, (int)"LV %d LVC %.0f LVA %.0f  TSS %03d SSA %.0f SST %.0f TSU %03d SUA %.0f SUT %.0f PC %03d PM %03d     ", arg4->f2C, *(int *)local_140g, *(int *)((char *)local_140g + 4), *(int *)local_148g, *(int *)((char *)local_148g + 4), arg4->f30, *(int *)local_DCf, *(int *)((char *)local_DCf + 4), *(int *)local_138h, *(int *)((char *)local_138h + 4), arg4->f34, *(int *)local_114g, *(int *)((char *)local_114g + 4), *(int *)local_11Cj, *(int *)((char *)local_11Cj + 4), arg4->f38, arg4->f3C);
        ((int (*)(int, int, int, int))arg3)(arg0, arg1 + 60, (int)local_C8d, arg2);
        local_178j = arg4->f40 + arg4->f44 + arg4->f48 + arg4->f4C;
        local_CCh = func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 208));
        local_164k = func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 216));
        local_10Cg = func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 224));
        local_128e = func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 232));
        local_108e = local_CCh + local_164k + local_10Cg + local_128e;
        if (local_108e <= 0.0f) {
            local_108e = 1.0f;
        }
        sprintf((int)local_C8d, (int)D_00905AC4, arg4->f40, arg4->f44, arg4->f48, arg4->f4C, local_178j, arg4->f04 - local_178j, local_108e, func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 244)));
        ((int (*)(int, int, int, int))arg3)(arg0, arg1 + 80, (int)local_C8d, arg2);
        *(int *)local_158h = 0;
        *(int *)((char *)local_158h + 4) = 0;
        if (arg4->fF0 > 0) {
            local_158h[0] = func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 224)) / (float)arg4->fF0;
        }
        *(int *)local_16Co = 0;
        *(int *)((char *)local_16Co + 4) = 0;
        if (arg4->f08 > 0) {
            local_16Co[0] = func_0065FEFD((S_0065FEFD_8 *)((int)arg4 + 208)) / (float)arg4->f08;
        }
        sprintf((int)local_C8d, (int)D_00905B00, local_CCh * 0.001f, *(int *)local_16Co, *(int *)((char *)local_16Co + 4), local_164k * 0.001f, local_10Cg * 0.001f, local_128e * 0.001f, arg4->fF0, *(int *)local_158h, *(int *)((char *)local_158h + 4), local_CCh / local_108e * 100.0f, local_164k / local_108e * 100.0f, local_10Cg / local_108e * 100.0f, local_128e / local_108e * 100.0f);
        ((int (*)(int, int, int, int))arg3)(arg0, arg1 + 100, (int)local_C8d, arg2);
    }
}

/* @draft 0x00685154 ff7 func_00685154 */
void func_00685154(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (local_4i && local_4i->f794) {
        local_4i->f794->f18++;
    }
}

/* @draft 0x00685191 ff7 func_00685191 */
void func_00685191(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (local_4i && local_4i->f794) {
        local_4i->f794->f1C++;
    }
}

/* @draft 0x006851CE ff7 func_006851CE */
void func_006851CE(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (local_4i && local_4i->f794) {
        local_4i->f794->f20++;
    }
}

/* @draft 0x0068520B ff7 func_0068520B */
void func_0068520B(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (local_4i && local_4i->f794) {
        local_4i->f794->f24++;
    }
}

/* @draft 0x00685248 ff7 func_00685248 */
void func_00685248(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (local_4i && local_4i->f794) {
        local_4i->f794->f28++;
    }
}

/* @draft 0x00685285 ff7 func_00685285 */
void func_00685285(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (local_4i && local_4i->f794) {
        local_4i->f794->f10++;
    }
}

/* @draft 0x006852C2 ff7 func_006852C2 */
void func_006852C2(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (local_4i && local_4i->f794) {
        local_4i->f794->f14++;
    }
}

/* @draft 0x006852FF ff7 func_006852FF */
void func_006852FF(int arg0)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (local_4i && local_4i->f794) {
        func_0065FE55(arg0, (int)local_4i->f794 + 80);
    }
}

/* @draft 0x0068533A ff7 func_0068533A */
void func_0068533A(int arg0)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (local_4i && local_4i->f794) {
        func_0065FE55(arg0, (int)local_4i->f794 + 88);
    }
}

/* @draft 0x00685375 ff7 func_00685375 */
void func_00685375(int arg0)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (local_4i && local_4i->f794) {
        func_0065FE55(arg0, (int)local_4i->f794 + 96);
    }
}

/* @draft 0x006853B0 ff7 func_006853B0 */
void func_006853B0(int arg0)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (local_4i && local_4i->f794) {
        func_0065FE55(arg0, (int)local_4i->f794 + 104);
    }
}

/* @draft 0x006853EB ff7 func_006853EB */
void func_006853EB(int arg0)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    if (local_4i && local_4i->f794) {
        func_0065FE55(arg0, (int)local_4i->f794 + 112);
    }
}
