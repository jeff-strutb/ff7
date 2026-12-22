#include "game.h"

/* A colour, blue first in memory. */
struct Colour {
    u8 blue;
    u8 green;
    u8 red;
    u8 alpha;
};

/* @draft 0x00697B70 ff7 func_00697B70 */
void func_00697B70(S_00698728_mCC *arg0)
{
    if (arg0 && arg0->f7C) {
        func_00699831(arg0->f7C);
        func_00699831((S_00698356_m4 *)((int)arg0->f7C + 4));
        func_00699831((S_00698356_m4 *)((int)arg0->f7C + 8));
        func_00699831((S_00698356_m4 *)((int)arg0->f7C + 12));
        func_00699831((S_00698356_m4 *)((int)arg0->f7C + 16));
        func_00699831((S_00698356_m4 *)((int)arg0->f7C + 20));
        func_00699831((S_00698356_m4 *)((int)arg0->f7C + 24));
        func_00699831((S_00698356_m4 *)((int)arg0->f7C + 28));
        func_00699831((S_00698356_m4 *)((int)arg0->f7C + 32));
        func_0065F610((int)arg0->f7C, "C:\\lib\\src\\polygon\\polygon.cpp", 31);
        arg0->f7C = 0;
    }
}

/* @draft 0x00697C4B ff7 func_00697C4B */
void func_00697C4B(int arg0, S_00698728_mCC *arg1)
{
    if (arg1) {
        if (arg1->f40) {
            func_0065F610((int)arg1->f40, "C:\\lib\\src\\polygon\\polygon.cpp", 43);
            arg1->f40 = 0;
        }
        if (arg1->f44) {
            func_0065F610((int)arg1->f44, "C:\\lib\\src\\polygon\\polygon.cpp", 48);
            arg1->f44 = 0;
        }
        if (arg1->f48) {
            func_0065F610((int)arg1->f48, "C:\\lib\\src\\polygon\\polygon.cpp", 53);
            arg1->f48 = 0;
        }
        if (arg1->f4C) {
            func_0065F610((int)arg1->f4C, "C:\\lib\\src\\polygon\\polygon.cpp", 58);
            arg1->f4C = 0;
        }
        if (arg1->f50) {
            func_0065F610((int)arg1->f50, "C:\\lib\\src\\polygon\\polygon.cpp", 63);
            arg1->f50 = 0;
        }
        if (arg1->f54) {
            func_0065F610((int)arg1->f54, "C:\\lib\\src\\polygon\\polygon.cpp", 68);
            arg1->f54 = 0;
        }
        if (arg1->f58) {
            func_0065F610((int)arg1->f58, "C:\\lib\\src\\polygon\\polygon.cpp", 74);
            arg1->f58 = 0;
        }
        if (arg1->f5C) {
            func_0065F610((int)arg1->f5C, "C:\\lib\\src\\polygon\\polygon.cpp", 80);
            arg1->f5C = 0;
        }
        if (arg1->f68) {
            func_0065F610((int)arg1->f68, "C:\\lib\\src\\polygon\\polygon.cpp", 85);
            arg1->f68 = 0;
        }
        if (arg1->f6C) {
            func_0065F610((int)arg1->f6C, "C:\\lib\\src\\polygon\\polygon.cpp", 90);
            arg1->f6C = 0;
        }
        if (arg1->f60) {
            func_0065F610((int)arg1->f60, "C:\\lib\\src\\polygon\\polygon.cpp", 96);
            arg1->f60 = 0;
        }
        if (arg1->f64) {
            free((int)arg1->f64);
            arg1->f64 = 0;
        }
        if (arg1->f70) {
            func_0065F610((int)arg1->f70, "C:\\lib\\src\\polygon\\polygon.cpp", 106);
            arg1->f70 = 0;
        }
        if (arg1->f74) {
            func_0065F610((int)arg1->f74, "C:\\lib\\src\\polygon\\polygon.cpp", 112);
            arg1->f74 = 0;
        }
        if (arg0) {
            func_00697B70(arg1);
            func_0065F610((int)arg1, "C:\\lib\\src\\polygon\\polygon.cpp", 120);
        }
    }
}

/* @draft 0x00697EB6 ff7 func_00697EB6 */
void func_00697EB6(S_00698728_mCC *arg0)
{
    func_00697C4B(1, arg0);
}

/* @draft 0x00697EC9 ff7 func_00697EC9 */
S_00698728_mCC *func_00697EC9(int arg0, int arg1)
{
    S_00698728_mCC *local_4i;

    local_4i = (S_00698728_mCC *)func_0065FA29(1, 128, "C:\\lib\\src\\polygon\\polygon.cpp", 154);
    if (local_4i) {
        local_4i->f00 = 1;
        local_4i->f04 = 1;
        local_4i->f08 = arg1;
        local_4i->f3C = 1;
        local_4i->f78 = 0;
        if (arg0) {
            func_00697F38(local_4i);
        }
    }
    return local_4i;
}

/* @draft 0x00697F38 ff7 func_00697F38 */
void func_00697F38(S_00698728_mCC *arg0)
{
    if (arg0) {
        arg0->f7C = (S_00698356_m4 *)func_0065FA29(1, 36, "C:\\lib\\src\\polygon\\polygon.cpp", 134);
        if (arg0->f7C) {
            arg0->f7C->f00 = func_006997B0((S_00428FFC_mC *)(int)func_00699AB0);
            arg0->f7C->f04 = func_006997B0((S_00428FFC_mC *)(int)func_00699AB0);
            arg0->f7C->f08 = func_006997B0((S_00428FFC_mC *)(int)func_00699AB0);
            arg0->f7C->f0C = func_006997B0((S_00428FFC_mC *)(int)func_00699AB0);
            arg0->f7C->f10 = func_006997B0(0);
            arg0->f7C->f14 = func_006997B0((S_00428FFC_mC *)(int)func_00699AB0);
            arg0->f7C->f18 = func_006997B0((S_00428FFC_mC *)(int)func_00699AB0);
            arg0->f7C->f1C = func_006997B0((S_00428FFC_mC *)(int)func_00699AB0);
            arg0->f7C->f20 = func_006997B0(0);
        }
    }
}

/* @draft 0x0069802F ff7 func_0069802F */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
S_005F42BB_m4 *func_0069802F(int arg0, int arg1, char *arg2, int arg3)
{
    S_005F42BB_m4 *local_4i;

    local_4i = func_0065F871(arg0, arg2, arg3);
    if (local_4i) {
        memcpy((char *)local_4i, (char *)arg1, arg0);
    }
    return local_4i;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00698072 ff7 func_00698072 */
void func_00698072(int arg0, int *arg1, S_0066FFB0_m60 *arg2, int arg3, S_0066FFB0_m8C *arg4, S_00698728_mCC *arg5)
{
    S_005F42BB_m4 *local_14i;
    S_005F42BB_m4 *local_10d;
    S_005F42BB_m4 *local_Cf;
    S_00698356_m4 *local_8f;
    int local_4i;

    if (arg5 && arg5->f7C) {
        local_8f = arg5->f7C;
        if (arg4) {
            local_Cf = func_0069802F(12, (int)arg4, "C:\\lib\\src\\polygon\\polygon.cpp", 202);
            func_006998CF((int)local_Cf, local_8f->f00);
        }
        if (arg3) {
            local_10d = func_0069802F(12, arg3, "C:\\lib\\src\\polygon\\polygon.cpp", 206);
            func_006998CF((int)local_10d, local_8f->f04);
        }
        if (arg2) {
            local_14i = func_0069802F(8, (int)arg2, "C:\\lib\\src\\polygon\\polygon.cpp", 210);
            func_006998CF((int)local_14i, local_8f->f0C);
        }
        if (arg1) {
            local_4i = *arg1;
            func_006998CF(local_4i, local_8f->f10);
        }
        if (arg5->f3C) {
            local_4i = arg0;
            func_006998CF(local_4i, local_8f->f20);
        }
    }
}

/* @draft 0x0069817A ff7 func_0069817A */
void func_0069817A(int arg0, S_00698728_mCC *arg1)
{
    S_005F42BB_m4 *local_8a;
    S_00698356_m4 *local_4i;

    if (arg1) {
        local_4i = arg1->f7C;
        if (local_4i && arg0) {
            local_8a = func_0069802F(24, arg0, "C:\\lib\\src\\polygon\\polygon.cpp", 235);
            func_006998CF((int)local_8a, local_4i->f14);
        }
    }
}

/* @draft 0x006981CD ff7 func_006981CD */
void func_006981CD(int arg0, int arg1, S_006981CD_10 *arg2)
{
    S_005F42BB_m4 *local_Cb;
    S_005F42BB_m4 *local_8;
    S_006981CD_m4 *local_4i;

    if (arg2) {
        local_4i = arg2->f7C;
        if (local_4i && arg1) {
            if (arg0) {
                local_8 = func_0069802F(12, arg0, "C:\\lib\\src\\polygon\\polygon.cpp", 251);
                func_006998CF((int)local_8, local_4i->f08);
            }
            local_Cb = func_0069802F(24, arg1, "C:\\lib\\src\\polygon\\polygon.cpp", 254);
            func_006998CF((int)local_Cb, local_4i->f14);
        }
    }
}

/* @draft 0x00698254 ff7 func_00698254 */
void func_00698254(S_005F42BB_m4 *arg0, S_00698728_mCC *arg1)
{
    S_005F42BB_m4 *local_8a;
    S_00698356_m4 *local_4i;

    if (arg1 && arg1->f7C) {
        local_4i = arg1->f7C;
        if (arg0) {
            local_8a = func_0069802F(12, (int)arg0, "C:\\lib\\src\\polygon\\polygon.cpp", 268);
            func_006998CF((int)local_8a, local_4i->f04);
        }
    }
}

/* @draft 0x006982AA ff7 func_006982AA */
void func_006982AA(S_00428FFC_mC *arg0, S_00698728_mCC *arg1)
{
    S_005F42BB_m4 *local_8a;
    S_00698356_m4 *local_4i;

    if (arg1 && (arg1->f7C && arg0)) {
        local_4i = arg1->f7C;
        local_8a = func_0069802F(100, (int)arg0, "C:\\lib\\src\\polygon\\polygon.cpp", 281);
        func_006998CF((int)local_8a, local_4i->f18);
    }
}

/* @draft 0x00698300 ff7 func_00698300 */
void func_00698300(int arg0, S_00698728_mCC *arg1)
{
    S_005F42BB_m4 *local_8a;
    S_00698356_m4 *local_4i;

    if (arg1 && (arg1->f7C && arg0)) {
        local_4i = arg1->f7C;
        local_8a = func_0069802F(56, arg0, "C:\\lib\\src\\polygon\\polygon.cpp", 293);
        func_006998CF((int)local_8a, local_4i->f1C);
    }
}

/* @draft 0x00698356 ff7 func_00698356 */
void func_00698356(S_00698728_mCC *arg0)
{
    S_00698356_m4 *local_4i;

    if (arg0 && arg0->f7C) {
        func_00697C4B(0, arg0);
        local_4i = arg0->f7C;
        arg0->f0C = func_0069984D(local_4i->f00);
        arg0->f10 = func_0069984D(local_4i->f04);
        arg0->f14 = func_0069984D(local_4i->f08);
        arg0->f18 = func_0069984D(local_4i->f0C);
        arg0->f1C = func_0069984D(local_4i->f10);
        arg0->f24 = func_0069984D(local_4i->f14);
        arg0->f28 = 0;
        arg0->f2C = 0;
        arg0->f30 = func_0069984D(local_4i->f18);
        arg0->f34 = func_0069984D(local_4i->f1C);
        arg0->f38 = 0;
        arg0->f40 = func_00699ACB(1, 12, local_4i->f00);
        arg0->f44 = func_00699ACB(1, 12, local_4i->f04);
        arg0->f48 = func_00699ACB(1, 12, local_4i->f08);
        arg0->f4C = func_00699ACB(1, 8, local_4i->f0C);
        arg0->f50 = func_00699ACB(0, 4, local_4i->f10);
        arg0->f5C = func_00699ACB(1, 24, local_4i->f14);
        arg0->f68 = func_00699ACB(1, 100, local_4i->f18);
        arg0->f6C = func_00699ACB(1, 56, local_4i->f1C);
        if (arg0->f3C) {
            arg0->f74 = func_00699ACB(0, 4, local_4i->f20);
        }
    }
}

/* @draft 0x0069853A ff7 func_0069853A */
void func_0069853A(int arg0)
{
}

/* WHAT IT DOES: Gives each triangle of a model the average colour of its three corners.
 * HOW: Hand-written assembly in the original where the sums are turned into bytes (fistp). For
 * each triangle the red, green, blue and alpha of its corners are added, multiplied by a third
 * and rounded. The sums can never lie halfway between two numbers, so adding a half and
 * cutting off gives the same.
 * Entry: the model.
 * Exit: the model has a new table with one colour for each triangle. Nothing is done if there
 * is no memory. */
/* @draft 0x0069853F ff7 func_0069853F */
void func_0069853F(int arg0)
{
    S_00698728_mCC *poly;
    S_00698DCD_m58 *group;
    u16 *triangle;
    Colour source;
    Colour average;
    float blue;
    float green;
    float red;
    float alpha;
    int group_index;
    int corner;
    int vertex;
    int i;

    poly = (S_00698728_mCC *)arg0;
    if (!poly) {
        return;
    }
    poly->f54 = (S_005F42BB_m4 *)func_0065FA29(poly->f24, 4, "C:\\lib\\src\\polygon\\polygon.cpp", 0x162);
    if (!poly->f54) {
        return;
    }
    group = (S_00698DCD_m58 *)poly->f6C;
    for (group_index = 0; group_index < poly->f34; group_index++) {
        triangle = (u16 *)((int)poly->f5C + *(int *)((char *)group + 4) * 24);
        for (i = 0; i < group->f08; i++) {
            red = 0.0f;
            green = 0.0f;
            blue = 0.0f;
            alpha = 0.0f;
            for (corner = 0; corner < 3; corner++) {
                vertex = triangle[corner + 1];
                source = ((Colour *)poly->f50)[group->f0C + vertex];
                red += source.red;
                green += source.green;
                blue += source.blue;
                alpha += source.alpha;
            }
            red *= 0.33333334f;
            green *= 0.33333334f;
            blue *= 0.33333334f;
            alpha *= 0.33333334f;
            average.red = (u8)(int)(red + 0.5f);
            average.green = (u8)(int)(green + 0.5f);
            average.blue = (u8)(int)(blue + 0.5f);
            average.alpha = (u8)(int)(alpha + 0.5f);
            ((Colour *)poly->f54)[*(int *)((char *)group + 4) + i] = average;
            triangle += 12;
        }
        *(int *)&group += 56;
    }
}

/* @draft 0x00698728 ff7 func_00698728 */
S_00428FFC_mC *func_00698728(S_0067D642_8 *arg0, int arg1, S_00428FFC_mC *arg2)
{
    S_00428FFC_mC *local_D4p;
    int local_D0;
    S_00698728_mCC *local_CCl;
    int local_C8d[50];

    local_D0 = 1;
    local_CCl = func_00697EC9(0, 0);
    if (local_CCl) {
        local_D4p = func_0067D642(arg0, arg2);
        if (local_D4p) {
            if (func_0067DB71(128, (int)local_CCl, (S_0067DB71_10 *)local_D4p)) {
                local_CCl->f40 = 0;
                local_CCl->f44 = 0;
                local_CCl->f48 = 0;
                local_CCl->f4C = 0;
                local_CCl->f50 = 0;
                local_CCl->f54 = 0;
                local_CCl->f58 = 0;
                local_CCl->f5C = 0;
                local_CCl->f60 = 0;
                local_CCl->f64 = 0;
                local_CCl->f68 = 0;
                local_CCl->f6C = 0;
                local_CCl->f7C = 0;
                local_CCl->f70 = 0;
                local_CCl->f74 = 0;
                if (local_CCl->f00 == 1) {
                    local_CCl->f40 = func_0067DD90(12, local_CCl->f0C, (S_0067DB71_10 *)local_D4p);
                    local_CCl->f44 = func_0067DD90(12, local_CCl->f10, (S_0067DB71_10 *)local_D4p);
                    local_CCl->f48 = func_0067DD90(12, local_CCl->f14, (S_0067DB71_10 *)local_D4p);
                    local_CCl->f4C = func_0067DD90(8, local_CCl->f18, (S_0067DB71_10 *)local_D4p);
                    local_CCl->f50 = func_0067DD90(4, local_CCl->f1C, (S_0067DB71_10 *)local_D4p);
                    local_CCl->f54 = func_0067DD90(4, local_CCl->f24, (S_0067DB71_10 *)local_D4p);
                    local_CCl->f58 = func_0067DD90(4, local_CCl->f20, (S_0067DB71_10 *)local_D4p);
                    local_CCl->f5C = func_0067DD90(24, local_CCl->f24, (S_0067DB71_10 *)local_D4p);
                    local_CCl->f60 = func_0067DD90(24, local_CCl->f28, (S_0067DB71_10 *)local_D4p);
                    local_CCl->f64 = func_0067DD90(3, local_CCl->f2C, (S_0067DB71_10 *)local_D4p);
                    local_CCl->f68 = func_0067DD90(100, local_CCl->f30, (S_0067DB71_10 *)local_D4p);
                    local_CCl->f6C = func_0067DD90(56, local_CCl->f34, (S_0067DB71_10 *)local_D4p);
                    local_CCl->f70 = func_0067DD90(28, local_CCl->f38, (S_0067DB71_10 *)local_D4p);
                    if (local_CCl->f3C) {
                        local_CCl->f74 = func_0067DD90(4, local_CCl->f0C, (S_0067DB71_10 *)local_D4p);
                    }
                    if (arg1) {
                        func_00697F38(local_CCl);
                        func_0069853A((int)local_CCl);
                    }
                    local_D0 = 0;
                } else {
                    sprintf((int)local_C8d, (int)"ERROR: INVALID VERSION IN POLYGON FILE %s \n", (int)arg2);
                    func_006648F0((char *)(int)local_C8d);
                }
            }
            func_0067D601(local_D4p);
        }
    }
    if (local_D0) {
        func_00697EB6(local_CCl);
        local_CCl = 0;
    }
    return (S_00428FFC_mC *)local_CCl;
}

/* @draft 0x00698B08 ff7 func_00698B08 */
void func_00698B08(int arg0, S_00428FFC_mC *arg1, S_00698728_mCC *arg2)
{
    S_00428FFC_mC *local_4i;

    if (arg2) {
        if (arg0) {
        } else {
            func_00698DCD(arg2);
        }
        local_4i = func_0067DB47(3, arg1);
        if (local_4i) {
            if (func_0067DC95(128, (int)arg2, (S_0067DC95_10 *)local_4i)) {
                func_0067DC95(arg2->f0C * 12, (int)arg2->f40, (S_0067DC95_10 *)local_4i);
                func_0067DC95(arg2->f10 * 12, (int)arg2->f44, (S_0067DC95_10 *)local_4i);
                func_0067DC95(arg2->f14 * 12, (int)arg2->f48, (S_0067DC95_10 *)local_4i);
                func_0067DC95(arg2->f18 * 8, (int)arg2->f4C, (S_0067DC95_10 *)local_4i);
                func_0067DC95(arg2->f1C * 4, (int)arg2->f50, (S_0067DC95_10 *)local_4i);
                func_0067DC95(arg2->f24 * 4, (int)arg2->f54, (S_0067DC95_10 *)local_4i);
                func_0067DC95(arg2->f20 * 4, (int)arg2->f58, (S_0067DC95_10 *)local_4i);
                func_0067DC95(arg2->f24 * 24, (int)arg2->f5C, (S_0067DC95_10 *)local_4i);
                func_0067DC95(arg2->f28 * 24, (int)arg2->f60, (S_0067DC95_10 *)local_4i);
                func_0067DC95(arg2->f2C * 3, (int)arg2->f64, (S_0067DC95_10 *)local_4i);
                func_0067DC95(arg2->f30 * 100, (int)arg2->f68, (S_0067DC95_10 *)local_4i);
                func_0067DC95(arg2->f34 * 56, (int)arg2->f6C, (S_0067DC95_10 *)local_4i);
                func_0067DC95(arg2->f38 * 28, (int)arg2->f70, (S_0067DC95_10 *)local_4i);
                if (arg2->f3C) {
                    func_0067DC95(arg2->f0C * 4, (int)arg2->f74, (S_0067DC95_10 *)local_4i);
                }
            }
            func_0067D601(local_4i);
        }
    }
}

/* @draft 0x00698D11 ff7 func_00698D11 */
void func_00698D11(S_00428FFC_mC *arg0, S_00698728_mCC *arg1)
{
    func_00698B08(0, arg0, arg1);
}

/* @draft 0x00698D28 ff7 func_00698D28 */
int func_00698D28(S_00698D28_8 *arg0, S_00698D28_C *arg1)
{
    int local_4i;

    local_4i = 0;
    if (arg0 && (arg1 && (arg0->f00 == arg1->f00 && arg0->f04 == arg1->f04))) {
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x00698D71 ff7 func_00698D71 */
int func_00698D71(S_00698D71_8 *arg0, S_00698D71_C *arg1, int *arg2, int *arg3)
{
    int local_4i;

    local_4i = 0;
    if (arg0->f00 == arg1->f00 && (arg0->f04 == arg1->f04 && (arg0->f08 == arg1->f08 && *arg2 == *arg3))) {
        local_4i = 1;
    }
    return local_4i;
}

/* WHAT IT DOES: Joins the equal vertices of a model.
 * HOW: Allocates six tables. In each group every vertex is compared with the ones before it,
 * by position, colour and, if the group has them, texture coordinates. The triangles are
 * pointed at the first of the equal ones, the rest are closed up, and all counts and start
 * numbers are corrected. The messages with the number of matches are switched off.
 * Entry: the model.
 * Exit: the model holds each vertex of a group once. The tables are freed. */
/* @implements 0x00698DCD ff7 func_00698DCD */
void func_00698DCD(S_00698728_mCC *arg0)
{
    int local_210m;
    int local_20Cp;
    u16 *local_208n;
    int local_204n;
    int local_200k[50];
    int local_138k[50];
    S_00698D28_C *local_70h;
    S_00698D28_8 *local_6Ck;
    S_00698D71_8 *local_68e;
    int *local_64e;
    S_00698D71_C *local_60f;
    int *local_5Ci;
    S_00698DCD_m58 *local_58c;
    int local_54c;
    int local_50d;
    int local_4Cg;
    int *local_48d;
    int local_44a;
    int local_40b;
    int local_3Cf;
    int local_38b;
    int local_34p;
    int local_30p;
    int local_2Cd;
    int *local_28a;
    int local_24n;
    int local_20n;
    int *local_1C;
    int local_18o;
    u16 *local_14;
    int *local_10l;
    int *local_Cl;
    int local_8i;
    int *local_4i;

    if (arg0) {
        local_1C = (int *)func_0065FA29(arg0->f0C, 4, "C:\\lib\\src\\polygon\\polygon.cpp", 670);
        local_4i = (int *)func_0065FA29(arg0->f0C, 4, "C:\\lib\\src\\polygon\\polygon.cpp", 671);
        local_10l = (int *)func_0065FA29(arg0->f0C, 4, "C:\\lib\\src\\polygon\\polygon.cpp", 672);
        local_Cl = (int *)func_0065FA29(arg0->f0C, 4, "C:\\lib\\src\\polygon\\polygon.cpp", 673);
        local_28a = (int *)func_0065FA29(arg0->f0C, 4, "C:\\lib\\src\\polygon\\polygon.cpp", 674);
        local_48d = (int *)func_0065FA29(arg0->f0C, 4, "C:\\lib\\src\\polygon\\polygon.cpp", 675);
        if (local_1C && (local_4i && (local_10l && local_Cl))) {
            local_58c = (S_00698DCD_m58 *)arg0->f6C;
            for (local_3Cf = 0; local_3Cf < arg0->f34; local_3Cf++) {
                local_20n = 0;
                local_30p = 0;
                for (local_2Cd = 0; local_2Cd < local_58c->f10; local_2Cd++) {
                    local_1C[(local_58c->f0C + local_2Cd)] = local_2Cd;
                    if (local_58c->f30) {
                        local_Cl[(local_58c->f2C + local_2Cd)] = local_2Cd;
                    }
                    local_68e = (S_00698D71_8 *)((int)arg0->f40 + (local_58c->f0C + local_2Cd) * 12);
                    local_5Ci = (int *)((local_58c->f0C + local_2Cd) * 4 + (int)arg0->f50);
                    for (local_4Cg = 0; local_4Cg < local_2Cd; local_4Cg++) {
                        if (local_2Cd != local_4Cg) {
                            local_60f = (S_00698D71_C *)((int)arg0->f40 + (local_58c->f0C + local_4Cg) * 12);
                            local_64e = (int *)((local_58c->f0C + local_4Cg) * 4 + (int)arg0->f50);
                            if (func_00698D71(local_68e, local_60f, local_5Ci, local_64e)) {
                                if (local_58c->f30) {
                                    local_6Ck = (S_00698D28_8 *)((local_58c->f2C + local_2Cd) * 8 + (int)arg0->f4C);
                                    local_70h = (S_00698D28_C *)((local_58c->f2C + local_4Cg) * 8 + (int)arg0->f4C);
                                    if (func_00698D28(local_6Ck, local_70h)) {
                                        local_1C[(local_58c->f0C + local_2Cd)] = local_4Cg;
                                        local_Cl[(local_58c->f2C + local_2Cd)] = local_4Cg;
                                        local_30p++;
                                        local_20n++;
                                        break;
                                    }
                                } else {
                                    local_1C[(local_58c->f0C + local_2Cd)] = local_4Cg;
                                    local_20n++;
                                    break;
                                }
                            }
                        }
                    }
                }
                if (0) {
                    sprintf((int)local_138k, (int)"MATCHES: %d OUT OF %d \n", local_20n, local_58c->f10);
                    func_006648F0((char *)(int)local_138k);
                }
                if (0) {
                    if (local_58c->f30) {
                        sprintf((int)local_200k, (int)"T MATCHES: %d OUT OF %d \n", local_30p, local_58c->f10);
                        func_006648F0((char *)(int)local_200k);
                    }
                }
                *(int *)&local_58c += 56;
            }
            local_8i = 0;
            local_44a = 0;
            local_58c = (S_00698DCD_m58 *)arg0->f6C;
            for (local_3Cf = 0; local_3Cf < arg0->f34; local_3Cf++) {
                local_14 = (u16 *)((int)arg0->f5C + local_44a * 24);
                for (local_24n = 0; local_24n < local_58c->f08; local_24n++) {
                    for (local_54c = 0; local_54c < 3; local_54c++) {
                        local_204n = local_14[local_54c + 1];
                        local_14[local_54c + 1] = local_1C[(local_8i + local_204n)];
                    }
                    local_14 += 12;
                }
                local_8i += local_58c->f10;
                local_44a += local_58c->f08;
                *(int *)&local_58c += 56;
            }
            local_38b = 0;
            local_8i = 0;
            local_40b = 0;
            local_34p = 0;
            local_58c = (S_00698DCD_m58 *)arg0->f6C;
            for (local_3Cf = 0; local_3Cf < arg0->f34; local_3Cf++) {
                local_18o = 0;
                local_50d = 0;
                for (local_2Cd = 0; local_2Cd < local_58c->f10; local_2Cd++) {
                    if (local_2Cd != local_1C[(local_8i + local_2Cd)]) {
                        local_38b++;
                        local_18o++;
                        if (local_58c->f30) {
                            local_40b++;
                            local_50d++;
                        }
                    } else {
                        *(Block12 *)((char *)arg0->f40 + (local_8i + local_2Cd - local_38b) * 12) = *(Block12 *)((char *)arg0->f40 + (local_8i + local_2Cd) * 12);
                        *(Colour *)((char *)arg0->f50 + (local_8i + local_2Cd - local_38b) * 4) = *(Colour *)((char *)arg0->f50 + (local_8i + local_2Cd) * 4);
                        if (arg0->f3C) {
                            *(int *)((char *)arg0->f74 + (local_8i + local_2Cd - local_38b) * 4) = *(int *)((char *)arg0->f74 + (local_8i + local_2Cd) * 4);
                        }
                        if (local_58c->f30) {
                            *(Block8 *)((char *)arg0->f4C + (local_34p + local_2Cd - local_40b) * 8) = *(Block8 *)((char *)arg0->f4C + (local_34p + local_2Cd) * 8);
                        }
                    }
                    local_10l[(local_8i + local_2Cd)] = local_18o;
                    local_4i[(local_8i + local_2Cd)] = local_38b;
                    if (local_58c->f30) {
                        local_48d[(local_34p + local_2Cd)] = local_50d;
                        local_28a[(local_34p + local_2Cd)] = local_40b;
                    }
                }
                local_8i += local_58c->f10;
                if (local_58c->f30) {
                    local_34p += local_58c->f10;
                }
                *(int *)&local_58c += 56;
            }
            local_8i = 0;
            local_44a = 0;
            local_58c = (S_00698DCD_m58 *)arg0->f6C;
            for (local_3Cf = 0; local_3Cf < arg0->f34; local_3Cf++) {
                local_208n = (u16 *)((int)arg0->f5C + local_44a * 24);
                for (local_20Cp = 0; local_20Cp < local_58c->f08; local_20Cp++) {
                    for (local_54c = 0; local_54c < 3; local_54c++) {
                        local_208n[local_54c + 1] = local_208n[local_54c + 1] - local_10l[(local_8i + local_208n[local_54c + 1])];
                    }
                    local_208n += 12;
                }
                local_8i += local_58c->f10;
                local_44a += local_58c->f08;
                *(int *)&local_58c += 56;
            }
            local_58c = (S_00698DCD_m58 *)arg0->f6C;
            for (local_3Cf = 0; local_3Cf < arg0->f34; local_3Cf++) {
                local_210m = local_58c->f0C + local_58c->f10 - 1 - local_4i[local_58c->f0C + local_58c->f10 - 1];
                local_58c->f0C -= local_4i[local_58c->f0C];
                local_58c->f10 = local_210m - local_58c->f0C + 1;
                if (local_58c->f30) {
                    local_58c->f2C -= local_28a[local_58c->f2C];
                }
                *(int *)&local_58c += 56;
            }
            arg0->f0C -= local_4i[arg0->f0C - 1];
            arg0->f1C = arg0->f0C;
            if (arg0->f18 > 0) {
                arg0->f18 -= local_28a[arg0->f18 - 1];
            }
        }
        func_0065F610((int)local_1C, "C:\\lib\\src\\polygon\\polygon.cpp", 930);
        func_0065F610((int)local_4i, "C:\\lib\\src\\polygon\\polygon.cpp", 931);
        func_0065F610((int)local_10l, "C:\\lib\\src\\polygon\\polygon.cpp", 932);
        func_0065F610((int)local_Cl, "C:\\lib\\src\\polygon\\polygon.cpp", 933);
        func_0065F610((int)local_28a, "C:\\lib\\src\\polygon\\polygon.cpp", 934);
        func_0065F610((int)local_48d, "C:\\lib\\src\\polygon\\polygon.cpp", 935);
    }
}

/* @draft 0x0069964F ff7 func_0069964F */
void func_0069964F(float arg0, S_00428FFC_mC *arg1)
{
    int local_8a;
    S_0069964F_m4 *local_4i;

    if (arg1) {
        local_4i = (S_0069964F_m4 *)arg1->f40;
        for (local_8a = 0; local_8a < *(int *)((char *)arg1 + 12); local_8a++) {
            local_4i->f00 *= arg0;
            local_4i->f04 *= arg0;
            local_4i->f08 *= arg0;
            local_4i++;
        }
    }
}
