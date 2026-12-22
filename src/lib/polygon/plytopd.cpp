#include "game.h"

/* A colour, blue first in memory. */
struct Colour {
    u8 blue;
    u8 green;
    u8 red;
    u8 alpha;
};

/* One polygon part of a bone. */
struct BonePiece {
    int f00;
    S_00428FFC_mC *model;
};

/* One bone of a skeleton. */
struct SkeletonBone {
    s8 *name;
    s8 *parent_name;
    int parent;
    float length;
    int piece_count;
    s8 **piece_names;
    BonePiece *pieces;
};

/* A skeleton read from a text file. */
struct Skeleton {
    char _00[8];
    int trace;
    int f0C;
    int bone_count;
    SkeletonBone *bones;
    int root_count;
    S_00428FFC_mC *commands;
    int f20;
};

/* One command for the matrix stack: 1 = push for a bone, 2 = pop. */
struct MatrixCommand {
    s16 kind;
    s16 bone;
};

extern char *D_00906860[16];
extern char D_009068A0[];
extern char D_009068B0[];
extern char D_00DA4270[];

/* @draft 0x0068E940 ff7 func_0068E940 */
int func_0068E940(int arg0)
{
    int local_8a;
    int local_4i;

    local_4i = 0;
    local_8a = func_00685430(arg0);
    if (local_8a == 1) {
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x0068E970 ff7 func_0068E970 */
int func_0068E970(int arg0)
{
    u32 local_Cb;
    int local_8;
    int local_4i;

    local_4i = 1;
    if (arg0 > 0) {
        local_Cb = -0x80000000;
        for (local_8 = 0; local_8 < 32; local_8++) {
            if (arg0 & local_Cb) {
                local_4i = local_Cb * 2;
                break;
            }
            local_Cb >>= 1;
        }
    }
    return local_4i;
}

/* @draft 0x0068E9C7 ff7 func_0068E9C7 */
void func_0068E9C7(int arg0, s8 *arg1)
{
    int local_8a;
    s8 local_4i;

    local_4i = 35;
    local_8a = 0;
    while (local_8a < arg0) {
        if (arg1[local_8a] == local_4i) {
            while (local_8a < arg0) {
                if (isspace(arg1[local_8a])) {
                    if (arg1[local_8a] == 13 || (arg1[local_8a] == 10 || arg1[local_8a] == 10)) {
                        break;
                    }
                    local_8a++;
                } else {
                    arg1[local_8a] = 0;
                    local_8a++;
                }
            }
        } else {
            local_8a++;
        }
    }
}

/* @draft 0x0068EA72 ff7 func_0068EA72 */
int func_0068EA72(S_0068EA72_8 *arg0, int arg1, int *arg2)
{
    s8 *local_4i;

    local_4i = (s8 *)arg2[arg1];
    arg0->f02 = (int)func_006AC61C(local_4i);
    arg1++;
    local_4i = (s8 *)arg2[arg1];
    arg0->f01 = (int)func_006AC61C(local_4i);
    arg1++;
    local_4i = (s8 *)arg2[arg1];
    arg0->f00 = (int)func_006AC61C(local_4i);
    arg1++;
    local_4i = (s8 *)arg2[arg1];
    arg0->f03 = 255;
    return arg1;
}

/* @draft 0x0068EB04 ff7 func_0068EB04 */
int func_0068EB04(S_0068EB04_8 *arg0, int arg1, int *arg2)
{
    s8 *local_4i;

    local_4i = (s8 *)arg2[arg1];
    arg0->f00 = atof((int)local_4i) / 256.0;
    arg1++;
    local_4i = (s8 *)arg2[arg1];
    arg0->f04 = atof((int)local_4i) / 256.0;
    arg1++;
    return arg1;
}

/* @draft 0x0068EB68 ff7 func_0068EB68 */
int func_0068EB68(int arg0, S_0068EB68_C *arg1, int arg2, int *arg3, int arg4, int arg5, int arg6, int arg7)
{
    int local_E0o;
    s8 *local_DCp;
    float local_D8k;
    float local_D4j;
    int local_D0i;
    int local_CCj[50];
    int local_4i;

    local_E0o = 0;
    local_DCp = (s8 *)arg3[arg2];
    local_4i = atoi((int)local_DCp);
    if (local_4i >= 0) {
        if (!local_4i) {
            local_4i = 1;
        }
        if (local_4i == 255) {
            local_4i = 254;
        }
    }
    local_D4j = (float)local_4i;
    if ((float)arg4 > local_D4j && local_E0o) {
        sprintf((int)local_CCj, (int)D_009068B8, arg4, local_D4j);
        func_006648F0((char *)(int)local_CCj);
    }
    arg1->f00 = local_D4j / (float)arg6;
    arg2++;
    local_DCp = (s8 *)arg3[arg2];
    local_D0i = atoi((int)local_DCp);
    if (local_D0i >= 0) {
        if (!local_D0i) {
            local_D0i = 1;
        }
        if (local_D0i == 255) {
            local_D0i = 254;
        }
    }
    local_D8k = (float)local_D0i;
    if ((float)arg5 > local_D8k && local_E0o) {
        sprintf((int)local_CCj, (int)D_009068D0, arg5, local_D8k);
        func_006648F0((char *)(int)local_CCj);
    }
    arg1->f04 = local_D8k / (float)arg7;
    arg2++;
    return arg2;
}

/* WHAT IT DOES: Adds one triangle of a polygon file's face to the model being built.
 * HOW: A table gives the three corners of the triangle. The kind of face says whether the
 * triangle has one colour or one for each corner, and whether it has texture coordinates. Each
 * corner's position, colour and coordinates are added as a vertex, then the triangle itself
 * with three more indices of the face.
 * Entry: number of the triangle, number of the corner set, the positions, one value that is
 * not used, the colours and coordinates, the indices of the face, the model.
 * Exit: three vertices and one triangle are added to the model. */
/* @implements 0x0068ECF8 ff7 func_0068ECF8 */
void func_0068ECF8(int arg0, int arg1, S_005F42BB_m4 *arg2, int arg3, int *arg4, S_0068ECF8_1C *arg5, S_00698728_mCC *arg6)
{
    int local_50j;
    int local_4Cj;
    int local_48h;
    int local_44f;
    S_0066FFB0_m8C *local_40;
    int local_3Ch;
    int local_38b[2];
    int *local_30p;
    S_0068ECF8_m2C *local_2Cd;
    S_0066FFB0_m60 *local_28o;
    int local_24l[3];
    int local_18m[6];

    local_40 = (S_0066FFB0_m8C *)(int)local_24l;
    local_50j = 0;
    for (local_4Cj = 0; local_4Cj < 3; local_4Cj++) {
        local_28o = 0;
        local_30p = 0;
        switch ((u32)*arg4) {
        case 0:
            local_30p = (int *)(int)&local_48h;
            *(Colour *)local_30p = *(Colour *)&arg4[D_00906848[arg1].f00 + 5];
            break;
        case 1:
            local_30p = (int *)(int)&local_48h;
            *(Colour *)local_30p = *(Colour *)&arg4[*(int *)((char *)D_00906848 + arg1 * 12 + local_4Cj * 4) + 5];
            break;
        case 2:
            local_30p = (int *)(int)&local_48h;
            *local_30p = -1;
            local_28o = (S_0066FFB0_m60 *)(int)local_38b;
            *(Block8 *)local_28o = *(Block8 *)((char *)arg4 + *(int *)((char *)D_00906848 + arg1 * 12 + local_4Cj * 4) * 8 + 44);
            break;
        case 3:
            local_30p = (int *)(int)&local_48h;
            *(Colour *)local_30p = *(Colour *)&arg4[D_00906848[arg1].f00 + 5];
            local_28o = (S_0066FFB0_m60 *)(int)local_38b;
            *(Block8 *)local_28o = *(Block8 *)((char *)arg4 + *(int *)((char *)D_00906848 + arg1 * 12 + local_4Cj * 4) * 8 + 44);
            break;
        case 4:
            local_30p = (int *)(int)&local_48h;
            *(Colour *)local_30p = *(Colour *)&arg4[*(int *)((char *)D_00906848 + arg1 * 12 + local_4Cj * 4) + 5];
            local_28o = (S_0066FFB0_m60 *)(int)local_38b;
            *(Block8 *)local_28o = *(Block8 *)((char *)arg4 + *(int *)((char *)D_00906848 + arg1 * 12 + local_4Cj * 4) * 8 + 44);
        }
        local_44f = *(int *)((char *)arg5 + *(int *)((char *)D_00906848 + arg1 * 12 + local_4Cj * 4) * 4 + 24);
        *(Block12 *)local_40 = *(Block12 *)((char *)arg2 + local_44f * 12);
        func_00698072(local_44f, local_30p, local_28o, local_50j, local_40, arg6);
    }
    local_3Ch = arg0 * 3;
    local_2Cd = (S_0068ECF8_m2C *)(int)local_18m;
    local_2Cd->f00 = 0;
    local_2Cd->f02 = local_3Ch;
    local_2Cd->f04 = local_3Ch + 1;
    local_2Cd->f06 = local_3Ch + 2;
    local_2Cd->f08 = *(s16 *)((char *)arg5 + D_00906848[arg1].f00 * 4 + 40);
    local_2Cd->f0A = *(s16 *)((char *)arg5 + D_00906848[arg1].f04 * 4 + 40);
    local_2Cd->f0C = *(s16 *)((char *)arg5 + D_00906848[arg1].f08 * 4 + 40);
    func_0069817A((int)local_2Cd, arg6);
}

/* @draft 0x0068EF7E ff7 func_0068EF7E */
void func_0068EF7E(int arg0, int arg1, float arg2, S_006926B5_8 *arg3, S_00698728_mCC *arg4, S_006AC677_m1C *arg5, S_006AC677_m1C *arg6)
{
    S_005F42BB_m4 *local_B8b;
    int local_B4b;
    int local_B0c;
    int local_ACf;
    int local_A8c;
    S_00695761_mD0 *local_A4p;
    int local_A0p;
    int local_9Ci;
    int local_98g;
    int local_94g;
    S_00695761_mD0 *local_90g;
    int local_8Cg;
    int local_88d;
    int local_84d;
    int local_80f;
    S_00695761_mD0 *local_7C;
    int local_78e;
    int local_74;
    int local_70c;
    int local_6Cf;
    int local_68d;
    int local_64d;
    S_00428FFC_mC *local_60d;
    int local_5Cd;
    int local_58a;
    int local_54b;
    S_00428FFC_mC *local_50b;
    int *local_4C;
    int local_48o;
    S_00428FFC_mC *local_44;
    S_00428FFC_mC *local_40p;
    int local_3Cd;
    S_005F42BB_m4 *local_38p;
    S_0068EF7E_m34 *local_34a;
    S_0068EF7E_m30 *local_30n;
    int local_2Ca;
    S_005F42BB_m4 *local_28n;
    S_0068EF7E_m24 *local_24o;
    s8 *local_20o;
    S_00428FFC_mC *local_1C;
    S_0068EF7E_m18 *local_18l;
    int local_14;
    S_00428FFC_mC *local_10l;
    S_00428FFC_mC *local_Cl;
    int local_8i;
    S_00428FFC_mC *local_4i;

    arg0 = 1;
    local_3Cd = 1;
    local_20o = (s8 *)arg5->f04[local_3Cd];
    local_14 = atoi((int)local_20o);
    local_3Cd = 2;
    local_20o = (s8 *)arg5->f04[local_3Cd];
    local_8i = atoi((int)local_20o);
    local_3Cd = 3;
    local_20o = (s8 *)arg5->f04[local_3Cd];
    local_1C = (S_00428FFC_mC *)atoi((int)local_20o);
    local_3Cd = 4;
    local_38p = 0;
    if (local_14 > 0 && (local_38p = func_0065F871(local_14 * 12, "C:\\lib\\src\\polygon\\plytopd.cpp", 452), local_24o = (S_0068EF7E_m24 *)local_38p, local_38p)) {
        for (local_2Ca = 0; local_2Ca < local_14; local_2Ca++) {
            local_20o = (s8 *)arg5->f04[local_3Cd];
            local_24o->f00 = func_006AC605(local_20o) * arg2;
            local_3Cd++;
            local_20o = (s8 *)arg5->f04[local_3Cd];
            local_24o->f04 = func_006AC605(local_20o) * arg2;
            local_3Cd++;
            local_20o = (s8 *)arg5->f04[local_3Cd];
            local_24o->f08 = func_006AC605(local_20o) * arg2;
            local_3Cd++;
            local_24o++;
        }
    }
    local_28n = 0;
    if (local_8i > 0 && (local_28n = func_0065F871(local_8i * 12, "C:\\lib\\src\\polygon\\plytopd.cpp", 480), local_34a = (S_0068EF7E_m34 *)local_28n, local_28n)) {
        for (local_2Ca = 0; local_2Ca < local_8i; local_2Ca++) {
            local_20o = (s8 *)arg5->f04[local_3Cd];
            local_34a->f00 = func_006AC605(local_20o);
            local_3Cd++;
            local_20o = (s8 *)arg5->f04[local_3Cd];
            local_34a->f04 = func_006AC605(local_20o);
            local_3Cd++;
            local_20o = (s8 *)arg5->f04[local_3Cd];
            local_34a->f08 = func_006AC605(local_20o);
            local_3Cd++;
            local_34a++;
        }
    }
    local_4i = 0;
    if ((int)local_1C > 0 && (local_4i = func_0065FA29((int)local_1C, 56, "C:\\lib\\src\\polygon\\plytopd.cpp", 508), local_18l = (S_0068EF7E_m18 *)local_4i, local_4i)) {
        for (local_2Ca = 0; local_2Ca < (int)local_1C; local_2Ca++) {
            local_20o = (s8 *)arg5->f04[local_3Cd];
            local_40p = (S_00428FFC_mC *)atoi((int)local_20o);
            local_3Cd++;
            local_18l->f00 = 0;
            switch ((int)local_40p) {
            case 1:
                local_18l->f00 = 1;
            case 0:
                local_18l->f08 = 1;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_18l->f18 = (S_00428FFC_mC *)atoi((int)local_20o);
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_18l->f1C = (S_00428FFC_mC *)atoi((int)local_20o);
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_18l->f20 = (S_00428FFC_mC *)atoi((int)local_20o);
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_18l->f24 = (S_00428FFC_mC *)atoi((int)local_20o);
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_18l->f28 = (S_00428FFC_mC *)atoi((int)local_20o);
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_18l->f2C = (S_00428FFC_mC *)atoi((int)local_20o);
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_18l->f30 = (S_00428FFC_mC *)atoi((int)local_20o);
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_18l->f34 = (S_00428FFC_mC *)atoi((int)local_20o);
                local_3Cd++;
                break;
            case 2:
                local_18l->f04 = 1;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_18l->f18 = (S_00428FFC_mC *)atoi((int)local_20o);
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_18l->f1C = (S_00428FFC_mC *)atoi((int)local_20o);
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_3Cd++;
                break;
            case 3:
                local_18l->f0C = 1;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_18l->f18 = (S_00428FFC_mC *)atoi((int)local_20o);
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_18l->f10 = (S_00428FFC_mC *)atoi((int)local_20o);
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_18l->f14 = (S_00428FFC_mC *)atoi((int)local_20o);
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_3Cd++;
                local_20o = (s8 *)arg5->f04[local_3Cd];
                local_3Cd++;
            }
            local_18l++;
        }
    }
    local_3Cd = 1;
    local_20o = (s8 *)arg6->f04[local_3Cd];
    local_10l = (S_00428FFC_mC *)atoi((int)local_20o);
    local_3Cd = 2;
    local_Cl = 0;
    if ((int)local_10l > 0) {
        if ((int)local_1C > (int)local_10l) {
            local_44 = local_1C;
        } else {
            local_44 = local_10l;
        }
        local_Cl = func_0065FA29((int)local_44, 88, "C:\\lib\\src\\polygon\\plytopd.cpp", 663);
        local_30n = (S_0068EF7E_m30 *)local_Cl;
        if (local_Cl) {
            for (local_48o = 0; local_48o < (int)local_10l; local_48o++) {
                local_20o = (s8 *)arg6->f04[local_3Cd];
                local_3Cd++;
                local_54b = func_006AC490(44, local_20o);
                if (local_54b > 0) {
                    local_5Cd = 0;
                    local_58a = local_54b + 1;
                } else {
                    local_54b = func_006AC490(45, local_20o);
                    if (local_54b > 0) {
                        local_5Cd = 1;
                        local_58a = 0;
                        local_64d = func_006AC4EE(45, local_20o);
                        if (local_64d >= 0) {
                            local_20o[local_64d] = 0;
                            local_50b = (S_00428FFC_mC *)atoi((int)local_20o);
                            local_60d = (S_00428FFC_mC *)atoi((int)local_20o + local_64d + 1);
                            local_58a = (int)local_60d - (int)local_50b + 1;
                        }
                    } else {
                        local_5Cd = 2;
                        local_58a = 1;
                    }
                }
                local_4C = (int *)func_0065FA29(local_58a, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 715);
                if (local_4C) {
                    switch (local_5Cd) {
                    case 0:
                        local_6Cf = 0;
                        for (local_2Ca = 0; local_2Ca < local_58a - 1; local_2Ca++) {
                            local_68d = func_006AC4EE(44, (s8 *)((int)local_20o + local_6Cf));
                            local_20o[local_68d] = 0;
                            local_4C[local_2Ca] = atoi((int)local_20o + local_6Cf);
                            local_6Cf = local_68d + 1;
                        }
                        local_4C[local_2Ca] = atoi((int)local_20o + local_6Cf);
                        break;
                    case 1:
                        for (local_2Ca = 0; local_2Ca < local_58a; local_2Ca++) {
                            local_4C[local_2Ca] = (int)local_50b + local_2Ca;
                        }
                        break;
                    case 2:
                        *local_4C = atoi((int)local_20o);
                    }
                    local_30n = (S_0068EF7E_m30 *)((int)local_Cl + *local_4C * 88);
                    local_20o = (s8 *)arg6->f04[local_3Cd];
                    local_70c = func_006AC54B(0, local_20o);
                    local_30n->f08 = local_70c;
                    local_3Cd++;
                    local_20o = (s8 *)arg6->f04[local_3Cd];
                    local_3Cd++;
                    local_20o = (s8 *)arg6->f04[local_3Cd];
                    local_3Cd++;
                    local_74 = 4;
                    if (local_30n->f08 & 4) {
                        local_74 = (local_30n->f08 & 0x38) >> 3;
                    }
                    local_30n->f04 = local_74;
                    switch (*local_20o) {
                    case 67:
                    case 99:
                        local_30n->f00 = 0;
                        local_30n->f0C = 1;
                        local_30n->f10 = 0;
                        local_30n->f24 = 0;
                        func_0068EA72((S_0068EA72_8 *)((int)local_30n + 20), local_3Cd, arg6->f04);
                        func_0068EA72((S_0068EA72_8 *)((int)local_30n + 24), local_3Cd, arg6->f04);
                        func_0068EA72((S_0068EA72_8 *)((int)local_30n + 28), local_3Cd, arg6->f04);
                        local_3Cd = func_0068EA72((S_0068EA72_8 *)((int)local_30n + 32), local_3Cd, arg6->f04);
                        break;
                    case 71:
                    case 103:
                        local_30n->f00 = 1;
                        local_30n->f0C = 0;
                        local_30n->f10 = 1;
                        local_30n->f24 = 0;
                        local_3Cd = func_0068EA72((S_0068EA72_8 *)((int)local_30n + 20), local_3Cd, arg6->f04);
                        local_3Cd = func_0068EA72((S_0068EA72_8 *)((int)local_30n + 24), local_3Cd, arg6->f04);
                        local_3Cd = func_0068EA72((S_0068EA72_8 *)((int)local_30n + 28), local_3Cd, arg6->f04);
                        local_3Cd = func_0068EA72((S_0068EA72_8 *)((int)local_30n + 32), local_3Cd, arg6->f04);
                        break;
                    case 84:
                    case 116:
                        local_30n->f00 = 2;
                        local_30n->f0C = 0;
                        local_30n->f10 = 0;
                        local_30n->f24 = 1;
                        local_20o = (s8 *)arg6->f04[local_3Cd];
                        local_30n->f28 = (S_00428FFC_mC *)atoi((int)local_20o);
                        local_3Cd++;
                        if (arg1 && (arg3 && (local_30n->f24 && ((int)local_30n->f28 >= 0 && (int)local_30n->f28 < arg3->f0C)))) {
                            local_7C = (S_00695761_mD0 *)arg3->f14[(int)local_30n->f28];
                            local_84d = local_7C->f24;
                            local_88d = local_7C->f28;
                            local_80f = local_7C->f1C;
                            local_78e = local_7C->f20;
                            if (!func_0068E940(local_80f)) {
                                local_80f = func_0068E970(local_80f);
                            }
                            if (!func_0068E940(local_78e)) {
                                local_78e = func_0068E970(local_78e);
                            }
                            local_3Cd = func_0068EB68(arg0, (S_0068EB68_C *)((int)local_30n + 44), local_3Cd, arg6->f04, local_84d, local_88d, local_80f, local_78e);
                            local_3Cd = func_0068EB68(arg0, (S_0068EB68_C *)((int)local_30n + 52), local_3Cd, arg6->f04, local_84d, local_88d, local_80f, local_78e);
                            local_3Cd = func_0068EB68(arg0, (S_0068EB68_C *)((int)local_30n + 60), local_3Cd, arg6->f04, local_84d, local_88d, local_80f, local_78e);
                            local_3Cd = func_0068EB68(arg0, (S_0068EB68_C *)((int)local_30n + 68), local_3Cd, arg6->f04, local_84d, local_88d, local_80f, local_78e);
                        } else {
                            local_3Cd = func_0068EB04((S_0068EB04_8 *)((int)local_30n + 44), local_3Cd, arg6->f04);
                            local_3Cd = func_0068EB04((S_0068EB04_8 *)((int)local_30n + 52), local_3Cd, arg6->f04);
                            local_3Cd = func_0068EB04((S_0068EB04_8 *)((int)local_30n + 60), local_3Cd, arg6->f04);
                            local_3Cd = func_0068EB04((S_0068EB04_8 *)((int)local_30n + 68), local_3Cd, arg6->f04);
                        }
                        break;
                    case 68:
                    case 100:
                        local_30n->f00 = 3;
                        local_30n->f0C = 1;
                        local_30n->f10 = 0;
                        local_30n->f24 = 1;
                        local_20o = (s8 *)arg6->f04[local_3Cd];
                        local_30n->f28 = (S_00428FFC_mC *)atoi((int)local_20o);
                        local_3Cd++;
                        if (arg1 && (arg3 && (local_30n->f24 && ((int)local_30n->f28 >= 0 && (int)local_30n->f28 < arg3->f0C)))) {
                            local_90g = (S_00695761_mD0 *)arg3->f14[(int)local_30n->f28];
                            local_98g = local_90g->f24;
                            local_9Ci = local_90g->f28;
                            local_94g = local_90g->f1C;
                            local_8Cg = local_90g->f20;
                            if (!func_0068E940(local_94g)) {
                                local_94g = func_0068E970(local_94g);
                            }
                            if (!func_0068E940(local_8Cg)) {
                                local_8Cg = func_0068E970(local_8Cg);
                            }
                            local_3Cd = func_0068EB68(arg0, (S_0068EB68_C *)((int)local_30n + 44), local_3Cd, arg6->f04, local_98g, local_9Ci, local_94g, local_8Cg);
                            local_3Cd = func_0068EB68(arg0, (S_0068EB68_C *)((int)local_30n + 52), local_3Cd, arg6->f04, local_98g, local_9Ci, local_94g, local_8Cg);
                            local_3Cd = func_0068EB68(arg0, (S_0068EB68_C *)((int)local_30n + 60), local_3Cd, arg6->f04, local_98g, local_9Ci, local_94g, local_8Cg);
                            local_3Cd = func_0068EB68(arg0, (S_0068EB68_C *)((int)local_30n + 68), local_3Cd, arg6->f04, local_98g, local_9Ci, local_94g, local_8Cg);
                        } else {
                            local_3Cd = func_0068EB04((S_0068EB04_8 *)((int)local_30n + 44), local_3Cd, arg6->f04);
                            local_3Cd = func_0068EB04((S_0068EB04_8 *)((int)local_30n + 52), local_3Cd, arg6->f04);
                            local_3Cd = func_0068EB04((S_0068EB04_8 *)((int)local_30n + 60), local_3Cd, arg6->f04);
                            local_3Cd = func_0068EB04((S_0068EB04_8 *)((int)local_30n + 68), local_3Cd, arg6->f04);
                        }
                        func_0068EA72((S_0068EA72_8 *)((int)local_30n + 20), local_3Cd, arg6->f04);
                        func_0068EA72((S_0068EA72_8 *)((int)local_30n + 24), local_3Cd, arg6->f04);
                        func_0068EA72((S_0068EA72_8 *)((int)local_30n + 28), local_3Cd, arg6->f04);
                        local_3Cd = func_0068EA72((S_0068EA72_8 *)((int)local_30n + 32), local_3Cd, arg6->f04);
                        break;
                    case 72:
                    case 104:
                        local_30n->f00 = 4;
                        local_30n->f0C = 0;
                        local_30n->f10 = 1;
                        local_30n->f24 = 1;
                        local_20o = (s8 *)arg6->f04[local_3Cd];
                        local_30n->f28 = (S_00428FFC_mC *)atoi((int)local_20o);
                        local_3Cd++;
                        if (arg1 && (arg3 && (local_30n->f24 && ((int)local_30n->f28 >= 0 && (int)local_30n->f28 < arg3->f0C)))) {
                            local_A4p = (S_00695761_mD0 *)arg3->f14[(int)local_30n->f28];
                            local_ACf = local_A4p->f24;
                            local_B0c = local_A4p->f28;
                            local_A8c = local_A4p->f1C;
                            local_A0p = local_A4p->f20;
                            if (!func_0068E940(local_A8c)) {
                                local_A8c = func_0068E970(local_A8c);
                            }
                            if (!func_0068E940(local_A0p)) {
                                local_A0p = func_0068E970(local_A0p);
                            }
                            local_3Cd = func_0068EB68(arg0, (S_0068EB68_C *)((int)local_30n + 44), local_3Cd, arg6->f04, local_ACf, local_B0c, local_A8c, local_A0p);
                            local_3Cd = func_0068EB68(arg0, (S_0068EB68_C *)((int)local_30n + 52), local_3Cd, arg6->f04, local_ACf, local_B0c, local_A8c, local_A0p);
                            local_3Cd = func_0068EB68(arg0, (S_0068EB68_C *)((int)local_30n + 60), local_3Cd, arg6->f04, local_ACf, local_B0c, local_A8c, local_A0p);
                            local_3Cd = func_0068EB68(arg0, (S_0068EB68_C *)((int)local_30n + 68), local_3Cd, arg6->f04, local_ACf, local_B0c, local_A8c, local_A0p);
                        } else {
                            local_3Cd = func_0068EB04((S_0068EB04_8 *)((int)local_30n + 44), local_3Cd, arg6->f04);
                            local_3Cd = func_0068EB04((S_0068EB04_8 *)((int)local_30n + 52), local_3Cd, arg6->f04);
                            local_3Cd = func_0068EB04((S_0068EB04_8 *)((int)local_30n + 60), local_3Cd, arg6->f04);
                            local_3Cd = func_0068EB04((S_0068EB04_8 *)((int)local_30n + 68), local_3Cd, arg6->f04);
                        }
                        local_3Cd = func_0068EA72((S_0068EA72_8 *)((int)local_30n + 20), local_3Cd, arg6->f04);
                        local_3Cd = func_0068EA72((S_0068EA72_8 *)((int)local_30n + 24), local_3Cd, arg6->f04);
                        local_3Cd = func_0068EA72((S_0068EA72_8 *)((int)local_30n + 28), local_3Cd, arg6->f04);
                        local_3Cd = func_0068EA72((S_0068EA72_8 *)((int)local_30n + 32), local_3Cd, arg6->f04);
                    }
                    for (local_2Ca = 1; local_2Ca < local_58a - 1; local_2Ca++) {
                        *(Block88 *)((char *)local_Cl + local_4C[local_2Ca] * 88) = *(Block88 *)local_30n;
                    }
                    func_0065F610((int)local_4C, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x410);
                }
            }
        }
    }
    func_0069374A(1, local_38p, local_28n, local_1C, local_4i, (int)local_10l, (int *)local_Cl, arg4);
    if (arg4) {
        local_B8b = local_28n;
        for (local_B4b = 0; local_B4b < local_8i; local_B4b++) {
            func_00698254(local_B8b, arg4);
            *(int *)&local_B8b += 12;
        }
    }
    func_0065F610((int)local_Cl, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x42a);
    func_0065F610((int)local_4i, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x42b);
    func_0065F610((int)local_28n, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x42c);
    func_0065F610((int)local_38p, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x42d);
}

/* @draft 0x00690499 ff7 func_00690499 */
S_00428FFC_mC *func_00690499(int arg0, int arg1, S_006926B5_8 *arg2, int arg3, S_00428FFC_mC *arg4, S_00428FFC_mC *arg5, S_00428FFC_mC *arg6)
{
    S_006AC677_m1C *local_Cb;
    S_00698728_mCC *local_8;
    S_006AC677_m1C *local_4i;

    local_8 = 0;
    local_4i = func_006AC88E((int)func_0068E9C7, arg5);
    if (local_4i) {
        local_Cb = func_006AC88E((int)func_0068E9C7, arg4);
        if (local_Cb) {
            local_8 = func_00697EC9(1, arg3);
            if (local_8) {
                ((int (*)(int, int, int, int, int, int, int))func_0068EF7E)(arg0, 1, arg1, (int)arg2, (int)local_8, (int)local_4i, (int)local_Cb);
                func_00698356(local_8);
                func_00698D11(arg6, local_8);
                func_00697B70(local_8);
            }
            func_006AC62D(local_Cb);
        }
        func_006AC62D(local_4i);
    }
    return (S_00428FFC_mC *)local_8;
}

/* @draft 0x0069055E ff7 func_0069055E */
int func_0069055E(S_006908CE_m8 *arg0)
{
    int local_4i;

    local_4i = 0;
    if (arg0) {
        local_4i = (int)arg0->f04 * ((int)arg0->f08 * 12 + 24);
    }
    return local_4i;
}

/* @draft 0x0069058E ff7 func_0069058E */
void func_0069058E(S_00428FFC_mC *arg0)
{
    if (arg0) {
        if (*(int *)((char *)arg0 + 24)) {
            func_0065F610(*(int *)((char *)arg0 + 28), "C:\\lib\\src\\polygon\\plytopd.cpp", 0x46f);
        }
        func_0065F610(*(int *)((char *)arg0 + 20), "C:\\lib\\src\\polygon\\plytopd.cpp", 0x472);
        func_0065F610(*(int *)((char *)arg0 + 16), "C:\\lib\\src\\polygon\\plytopd.cpp", 0x473);
        func_0065F610((int)arg0, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x474);
    }
}

/* WHAT IT DOES: Makes the record of an animation with room for all its frames.
 * HOW: Allocates the record and one block for all the frame data, then a table with two
 * pointers for each frame: to its 24-byte head and to the angles behind it, 12 bytes for each
 * bone.
 * Entry: count of frames, count of bones, one more value that is kept in the record.
 * Exit: returns the record, or 0. If a block could not be had, the record is returned without
 * it. */
/* @implements 0x00690603 ff7 func_00690603 */
S_00428FFC_mC *func_00690603(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, int arg2)
{
    int local_14i;
    S_00690603_m10 *local_10d;
    S_00428FFC_mC *local_Cf;
    int local_8f;
    S_006908CE_m8 *local_4i;

    local_4i = (S_006908CE_m8 *)func_0065FA29(1, 36, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x47c);
    if (local_4i) {
        local_4i->f00 = 1;
        local_4i->f04 = arg0;
        local_4i->f08 = arg1;
        local_4i->f0C = arg2;
        local_8f = func_0069055E(local_4i);
        local_4i->f10 = (S_005F42BB_m4 *)func_0065FA29(1, local_8f, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x488);
        if (local_4i->f10) {
            local_4i->f14 = func_0065FA29((int)local_4i->f04, 8, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x48c);
            if (local_4i->f14) {
                local_Cf = (S_00428FFC_mC *)local_4i->f10;
                local_10d = (S_00690603_m10 *)local_4i->f14;
                for (local_14i = 0; local_14i < (int)local_4i->f04; local_14i++) {
                    local_10d->f00 = local_Cf;
                    *(int *)&local_Cf += 24;
                    local_10d->f04 = local_Cf;
                    *(int *)&local_Cf += (int)local_4i->f08 * 12;
                    local_10d++;
                }
            }
        }
    }
    return (S_00428FFC_mC *)local_4i;
}

/* @draft 0x00690720 ff7 func_00690720 */
void func_00690720(int arg0, int arg1, S_00690720_10 *arg2, S_00428FFC_mC *arg3)
{
    if (arg3) {
        switch (arg0) {
        case 0:
            *(int *)((char *)*(int *)((char *)*(int *)((char *)arg3 + 20) + arg1 * 8) + 12) = arg2->f0C;
            break;
        case 1:
            *(int *)((char *)*(int *)((char *)*(int *)((char *)arg3 + 20) + arg1 * 8) + 16) = arg2->f10;
            break;
        case 2:
            *(int *)((char *)*(int *)((char *)*(int *)((char *)arg3 + 20) + arg1 * 8) + 20) = arg2->f14;
            break;
        case 3:
            *(int *)*(int *)((char *)*(int *)((char *)arg3 + 20) + arg1 * 8) = arg2->f00;
            break;
        case 4:
            *(int *)((char *)*(int *)((char *)*(int *)((char *)arg3 + 20) + arg1 * 8) + 4) = arg2->f04;
            break;
        case 5:
            *(int *)((char *)*(int *)((char *)*(int *)((char *)arg3 + 20) + arg1 * 8) + 8) = arg2->f08;
            break;
        case 6:
            *(Block24 *)*(int *)((char *)*(int *)((char *)arg3 + 20) + arg1 * 8) = *(Block24 *)arg2;
        }
    }
}

/* @draft 0x0069080D ff7 func_0069080D */
void func_0069080D(int arg0, int arg1, int arg2, S_0069080D_14 *arg3, S_00428FFC_mC *arg4)
{
    if (arg4) {
        switch (arg0) {
        case 0:
            *(int *)((char *)*(int *)((char *)*(int *)((char *)arg4 + 20) + arg1 * 8 + 4) + arg2 * 12) = arg3->f00;
            break;
        case 1:
            *(int *)((char *)*(int *)((char *)*(int *)((char *)arg4 + 20) + arg1 * 8 + 4) + arg2 * 12 + 4) = arg3->f04;
            break;
        case 2:
            *(int *)((char *)*(int *)((char *)*(int *)((char *)arg4 + 20) + arg1 * 8 + 4) + arg2 * 12 + 8) = arg3->f08;
            break;
        case 3:
            *(Block12 *)((char *)*(int *)((char *)*(int *)((char *)arg4 + 20) + arg1 * 8 + 4) + arg2 * 12) = *(Block12 *)arg3;
        }
    }
}

/* @draft 0x006908CE ff7 func_006908CE */
S_006908CE_m8 *func_006908CE(S_0067D642_8 *arg0, S_00428FFC_mC *arg1)
{
    int local_1Ck;
    S_006908CE_m18 *local_18f;
    S_005F42BB_m4 *local_14d;
    S_00428FFC_mC *local_10c;
    int local_Ch;
    S_006908CE_m8 *local_8g;
    int local_4i;

    local_Ch = 0;
    local_8g = 0;
    local_10c = func_0067D642(arg0, arg1);
    if (local_10c) {
        local_8g = (S_006908CE_m8 *)func_0067DD90(36, 1, (S_0067DB71_10 *)local_10c);
        if (local_8g && local_8g->f00 == 1) {
            local_8g->f18 = 0;
            local_8g->f1C = 0;
            local_8g->f20 = 0;
            local_4i = func_0069055E(local_8g);
            if (local_4i > 0) {
                local_8g->f10 = func_0067DD90(local_4i, 1, (S_0067DB71_10 *)local_10c);
                if (local_8g->f10) {
                    local_8g->f14 = func_0065FA29((int)local_8g->f04, 8, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x4fb);
                    if (local_8g->f14) {
                        local_14d = local_8g->f10;
                        local_18f = (S_006908CE_m18 *)local_8g->f14;
                        for (local_1Ck = 0; local_1Ck < (int)local_8g->f04; local_1Ck++) {
                            local_18f->f00 = local_14d;
                            *(int *)&local_14d += 24;
                            local_18f->f04 = local_14d;
                            *(int *)&local_14d += (int)local_8g->f08 * 12;
                            local_18f++;
                        }
                        local_Ch = 1;
                    }
                }
            }
        }
        func_0067D601(local_10c);
    }
    if (!local_Ch) {
        func_0069058E((S_00428FFC_mC *)local_8g);
        local_8g = 0;
    }
    return local_8g;
}

/* @draft 0x00690A46 ff7 func_00690A46 */
S_006908CE_m8 *func_00690A46(S_00428FFC_mC *arg0)
{
    int local_10m[4];

    func_0067D5E6(0, (int *)(int)local_10m);
    return func_006908CE((S_0067D642_8 *)(int)local_10m, arg0);
}

/* @draft 0x00690A6E ff7 func_00690A6E */
int func_00690A6E(S_00428FFC_mC *arg0, char *arg1)
{
    S_00428FFC_mC *local_8a;
    int local_4i;

    if (func_00673C50()) {
        local_4i = 0;
        if (arg0 && func_0069055E((S_006908CE_m8 *)arg0) > 0) {
            local_8a = func_0067DB47(3, (S_00428FFC_mC *)arg1);
            if (local_8a) {
                if (func_0067DC95(36, (int)arg0, (S_0067DC95_10 *)local_8a) && func_0067DC95(func_0069055E((S_006908CE_m8 *)arg0), *(int *)((char *)arg0 + 16), (S_0067DC95_10 *)local_8a)) {
                    local_4i = 1;
                }
                func_0067D601(local_8a);
            }
        }
    } else {
        local_4i = 1;
    }
    return local_4i;
}

/* @draft 0x00690B12 ff7 func_00690B12 */
void func_00690B12(float arg0, S_00428FFC_mC *arg1)
{
    int local_4i;

    if (arg1) {
        for (local_4i = 0; local_4i < *(int *)((char *)arg1 + 4); local_4i++) {
            *(float *)((char *)*(int *)((char *)*(int *)((char *)arg1 + 20) + local_4i * 8) + 12) *= arg0;
            *(float *)((char *)*(int *)((char *)*(int *)((char *)arg1 + 20) + local_4i * 8) + 16) *= arg0;
            *(float *)((char *)*(int *)((char *)*(int *)((char *)arg1 + 20) + local_4i * 8) + 20) *= arg0;
        }
    }
}

/* WHAT IT DOES: Finds which keyword stands on a line of a text file.
 * HOW: Compares the line with the 15 keywords of a table, in order.
 * Entry: number of the line, the file's lines.
 * Exit: returns the keyword's number, 1 to 15, or 0 if the line is none of them. */
/* @implements 0x00690BA6 ff7 func_00690BA6 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00690BA6(int arg0, int arg1)
{
    int i;
    int result;

    result = 0;
    for (i = 1; i < 16; i++) {
        if (!strcmp(D_00906860[i], ((char **)((S_006AC677_m1C *)arg1)->f04)[arg0])) {
            result = i;
            break;
        }
    }
    return result;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00690C4C ff7 func_00690C4C */
int func_00690C4C(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1)
{
    int local_204m[50];
    float local_13Ca;
    int local_138n[50];
    int local_70;
    int local_6Cj;
    int local_68h;
    int local_64h;
    int local_60e;
    int local_5Ch;
    u8 local_58f;
    S_006AC677_m1C *local_54f;
    float local_50c;
    float local_4Cf;
    float local_48d;
    int local_44d;
    int local_40b;
    int local_3Ce;
    int local_38b;
    float local_34c;
    s8 *local_30p;
    S_00428FFC_mC *local_2Cc;
    int local_28a;
    S_00428FFC_mC *local_24a;
    float local_20n;
    float local_1Ca;
    float local_18o;
    float local_14o;
    float local_10l;
    float local_Ck;
    S_00428FFC_mC *local_8i;
    S_00428FFC_mC *local_4i;

    local_60e = 0;
    if (func_00673C50()) {
        local_28a = 0;
        local_4i = 0;
        local_34c = 256.0f;
        local_54f = func_006AC88E(0, arg0);
        if (local_54f) {
            local_5Ch = 0;
            local_8i = 0;
            while (local_5Ch < local_54f->f00) {
                local_3Ce = func_00690BA6(local_5Ch, (int)local_54f);
                local_5Ch++;
                if (local_3Ce == 1) {
                    local_8i = func_006AC8BA(local_5Ch, local_54f);
                    local_5Ch++;
                    break;
                }
            }
            if ((int)local_8i > 0) {
                for (local_40b = 0; local_40b < (int)local_8i; local_40b++) {
                    local_3Ce = func_00690BA6(local_5Ch, (int)local_54f);
                    local_5Ch++;
                    switch (local_3Ce) {
                    case 1:
                        local_8i = func_006AC8BA(local_5Ch, local_54f);
                        break;
                    case 4:
                        local_4i = func_006AC8BA(local_5Ch, local_54f);
                        break;
                    case 5:
                        local_2Cc = func_006AC8BA(local_5Ch, local_54f);
                        break;
                    case 6:
                        local_30p = (s8 *)local_54f->f04[local_5Ch];
                        *(int *)&local_58f = 0;
                        for (local_64h = 0; local_64h < 3; local_64h++) {
                            switch (local_30p[local_64h]) {
                            case 88:
                            case 120:
                                *(u8 *)((char *)&local_58f + local_64h) = 0;
                                break;
                            case 89:
                            case 121:
                                *(u8 *)((char *)&local_58f + local_64h) = 1;
                                break;
                            case 90:
                            case 122:
                                *(u8 *)((char *)&local_58f + local_64h) = 2;
                            }
                        }
                        break;
                    case 7:
                        local_34c = func_006AC8FA(local_5Ch, local_54f);
                    }
                    local_5Ch++;
                }
                if ((int)local_4i > 0 && ((int)local_2Cc >= 0 && local_34c > 0.0f)) {
                    local_24a = func_00690603(local_4i, local_2Cc, *(int *)&local_58f);
                    if (local_24a) {
                        local_6Cj = 1;
                        local_3Ce = func_00690BA6(local_5Ch, (int)local_54f);
                        if (local_3Ce == 9) {
                            local_5Ch++;
                        } else {
                            local_6Cj = 0;
                        }
                        while (local_6Cj && local_5Ch < local_54f->f00) {
                            local_3Ce = func_00690BA6(local_5Ch, (int)local_54f);
                            local_5Ch++;
                            switch (local_3Ce) {
                            case 10:
                                local_68h = 0;
                                break;
                            case 11:
                                local_68h = 1;
                                break;
                            case 12:
                                local_68h = 2;
                                break;
                            case 13:
                                local_68h = 3;
                                break;
                            case 14:
                                local_68h = 4;
                                break;
                            case 15:
                                local_68h = 5;
                                break;
                            default:
                                local_6Cj = 0;
                                local_5Ch--;
                            }
                            if (local_6Cj) {
                                for (local_38b = 0; local_38b < (int)local_4i; local_38b++) {
                                    switch (local_68h) {
                                    case 0:
                                        local_14o = func_006AC8FA(local_5Ch, local_54f);
                                        break;
                                    case 1:
                                        local_10l = func_006AC8FA(local_5Ch, local_54f);
                                        break;
                                    case 2:
                                        local_Ck = func_006AC8FA(local_5Ch, local_54f);
                                        break;
                                    case 3:
                                        local_20n = func_006AC8FA(local_5Ch, local_54f);
                                        local_20n = local_20n / local_34c * 360.0f;
                                        break;
                                    case 4:
                                        local_1Ca = func_006AC8FA(local_5Ch, local_54f);
                                        local_1Ca = local_1Ca / local_34c * 360.0f;
                                        break;
                                    case 5:
                                        local_18o = func_006AC8FA(local_5Ch, local_54f);
                                        local_18o = local_18o / local_34c * 360.0f;
                                    }
                                    func_00690720(local_68h, local_38b, (S_00690720_10 *)(int)&local_20n, local_24a);
                                    local_5Ch++;
                                }
                            }
                        }
                        for (local_44d = 0; local_44d < (int)local_2Cc; local_44d++) {
                            if (local_60e) {
                                sprintf((int)local_138n, (int)D_00906BB0, local_44d, local_54f->f04[local_5Ch]);
                                OutputDebugStringA((int)local_138n);
                            }
                            local_5Ch++;
                            local_70 = 1;
                            while (local_70 && local_5Ch < local_54f->f00) {
                                local_3Ce = func_00690BA6(local_5Ch, (int)local_54f);
                                local_5Ch++;
                                switch (local_3Ce) {
                                case 13:
                                    local_68h = 0;
                                    break;
                                case 14:
                                    local_68h = 1;
                                    break;
                                case 15:
                                    local_68h = 2;
                                    break;
                                default:
                                    local_70 = 0;
                                    local_5Ch--;
                                }
                                if (local_70) {
                                    for (local_38b = 0; local_38b < (int)local_4i; local_38b++) {
                                        switch (local_68h) {
                                        case 0:
                                            local_13Ca = func_006AC8FA(local_5Ch, local_54f);
                                            local_50c = local_13Ca / local_34c * 360.0f;
                                            break;
                                        case 1:
                                            local_13Ca = func_006AC8FA(local_5Ch, local_54f);
                                            local_4Cf = local_13Ca / local_34c * 360.0f;
                                            break;
                                        case 2:
                                            local_13Ca = func_006AC8FA(local_5Ch, local_54f);
                                            local_48d = local_13Ca / local_34c * 360.0f;
                                        }
                                        func_0069080D(local_68h, local_38b, local_44d, (S_0069080D_14 *)(int)&local_50c, local_24a);
                                        local_5Ch++;
                                    }
                                }
                            }
                        }
                        if (func_00690A6E(local_24a, (char *)arg1)) {
                            local_28a = 1;
                        }
                        func_0069058E(local_24a);
                    }
                } else if (local_34c <= 0.0f) {
                    func_006648F0("INVALID ANIMATION DEGREE RESOLUTION \n");
                }
            }
            func_006AC62D(local_54f);
        } else {
            sprintf((int)local_204m, (int)"ERROR: COULD NOT LOAD ANIMATION FILE %s\n", (int)arg0);
            func_006648F0((char *)(int)local_204m);
        }
    } else {
        local_28a = 1;
    }
    return local_28a;
}

/* @draft 0x00691385 ff7 func_00691385 */
void func_00691385(int arg0, int *arg1)
{
    int local_4i;

    if (arg1) {
        for (local_4i = 0; local_4i < arg0; local_4i++) {
            func_0065F610(arg1[local_4i], "C:\\lib\\src\\polygon\\plytopd.cpp", 0x6ed);
            arg1[local_4i] = 0;
        }
        func_0065F610((int)arg1, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x6f1);
    }
}

/* @draft 0x006913EE ff7 func_006913EE */
void func_006913EE(S_00428FFC_mC *arg0)
{
    S_006913EE_m10 *local_10i;
    int local_Cd;
    int local_8e;
    S_006913EE_m4 *local_4i;

    if (arg0) {
        func_00699831((S_00698356_m4 *)((int)arg0 + 28));
        local_4i = (S_006913EE_m4 *)*(int *)((char *)arg0 + 20);
        if (*(int *)((char *)arg0 + 20)) {
            for (local_8e = 0; local_8e < *(int *)((char *)arg0 + 16); local_8e++) {
                if (local_4i->f18) {
                    local_10i = local_4i->f18;
                    for (local_Cd = 0; local_Cd < local_4i->f10; local_Cd++) {
                        if (arg0->f20) {
                            func_00673D8D(local_10i->f04, (S_0040AA70_m8 *)arg0->f20);
                            local_10i->f04 = 0;
                        }
                        local_10i++;
                    }
                    func_0065F610((int)local_4i->f18, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x717);
                }
                func_00691385(local_4i->f10, local_4i->f14);
                func_0065F610(local_4i->f04, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x71b);
                func_0065F610(local_4i->f00, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x71c);
                local_4i++;
            }
            func_0065F610(*(int *)((char *)arg0 + 20), "C:\\lib\\src\\polygon\\plytopd.cpp", 0x721);
        }
        func_0065F610((int)arg0, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x724);
    }
}

/* @draft 0x00691548 ff7 func_00691548 */
S_00428FFC_mC *func_00691548(int arg0)
{
    int local_8a;
    S_00691548_m4 *local_4i;

    local_8a = 1;
    local_4i = (S_00691548_m4 *)func_0065FA29(1, 168, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x72e);
    if (local_4i) {
        local_4i->f00 = 1;
        local_4i->f04 = 1;
        local_4i->f10 = arg0;
        local_4i->f14 = func_0065FA29(arg0, 28, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x737);
        if (local_4i->f14) {
            local_8a = 0;
        }
    }
    if (local_8a) {
        func_006913EE((S_00428FFC_mC *)local_4i);
        local_4i = 0;
    }
    return (S_00428FFC_mC *)local_4i;
}

/* WHAT IT DOES: Reads a skeleton from its text file.
 * HOW: Goes to the directory if one is given and reads the lines. The header block says how
 * many entries follow, and one of them gives the count of bones; 0 counts as 1. Each bone then
 * has a name, a parent name, a length, whose sign is turned round, and a count of parts with
 * one name each. In the end each parent name is looked up and its number is kept, -1 for the
 * root. The count of bones is not set before the search for it, so a file without one uses
 * what is on the stack.
 * Entry: directory record, directory or 0, name of the file.
 * Exit: returns the skeleton, or 0 if it could not be read. The old directory is set again. */
/* @implements 0x006915E1 ff7 func_006915E1 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_006915E1(int arg0, int arg1, int arg2)
{
    SkeletonBone *candidate;
    int k;
    int j;
    SkeletonBone *limb;
    int current_row;
    int aborted;
    u8 old_directory[200];
    S_006AC677_m1C *parser;
    int i;
    int key;
    Skeleton *skel;
    int changed;
    int joint_count;
    int entries;

    skel = 0;
    changed = 0;
    if (arg1) {
        changed = func_0068E8DD((S_0067D642_8 *)arg0, (s8 *)arg1, old_directory);
    }
    aborted = 1;
    parser = func_006AC677((int)func_0068E9C7, (S_0067D642_8 *)arg0, (S_00428FFC_mC *)arg2);
    if (parser) {
        current_row = 0;
        entries = 0;
        while (current_row < parser->f00) {
            key = func_00690BA6(current_row, (int)parser);
            current_row++;
            if (key == 1) {
                entries = (int)func_006AC8BA(current_row, parser);
                current_row++;
                break;
            }
        }
        if (entries > 0) {
            for (i = 0; i < entries; i++) {
                key = func_00690BA6(current_row, (int)parser);
                current_row++;
                switch (key) {
                case 1:
                    entries = (int)func_006AC8BA(current_row, parser);
                    break;
                case 5:
                    joint_count = (int)func_006AC8BA(current_row, parser);
                    if (!joint_count) {
                        joint_count = 1;
                    }
                    break;
                case 8:
                    joint_count = (int)func_006AC8BA(current_row, parser);
                    if (!joint_count) {
                        joint_count = 1;
                    }
                }
                current_row++;
            }
            if (joint_count > 0) {
                skel = (Skeleton *)func_00691548(joint_count);
                if (skel) {
                    aborted = 0;
                    limb = skel->bones;
                    for (i = 0; i < joint_count; i++) {
                        limb->name = (s8 *)func_0065FE14(func_006AC93A(current_row, parser));
                        current_row++;
                        limb->parent_name = (s8 *)func_0065FE14(func_006AC93A(current_row, parser));
                        current_row++;
                        limb->length = func_006AC8FA(current_row, parser);
                        limb->length = -limb->length;
                        current_row++;
                        limb->piece_count = (int)func_006AC8BA(current_row, parser);
                        current_row++;
                        if (limb->piece_count > 0) {
                            limb->pieces = (BonePiece *)func_0065FA29(limb->piece_count, 8, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x7bc);
                            limb->piece_names = (s8 **)func_0065FA29(limb->piece_count, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x7bd);
                            if (limb->pieces && limb->piece_names) {
                                for (j = 0; j < limb->piece_count; j++) {
                                    limb->piece_names[j] = (s8 *)func_0065FE14(func_006AC93A(current_row, parser));
                                    current_row++;
                                }
                            } else {
                                aborted = 1;
                                break;
                            }
                        }
                        limb++;
                    }
                    limb = skel->bones;
                    for (i = 0; i < joint_count; i++) {
                        if (!strcmp((char *)limb->parent_name, D_009068A0)) {
                            limb->parent = -1;
                        } else {
                            candidate = skel->bones;
                            for (k = 0; k < joint_count; k++) {
                                if (!strcmp((char *)limb->parent_name, (char *)candidate->name)) {
                                    limb->parent = k;
                                    break;
                                }
                                candidate++;
                            }
                        }
                        limb++;
                    }
                }
            }
        }
        func_006AC62D(parser);
    }
    if (aborted) {
        func_006913EE((S_00428FFC_mC *)skel);
        skel = 0;
    }
    if (arg1 && changed) {
        func_0068E8DD((S_0067D642_8 *)arg0, (s8 *)old_directory, 0);
    }
    return (int)skel;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00691BF5 ff7 func_00691BF5 */
S_00428FFC_mC *func_00691BF5(int arg0, int arg1)
{
    int local_10m[4];

    func_0067D5E6(0, (int *)(int)local_10m);
    return (S_00428FFC_mC *)func_006915E1((int)local_10m, arg0, arg1);
}

/* WHAT IT DOES: Writes the matrix stack commands for all bones below one bone.
 * HOW: Looks for the bones whose parent is the one given, by name if both names are known,
 * else by number. For each it adds a push command, calls itself for the bones below, and adds
 * a pop command. A trace is printed if the skeleton asks for it.
 * Entry: number of the bone, the skeleton.
 * Exit: returns 1 if the bone has any bones below it, else 0. */
/* @implements 0x00691C21 ff7 func_00691C21 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00691C21(int arg0, int arg1)
{
    int is_match;
    SkeletonBone *parent;
    MatrixCommand command;
    int bone_index;
    SkeletonBone *bone;
    int value;
    int result;

    result = 0;
    if (arg1) {
        bone = ((Skeleton *)arg1)->bones;
        parent = &((Skeleton *)arg1)->bones[arg0];
        for (bone_index = 0; bone_index < ((Skeleton *)arg1)->bone_count; bone_index++) {
            is_match = 0;
            if (bone->parent_name && parent->name) {
                if (!strcmp((char *)bone->parent_name, (char *)parent->name)) {
                    is_match = 1;
                }
            } else if (bone->parent == arg0) {
                is_match = 1;
            }
            if (is_match) {
                if (((Skeleton *)arg1)->trace) {
                    OutputDebugStringA((int)"PUSH \n");
                    if (bone->name) {
                        sprintf((int)D_00DA4270, (int)"CHILD: %d %s \n", bone_index, (int)bone->name);
                        OutputDebugStringA((int)D_00DA4270);
                    } else {
                        sprintf((int)D_00DA4270, (int)"CHILD: %d \n", bone_index);
                        OutputDebugStringA((int)D_00DA4270);
                    }
                }
                command.kind = 1;
                command.bone = bone_index;
                value = *(int *)&command;
                func_006998CF(value, ((Skeleton *)arg1)->commands);
                if (!func_00691C21(bone_index, arg1)) {
                    if (((Skeleton *)arg1)->trace) {
                        OutputDebugStringA((int)"END \n");
                    }
                }
                if (((Skeleton *)arg1)->trace) {
                    OutputDebugStringA((int)"POP \n");
                }
                command.kind = 2;
                command.bone = bone_index;
                value = *(int *)&command;
                func_006998CF(value, ((Skeleton *)arg1)->commands);
                result = 1;
            }
            bone++;
        }
    }
    return result;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00691E1E ff7 func_00691E1E */
void func_00691E1E(float arg0, S_00691E1E_C *arg1)
{
    int local_4i;

    if (arg1) {
        for (local_4i = 0; local_4i < arg1->f10; local_4i++) {
            arg1->f14[local_4i].f0C *= arg0;
        }
    }
}

/* @draft 0x00691E6E ff7 func_00691E6E */
void func_00691E6E(S_00428FFC_mC *arg0)
{
    S_00691E6E_m8 *local_8a;
    int local_4i;

    if (arg0) {
        for (local_4i = 0; local_4i < (int)arg0->f30; local_4i++) {
            local_8a = (S_00691E6E_m8 *)((int)arg0->f68 + local_4i * 100);
            if (local_8a) {
                func_00686C65(local_8a->f14);
                local_8a->f14 = 0;
            }
        }
    }
}

/* @draft 0x00691ECD ff7 func_00691ECD */
void func_00691ECD(S_00691ECD_8 *arg0, S_00428FFC_mC *arg1, int arg2)
{
    S_00428FFC_mC *local_8a;
    int local_4i;

    if (arg0 && arg1) {
        for (local_4i = 0; local_4i < (int)arg1->f30; local_4i++) {
            local_8a = (S_00428FFC_mC *)((int)arg1->f68 + local_4i * 100);
            if (local_8a) {
                func_00693383(1, arg0->f04, local_8a);
            }
        }
    }
}

/* @draft 0x00691F2E ff7 func_00691F2E */
void func_00691F2E(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1)
{
    if (arg0 && arg1) {
        arg0->fC4 = arg1->f5C;
        arg0->fC8 = arg1->f44;
    }
}

/* @draft 0x00691F5D ff7 func_00691F5D */
void func_00691F5D(S_00673C7E_8 *arg0, S_00428FFC_mC *arg1, int *arg2, S_00428FFC_mC *arg3, S_0040AA70_m8 *arg4)
{
    S_00428FFC_mC *local_Cb;
    S_00428FFC_mC *local_8;
    int local_4i;

    if (arg3 && arg2) {
        for (local_4i = 0; local_4i < (int)arg3->f30; local_4i++) {
            local_8 = (S_00428FFC_mC *)((int)arg3->f68 + local_4i * 100);
            if (local_8 && (*(int *)((char *)local_8 + 8) & 2 && *(int *)((char *)local_8 + 16) < (int)arg1)) {
                local_Cb = (S_00428FFC_mC *)arg2[*(int *)((char *)local_8 + 16)];
                func_00691F2E(local_Cb, local_8);
                *(int *)((char *)local_8 + 20) = (int)func_006872AC(arg0, local_Cb, arg4);
            }
        }
    }
}

/* WHAT IT DOES: Makes a skeleton ready to draw.
 * HOW: Uses default options if none are given. Counts the bones without a parent and scales
 * the skeleton. Then it lists the matrix stack commands, a push and a pop for each root with
 * the bones below in between, and loads the model of each part of each bone if the options ask
 * for it.
 * Entry: directory or 0, the skeleton, the options or 0, the graphics object.
 * Exit: the skeleton holds its command list and models. The old directory is set again. */
/* @implements 0x00692002 ff7 func_00692002 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_00692002(int arg0, int arg1, int arg2, int arg3)
{
    S_00428FFC_mC *new_model;
    BonePiece *piece_entry;
    int m;
    char name[200];
    MatrixCommand matrix_command;
    int command_bits;
    char buffer[200];
    int no_parent;
    u8 old_directory[200];
    int i;
    SkeletonBone *each_bone;
    int directory_set;
    int num_roots;
    S_00673C7E_8 defaults;

    if (!arg2) {
        func_00673C7E(&defaults);
        arg2 = (int)&defaults;
    }
    if (arg1) {
        directory_set = 0;
        if (arg0) {
            directory_set = func_0068E8DD((S_0067D642_8 *)(arg2 + 64), (s8 *)arg0, old_directory);
        }
        ((Skeleton *)arg1)->f20 = arg3;
        ((Skeleton *)arg1)->f0C = ((S_00673C7E_8 *)arg2)->f00;
        num_roots = 0;
        each_bone = ((Skeleton *)arg1)->bones;
        for (i = 0; i < ((Skeleton *)arg1)->bone_count; i++) {
            if (each_bone->parent_name) {
                if (!strcmp((char *)each_bone->parent_name, D_009068A0)) {
                    num_roots++;
                }
            } else if (each_bone->parent == -1) {
                num_roots++;
            }
            each_bone++;
        }
        ((Skeleton *)arg1)->root_count = num_roots;
        func_00691E1E(((S_00673C7E_8 *)arg2)->f38, (S_00691E1E_C *)arg1);
        if (((Skeleton *)arg1)->root_count > 0) {
            ((Skeleton *)arg1)->commands = func_006997B0(0);
            if (((Skeleton *)arg1)->commands) {
                num_roots = 0;
                each_bone = ((Skeleton *)arg1)->bones;
                for (i = 0; i < ((Skeleton *)arg1)->bone_count; i++) {
                    no_parent = 0;
                    if (each_bone->parent_name) {
                        if (!strcmp((char *)each_bone->parent_name, D_009068A0)) {
                            no_parent = 1;
                        }
                    } else if (each_bone->parent == -1) {
                        no_parent = 1;
                    }
                    if (no_parent) {
                        if (((Skeleton *)arg1)->trace) {
                            if (each_bone->name) {
                                sprintf((int)buffer, (int)"ROOT CHILD: %d %s \n", i, (int)each_bone->name);
                                OutputDebugStringA((int)buffer);
                            } else {
                                sprintf((int)buffer, (int)"ROOT CHILD: %d \n", i);
                                OutputDebugStringA((int)buffer);
                            }
                        }
                        matrix_command.kind = 1;
                        matrix_command.bone = i;
                        command_bits = *(int *)&matrix_command;
                        func_006998CF(command_bits, ((Skeleton *)arg1)->commands);
                        func_00691C21(i, arg1);
                        matrix_command.kind = 2;
                        matrix_command.bone = i;
                        command_bits = *(int *)&matrix_command;
                        func_006998CF(command_bits, ((Skeleton *)arg1)->commands);
                        num_roots++;
                    }
                    each_bone++;
                }
                each_bone = ((Skeleton *)arg1)->bones;
                for (i = 0; i < ((Skeleton *)arg1)->bone_count; i++) {
                    for (m = 0; m < each_bone->piece_count; m++) {
                        if (each_bone->pieces) {
                            piece_entry = &each_bone->pieces[m];
                            if (each_bone->piece_names) {
                                sprintf((int)name, (int)"%s.%s", (int)each_bone->piece_names[m], (int)D_009068B0);
                                new_model = 0;
                                if (((S_00673C7E_8 *)arg2)->f3C) {
                                    new_model = func_0067412A((S_00673C7E_8 *)arg2, (S_00428FFC_mC *)name, (S_0040AA70_m8 *)arg3);
                                }
                                if (new_model) {
                                    piece_entry->model = new_model;
                                }
                            }
                        }
                    }
                    each_bone++;
                }
            }
        }
        if (arg0 && directory_set) {
            func_0068E8DD((S_0067D642_8 *)(arg2 + 64), (s8 *)old_directory, 0);
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0069250D ff7 func_0069250D */
void func_0069250D(int arg0, S_00428FFC_mC *arg1)
{
    int local_10i;
    S_00428FFC_mC *local_Cd;
    int local_8e;
    S_00428FFC_mC *local_4i;

    if (arg1) {
        local_4i = (S_00428FFC_mC *)*(int *)((char *)arg1 + 20);
        for (local_8e = 0; local_8e < *(int *)((char *)arg1 + 16); local_8e++) {
            if (*(int *)((char *)local_4i + 16) > 0 && *(int *)((char *)local_4i + 24)) {
                local_Cd = (S_00428FFC_mC *)*(int *)((char *)local_4i + 24);
                for (local_10i = 0; local_10i < *(int *)((char *)local_4i + 16); local_10i++) {
                    if (*(int *)((char *)local_Cd + 4) && *(int *)((char *)*(int *)((char *)local_Cd + 4) + 4)) {
                        *(int *)*(int *)((char *)*(int *)((char *)local_Cd + 4) + 4) = arg0;
                    }
                    *(int *)&local_Cd += 8;
                }
            }
            *(int *)&local_4i += 28;
        }
    }
}

/* @draft 0x006925BB ff7 func_006925BB */
int func_006925BB(int arg0, S_006925BB_C *arg1, S_006925BB_10 *arg2)
{
    S_006925BB_mC *local_Cb;
    S_006925BB_m8 *local_8;
    int local_4i;

    local_4i = 0;
    if (arg1 && arg0 < arg1->f10) {
        local_8 = (S_006925BB_m8 *)(arg1->f14 + arg0 * 28);
        if (local_8->f10 > 0) {
            local_Cb = local_8->f18;
            if (local_Cb && local_Cb->f04) {
                arg2->f00 = func_0067C05E(0, local_Cb->f04->f04->f40);
                arg2->f04 = local_Cb->f04->f04->f30;
                local_4i = 1;
            }
        }
    }
    return local_4i;
}

/* @draft 0x00692647 ff7 func_00692647 */
void func_00692647(S_006926B5_8 *arg0)
{
    int local_4i;

    if (arg0) {
        if (arg0->f14) {
            for (local_4i = 0; local_4i < arg0->f0C; local_4i++) {
                func_006956BA((S_00695761_mD0 *)arg0->f14[local_4i]);
            }
            func_0065F610((int)arg0->f14, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x9cf);
        }
        arg0->f14 = 0;
    }
}

/* @draft 0x006926B5 ff7 func_006926B5 */
void func_006926B5(S_006926B5_8 *arg0)
{
    int local_8a;
    int local_4i;

    if (arg0) {
        if (arg0->f20) {
            for (local_8a = 0; local_8a < arg0->f1C; local_8a++) {
                func_00691E6E((S_00428FFC_mC *)arg0->f20[local_8a]);
                func_00697EB6((S_00698728_mCC *)arg0->f20[local_8a]);
            }
            func_0065F610((int)arg0->f20, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x9e5);
        }
        if (arg0->f18) {
            for (local_4i = 0; local_4i < arg0->f0C; local_4i++) {
                func_00687398((S_00428FFC_mC *)arg0->f18[local_4i]);
            }
            func_0065F610((int)arg0->f18, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x9ef);
        }
        func_00692647(arg0);
        if (arg0->f10) {
            for (local_4i = 0; local_4i < arg0->f0C; local_4i++) {
                func_0065F610(arg0->f10[local_4i], "C:\\lib\\src\\polygon\\plytopd.cpp", 0x9f8);
            }
            func_0065F610((int)arg0->f10, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x9fb);
        }
        func_0065F610(arg0->f08, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x9fe);
        func_0065F610((int)arg0->f04, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x9ff);
        func_0065F610((int)arg0->f00, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xa00);
        func_0065F610((int)arg0, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xa02);
    }
}

/* WHAT IT DOES: Reads a resource file that names the parts of one model.
 * HOW: Reads the lines. After the first, three lines each give one file name behind an equals
 * sign, and the next gives the count of textures. One line for each texture follows, with its
 * number in brackets. An empty line or a number out of range there is reported and spoils the
 * file.
 * Entry: directory record, name of the file.
 * Exit: returns the record, or 0 if the file could not be read. */
/* @implements 0x00692856 ff7 func_00692856 */
S_00428FFC_mC *func_00692856(S_0067D642_8 *arg0, S_00428FFC_mC *arg1)
{
    s8 *local_ECe;
    int local_E8;
    int local_E4m;
    S_006AC677_m1C *local_E0k;
    int local_DCo;
    int local_D8j;
    s8 *local_D4;
    int local_D0f;
    S_00692856_mCC *local_CCg;
    int local_C8d[50];

    local_D0f = 1;
    local_CCg = (S_00692856_mCC *)func_0065FA29(1, 36, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xa0d);
    if (local_CCg) {
        local_D0f = 0;
        local_E4m = 0;
        local_E0k = func_006AC677((int)func_0068E9C7, arg0, arg1);
        if (local_E0k) {
            local_E4m++;
            local_D4 = func_006AC93A(local_E4m, local_E0k);
            if (*local_D4) {
                local_DCo = func_006AC4EE(61, local_D4);
                if (local_DCo >= 0) {
                    local_CCg->f00 = func_0065FE14((s8 *)((int)local_D4 + local_DCo + 1));
                }
            }
            local_E4m++;
            local_D4 = func_006AC93A(local_E4m, local_E0k);
            if (*local_D4) {
                local_DCo = func_006AC4EE(61, local_D4);
                if (local_DCo >= 0) {
                    local_CCg->f04 = func_0065FE14((s8 *)((int)local_D4 + local_DCo + 1));
                }
            }
            local_E4m++;
            local_D4 = func_006AC93A(local_E4m, local_E0k);
            if (*local_D4) {
                local_DCo = func_006AC4EE(61, local_D4);
                if (local_DCo >= 0) {
                    local_CCg->f08 = func_0065FE14((s8 *)((int)local_D4 + local_DCo + 1));
                }
            }
            local_E4m++;
            local_D4 = func_006AC93A(local_E4m, local_E0k);
            if (*local_D4) {
                local_DCo = func_006AC4EE(61, local_D4);
                if (local_DCo >= 0) {
                    local_CCg->f0C = (S_00428FFC_mC *)atoi((int)local_D4 + local_DCo + 1);
                }
            }
            local_E4m++;
            if ((int)local_CCg->f0C > 0) {
                local_CCg->f10 = (int *)func_0065FA29((int)local_CCg->f0C, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xa53);
                local_CCg->f14 = func_0065FA29((int)local_CCg->f0C, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xa54);
                local_CCg->f18 = func_0065FA29((int)local_CCg->f0C, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xa55);
                if (local_CCg->f10 && (local_CCg->f14 && local_CCg->f18)) {
                    for (local_D8j = 0; local_D8j < (int)local_CCg->f0C; local_D8j++) {
                        local_D4 = func_006AC93A(local_E4m, local_E0k);
                        if (*local_D4) {
                            local_DCo = func_006AC4EE(61, local_D4);
                            if (local_DCo >= 0) {
                                local_ECe = (s8 *)((int)local_D4 + local_DCo + 1);
                                local_DCo = func_006AC4EE(93, local_D4);
                                if (local_DCo >= 0) {
                                    local_D4[local_DCo] = 0;
                                }
                                local_E8 = 0;
                                local_DCo = func_006AC4EE(91, local_D4);
                                if (local_DCo >= 0) {
                                    local_E8 = atoi((int)local_D4 + local_DCo + 1);
                                }
                                if (local_E8 >= 0 && local_E8 < (int)local_CCg->f0C) {
                                    local_CCg->f10[local_E8] = (int)func_0065FE14(local_ECe);
                                } else {
                                    sprintf((int)local_C8d, (int)"ERROR: ILLEGAL TEXTURE NUMBER %d IN FILE %s \n", local_E8, (int)arg1);
                                    func_006648F0((char *)(int)local_C8d);
                                    local_D0f = 1;
                                    break;
                                }
                            }
                        } else {
                            sprintf((int)local_C8d, (int)"ERROR: MISSING TIM FILE NAME IN FILE %s \n", (int)arg1);
                            func_006648F0((char *)(int)local_C8d);
                            local_D0f = 1;
                            break;
                        }
                        local_E4m++;
                    }
                }
            }
            local_CCg->f1C = 1;
            local_CCg->f20 = func_0065FA29(local_CCg->f1C, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xa95);
            func_006AC62D(local_E0k);
        } else {
            local_D0f = 1;
        }
    }
    if (local_D0f) {
        func_0065F610((int)local_CCg, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xaa1);
        local_CCg = 0;
    }
    return (S_00428FFC_mC *)local_CCg;
}

/* @draft 0x00692DCD ff7 func_00692DCD */
void func_00692DCD(S_00692DCD_8 *arg0)
{
    if (arg0) {
        func_006956BA(arg0->f04);
        func_00687398(arg0->f08);
        func_0065FBC2(12, (int)arg0);
    }
}

/* WHAT IT DOES: Loads the texture file of a model.
 * HOW: The name gets the texture ending unless the options say that it has one. If the options
 * ask for it, the texture is made from a TIM file and saved under that name first. Then the
 * texture file is loaded. A failure is reported.
 * Entry: address of the result, the options, name of the file.
 * Exit: returns the address of the result: an error flag, the TIM image or 0, and the texture. */
/* @implements 0x00692E04 ff7 func_00692E04 */
int func_00692E04(int arg0, S_00673C7E_8 *arg1, S_00428FFC_mC *arg2)
{
    int local_274l[50];
    S_00695761_mD0 *local_1ACh;
    int local_1A8a;
    int local_1A4p;
    S_00695761_mD0 *local_1A0;
    S_00428FFC_mC *local_19Ch;
    S_00428FFC_mC *local_198b;
    int local_194p[50];
    int local_CCg[50];
    S_00428FFC_mC *local_4i;

    if (arg1->f00 & 0x200) {
        local_4i = arg2;
    } else {
        local_4i = (S_00428FFC_mC *)(int)local_CCg;
        func_0067E201(arg2, (s8 *)(int)local_194p);
        sprintf((int)local_CCg, (int)D_0090700C, (int)local_194p, (int)"TEX");
    }
    func_0065FBC2(12, (int)&local_1A4p);
    local_1A8a = 0;
    if (arg1->f08) {
        local_198b = 0;
        local_1ACh = func_00695C58(arg2);
        if (local_1ACh) {
            local_1ACh->f34 = 1;
            if (arg1->f00 & 0x10) {
                local_1ACh->f34 = 0;
            }
            local_1ACh->f30 = arg1->f50;
            *(Colour *)&local_1ACh->f40 = *(Colour *)&arg1->f54;
            local_198b = func_00697580((S_00695D52_18 *)local_1ACh, arg2);
            if (arg1->f00 & 0x20) {
                local_198b->fCC = 1;
            }
            if (!func_00687798(local_4i, local_198b)) {
                local_1A8a = 1;
            }
            func_00687398(local_198b);
            local_198b = 0;
            local_198b = func_0068760D((S_0067D642_8 *)((int)arg1 + 64), local_4i);
            local_1A0 = local_1ACh;
            local_19Ch = local_198b;
        } else {
            local_1A8a = 1;
        }
        local_1A4p = local_1A8a;
    } else {
        local_1A0 = 0;
        local_19Ch = func_0068760D((S_0067D642_8 *)((int)arg1 + 64), local_4i);
        if (local_19Ch) {
            local_1A4p = 0;
        } else {
            local_1A4p = 1;
        }
    }
    if (local_1A4p) {
        sprintf((int)local_274l, (int)"ERROR: COULD NOT LOAD TEXTURE DATA FILE %s\n", (int)arg2);
        func_006648F0((char *)(int)local_274l);
    }
    *(Block12 *)arg0 = *(Block12 *)&local_1A4p;
    return arg0;
}

/* @draft 0x00693045 ff7 func_00693045 */
int func_00693045(S_00673C7E_8 *arg0, int arg1, S_006926B5_8 *arg2)
{
    int local_1C8f[3];
    int local_1BCf;
    S_00695761_mD0 *local_1B8d;
    S_00428FFC_mC *local_1B4a;
    int local_1B0c;
    S_00428FFC_mC *local_1ACc;
    int local_1A8p;
    S_00695761_mD0 *local_1A4o;
    S_00428FFC_mC *local_1A0l;
    int local_19Cf;
    int local_198o;
    int local_194a[50];
    int local_CCg[50];
    S_00428FFC_mC *local_4i;

    local_19Cf = 1;
    if (arg2) {
        local_19Cf = 0;
        local_4i = (S_00428FFC_mC *)(int)local_CCg;
        if (!local_19Cf) {
            for (local_198o = 0; local_198o < arg2->f0C; local_198o++) {
                *(Block12 *)&local_1BCf = *(Block12 *)func_00692E04((int)local_1C8f, arg0, (S_00428FFC_mC *)arg2->f10[local_198o]);
                local_1A8p = local_1BCf;
                local_1A4o = local_1B8d;
                local_1A0l = local_1B4a;
                if (local_1A8p) {
                    local_19Cf = 1;
                    break;
                }
                arg2->f14[local_198o] = (int)local_1A4o;
                arg2->f18[local_198o] = (int)local_1A0l;
            }
        }
        if (!local_19Cf) {
            func_0067E201(arg2->f00, (s8 *)(int)local_194a);
            sprintf((int)local_CCg, (int)D_00907040, (int)local_194a, (int)D_009068AC);
            local_1B0c = 0;
            if (arg0->f00 & 0x20000) {
                local_1B0c = 1;
            }
            if (arg0->f08) {
                local_1ACc = func_00690499(local_1B0c, 0x3f800000, arg2, 1, arg2->f04, arg2->f00, local_4i);
            } else {
                local_1ACc = func_00698728((S_0067D642_8 *)((int)arg0 + 64), 0, local_4i);
            }
            func_00692647(arg2);
            ((int (*)(int, int))func_0069964F)(arg1, (int)local_1ACc);
            if (local_1ACc) {
                *arg2->f20 = (int)local_1ACc;
            } else {
                local_19Cf = 1;
            }
        }
    }
    return !local_19Cf;
}

/* @draft 0x00693261 ff7 func_00693261 */
void func_00693261(int arg0, int arg1, S_00693261_10 *arg2, S_00693261_14 *arg3)
{
    int local_2C;
    u8 *local_28i;
    int local_24f;
    int local_20d;
    int local_1Ch;
    int local_18c;
    int local_14a;
    s16 *local_10n;
    s16 *local_Ck;
    int local_8i[2];

    if (arg2 && (arg2->f68 == 1 && arg3)) {
        local_8i[1] = (int)func_00675C8B();
        local_20d = arg3->f08 / 2;
        local_28i = arg2->fD4;
        local_Ck = arg3->f0C;
        *(int *)&local_Ck += (arg1 * local_20d + arg0) * 2;
        for (local_1Ch = 0; local_1Ch < arg2->f40; local_1Ch++) {
            local_10n = local_Ck;
            for (local_14a = 0; local_14a < arg2->f3C; local_14a++) {
                local_18c = *local_28i;
                local_28i++;
                local_2C = func_00685BA4(local_18c, (S_006854F2_1C *)((int)arg2 + 60));
                local_8i[0] = local_2C;
                if (*(int *)((char *)local_8i + 3) & 0xff) {
                    local_24f = func_006859E1(local_8i[0], (S_0040AA70_m8 *)local_8i[1]);
                    *local_10n = local_24f;
                }
                local_10n++;
            }
            *(int *)&local_Ck += local_20d * 2;
        }
    }
}

/* @draft 0x00693383 ff7 func_00693383 */
void func_00693383(int arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2)
{
    S_006ACB60_8 *local_4i;

    if (arg2) {
        if ((int)arg1 != 6) {
            arg2->f44 = arg1;
        } else {
            arg1 = arg2->f44;
        }
        *(int *)((char *)arg2 + 12) |= 0x400;
        *(int *)((char *)arg2 + 8) |= 0x400;
        switch ((int)arg1) {
        case 0:
            arg2->f5C = (S_00428FFC_mC *)128;
            arg2->f34 = (S_00428FFC_mC *)5;
            arg2->f38 = (S_00428FFC_mC *)5;
            arg2->f38 = (S_00428FFC_mC *)6;
            break;
        case 1:
            arg2->f5C = (S_00428FFC_mC *)128;
            arg2->f34 = (S_00428FFC_mC *)5;
            arg2->f38 = (S_00428FFC_mC *)2;
            break;
        case 2:
            arg2->f5C = (S_00428FFC_mC *)255;
            arg2->f34 = (S_00428FFC_mC *)4;
            arg2->f38 = (S_00428FFC_mC *)2;
            break;
        case 3:
            arg2->f5C = (S_00428FFC_mC *)64;
            arg2->f34 = (S_00428FFC_mC *)5;
            arg2->f38 = (S_00428FFC_mC *)2;
            break;
        default:
            *(int *)((char *)arg2 + 12) &= ~0x400;
            *(int *)((char *)arg2 + 8) &= ~0x400;
            arg2->f5C = (S_00428FFC_mC *)255;
            arg2->f34 = (S_00428FFC_mC *)2;
            arg2->f38 = (S_00428FFC_mC *)1;
        }
        if (arg0 && (int)arg1 != 4) {
            local_4i = func_006ACBA7(arg1, func_00675C8B());
            if (local_4i) {
                func_006ACB60(local_4i, arg2);
            } else {
                func_006648F0("BLEND MODE NOT FOUND \n");
            }
        }
    }
}

/* WHAT IT DOES: Makes the drawing state that goes with a polygon file's material.
 * HOW: Sets the blend mode from the material's flags, the shading by the kind of face, and for
 *      a face with texture the texture page values. Each empty if (0) is a test the compiler
 *      left out: no code of it is left, only a gap in the order the registers are used.
 * Entry: the material.
 * Exit: returns the state, or 0 if there is none. */
/* @implements 0x00693508 ff7 func_00693508 */
S_00428FFC_mC *func_00693508(int *arg0)
{
    int local_Cb;
    int local_8;
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (arg0) {
        local_4i = func_00679874();
        if (local_4i) {
            local_8 = 0x20002;
            *(int *)((char *)local_4i + 12) = local_8;
            local_4i->f08 = 0.0f;
            local_Cb = 4;
            if (arg0[2] & 4) {
                local_Cb = (arg0[2] & 0x38) >> 3;
            }
            func_00693383(0, (S_00428FFC_mC *)local_Cb, local_4i);
            switch ((u32)*arg0) {
            case 0:
                *(int *)((char *)local_4i + 8) |= 0x20000;
                local_4i->f24 = 1e-45f;
                break;
            case 1:
                *(int *)((char *)local_4i + 8) |= 0x20000;
                local_4i->f24 = 3e-45f;
                break;
            case 2:
                *(int *)((char *)local_4i + 8) |= 0x20000;
                local_4i->f24 = 1e-45f;
                break;
            case 3:
                *(int *)((char *)local_4i + 8) |= 0x20000;
                local_4i->f24 = 1e-45f;
                break;
            case 4:
                *(int *)((char *)local_4i + 8) |= 0x20000;
                local_4i->f24 = 3e-45f;
            }
            switch (*arg0) {
            case 0:
                break;
            case 2:
            case 3:
            case 4:
                *(int *)((char *)local_4i + 8) |= 2;
                *(int *)((char *)local_4i + 16) = arg0[10];
                local_4i->f14 = 0.0f;
                *(int *)((char *)local_4i + 24) = arg0[19];
                *(int *)((char *)local_4i + 28) = arg0[20];
                local_4i->f20 = (S_00428FFC_mC *)arg0[21];
                if (0) {
                    /* left out by the compiler */
                }
                if (0) {
                    /* left out by the compiler */
                }
                *(int *)((char *)local_4i + 8) |= 4;
                *(int *)((char *)local_4i + 8) |= 8;
            }
            local_4i->f2C = 0.0f;
            local_4i->f30 = 0;
            if (0) {
                /* left out by the compiler */
            }
            if (0) {
                /* left out by the compiler */
            }
            *(int *)((char *)local_4i + 8) |= 0x200;
            *(int *)((char *)local_4i + 8) |= 0x8000;
            *(int *)((char *)local_4i + 8) |= 0x10000;
            if (arg0[2] & 2) {
                *(int *)((char *)local_4i + 8) |= 0x4000;
            }
            *(int *)((char *)local_4i + 40) = -1;
        }
    }
    return local_4i;
}

/* @draft 0x00693738 ff7 func_00693738 */
int func_00693738(int arg0, int arg1)
{
    return arg0 == arg1;
}

/* @draft 0x0069374A ff7 func_0069374A */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0069374A(int arg0, S_005F42BB_m4 *arg1, S_005F42BB_m4 *arg2, S_00428FFC_mC *arg3, S_00428FFC_mC *arg4, int arg5, int *arg6, S_00698728_mCC *arg7)
{
    S_0068ECF8_1C *local_100n;
    int local_FCe;
    int local_F8b;
    S_0069374A_mF4 *local_F4o;
    S_0069374A_mF0 *local_F0o;
    int local_ECc;
    int local_E8m;
    int local_E4m[14];
    int local_ACb;
    S_00428FFC_mC *local_A8o;
    int local_A4l;
    int local_A0m;
    int *local_9Cf;
    int *local_98p;
    int *local_94p;
    int *local_90a;
    int local_8Ca;
    int local_88n;
    int local_84o;
    int *local_80p;
    int local_7Cp;
    int local_78m;
    int local_74n[25];
    int local_10l;
    int local_Ck;
    S_00428FFC_mC *local_8i;
    S_00428FFC_mC *local_4i;

    local_7Cp = 0;
    local_4i = func_006997B0(0);
    local_10l = 0;
    for (local_84o = 0; local_84o < 5; local_84o++) {
        for (local_Ck = 0; local_Ck < 5; local_Ck++) {
            local_8i = func_006997B0(0);
            *(int *)((char *)local_74n + local_84o * 20 + local_Ck * 4) = (int)local_8i;
        }
    }
    local_80p = arg6;
    for (local_78m = 0; local_78m < (int)arg3; local_78m++) {
        local_88n = local_78m;
        local_84o = *local_80p;
        local_Ck = local_80p[1];
        local_8i = (S_00428FFC_mC *)*(int *)((char *)local_74n + local_84o * 20 + local_Ck * 4);
        func_006998CF(local_88n, local_8i);
        local_80p += 22;
    }
    for (local_84o = 0; local_84o < 5; local_84o++) {
        for (local_Ck = 0; local_Ck < 5; local_Ck++) {
            local_8i = (S_00428FFC_mC *)*(int *)((char *)local_74n + local_84o * 20 + local_Ck * 4);
            if (local_8i) {
                local_8Ca = func_0069984D(local_8i);
                if (local_8Ca > 0) {
                    local_90a = (int *)func_00699ACB(0, 4, local_8i);
                    if (local_90a) {
                        local_A0m = 0;
                        local_78m = local_90a[local_A0m];
                        local_80p = (int *)((int)arg6 + local_78m * 88);
                        if (local_80p[9]) {
                            local_A4l = 0;
                            for (local_A0m = 0; local_A0m < local_8Ca; local_A0m++) {
                                local_80p = (int *)((int)arg6 + local_90a[local_A0m] * 88);
                                if (local_80p[10] > local_A4l) {
                                    local_A4l = local_80p[10];
                                }
                            }
                            local_A4l++;
                            local_9Cf = (int *)func_0065FA29(local_A4l, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xd3b);
                            local_94p = (int *)func_0065FA29(local_A4l, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xd3c);
                            if (local_9Cf && local_94p) {
                                for (local_A0m = 0; local_A0m < local_8Ca; local_A0m++) {
                                    local_78m = local_90a[local_A0m];
                                    local_80p = (int *)((int)arg6 + local_78m * 88);
                                    local_9Cf[local_80p[10]]++;
                                }
                                for (local_A0m = 0; local_A0m < local_A4l; local_A0m++) {
                                    local_94p[local_A0m] = (int)func_0065FA29(local_9Cf[local_A0m], 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xd4c);
                                    local_9Cf[local_A0m] = 0;
                                }
                                for (local_A0m = 0; local_A0m < local_8Ca; local_A0m++) {
                                    local_78m = local_90a[local_A0m];
                                    local_80p = (int *)((int)arg6 + local_78m * 88);
                                    *(int *)((char *)local_94p[local_80p[10]] + local_9Cf[local_80p[10]] * 4) = local_78m;
                                    local_9Cf[local_80p[10]]++;
                                }
                            }
                            func_0065F610((int)local_90a, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xd5c);
                        } else {
                            local_A4l = 1;
                            local_9Cf = (int *)func_0065FA29(local_A4l, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xd62);
                            local_94p = (int *)func_0065FA29(local_A4l, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xd63);
                            if (local_9Cf && local_94p) {
                                *local_9Cf = local_8Ca;
                                *local_94p = (int)local_90a;
                            }
                        }
                        if (local_9Cf && local_94p) {
                            for (local_A0m = 0; local_A0m < local_A4l; local_A0m++) {
                                local_ACb = local_9Cf[local_A0m];
                                local_98p = (int *)local_94p[local_A0m];
                                if (local_ACb > 0 && local_98p) {
                                    local_78m = *local_98p;
                                    local_80p = (int *)((int)arg6 + local_78m * 88);
                                    local_ECc = 0;
                                    for (local_E8m = 0; local_E8m < local_ACb; local_E8m++) {
                                        local_78m = local_98p[local_E8m];
                                        local_F4o = (S_0069374A_mF4 *)((int)arg4 + local_78m * 56);
                                        if (local_F4o->f08) {
                                            if (local_F4o->f00) {
                                                local_ECc += 2;
                                            } else {
                                                local_ECc++;
                                            }
                                        }
                                    }
                                    local_F0o = (S_0069374A_mF0 *)(int)local_E4m;
                                    memset((char *)local_F0o, 0, 56);
                                    if (arg7->f7C) {
                                        local_F0o->f00 = local_84o;
                                        local_F0o->f04 = (S_00428FFC_mC *)*(int *)((char *)arg7->f7C->f14 + 8);
                                        local_F0o->f08 = local_ECc;
                                        local_F0o->f0C = (S_00428FFC_mC *)*(int *)((char *)arg7->f7C->f00 + 8);
                                        local_F0o->f10 = local_F0o->f08 * 3;
                                        local_F0o->f2C = (S_00428FFC_mC *)*(int *)((char *)arg7->f7C->f0C + 8);
                                        local_F0o->f30 = local_80p[9];
                                        local_F0o->f34 = (S_00428FFC_mC *)local_80p[10];
                                        func_00698300((int)local_F0o, arg7);
                                    }
                                    local_A8o = func_00693508(local_80p);
                                    if (local_A8o) {
                                        func_006982AA(local_A8o, arg7);
                                        local_F8b = 0;
                                        for (local_FCe = 0; local_FCe < local_ACb; local_FCe++) {
                                            local_78m = local_98p[local_FCe];
                                            local_80p = (int *)((int)arg6 + local_78m * 88);
                                            local_100n = (S_0068ECF8_1C *)((int)arg4 + local_78m * 56);
                                            if (local_100n->f08) {
                                                func_0068ECF8(local_F8b, 0, arg1, (int)arg2, local_80p, local_100n, arg7);
                                                local_F8b++;
                                                if (local_100n->f00) {
                                                    func_0068ECF8(local_F8b, 1, arg1, (int)arg2, local_80p, local_100n, arg7);
                                                    local_F8b++;
                                                }
                                            }
                                        }
                                        func_00679856((int)local_A8o);
                                    }
                                }
                            }
                        }
                        if (local_94p) {
                            for (local_A0m = 0; local_A0m < local_A4l; local_A0m++) {
                                func_0065F610(local_94p[local_A0m], "C:\\lib\\src\\polygon\\plytopd.cpp", 0xde1);
                            }
                        }
                        func_0065F610((int)local_9Cf, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xde5);
                        func_0065F610((int)local_94p, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xde6);
                    }
                }
            }
        }
    }
    for (local_84o = 0; local_84o < 5; local_84o++) {
        for (local_Ck = 0; local_Ck < 5; local_Ck++) {
            local_8i = (S_00428FFC_mC *)*(int *)((char *)local_74n + local_84o * 20 + local_Ck * 4);
            func_006997EA((S_00699940_C *)local_8i);
        }
    }
    func_006997EA((S_00699940_C *)local_4i);
    func_0065F610(local_10l, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xdf8);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00694048 ff7 func_00694048 */
void func_00694048(S_00694048_8 *arg0)
{
    func_0065FBC2(116, (int)arg0);
    arg0->f00 = 0;
    arg0->f04 = 0;
    arg0->f08 = 0;
    arg0->f0C = 0;
    arg0->f10 = 0;
    arg0->f14 = 0;
    arg0->f18 = 0;
    arg0->f1C = 0x3f800000;
    arg0->f20 = 0x3f800000;
    arg0->f24 = 0x3f800000;
    arg0->f28 = 0x3f800000;
    func_0066BF60((S_005EF440_m4 *)((int)arg0 + 44));
}

/* @draft 0x006940D7 ff7 func_006940D7 */
void func_006940D7(S_006940D7_8 *arg0)
{
    if (arg0) {
        if (arg0->f34) {
            func_0069058E(arg0->f34);
        }
        if (arg0->fB4) {
            func_006913EE(arg0->fB4);
        }
        func_0065F610((int)arg0, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xe21);
    }
}

/* @draft 0x0069412E ff7 func_0069412E */
S_0069412E_m4 *func_0069412E(int arg0, S_006945BB_m4 *arg1, S_00428FFC_mC *arg2, S_0040AA70_m8 *arg3)
{
    S_0069412E_m4 *local_4i;

    local_4i = (S_0069412E_m4 *)func_0065FA29(1, 228, "C:\\lib\\src\\polygon\\plytopd.cpp", 0xe29);
    if (local_4i) {
        local_4i->f00 = 1;
        local_4i->f04 = 0;
        local_4i->f08 = 0;
        local_4i->f0C = 1;
        local_4i->f28 = 1;
        local_4i->f10 = 1;
        local_4i->f14 = 1;
        local_4i->f1C = 1;
        if (arg0 <= 0) {
            arg0 = 1;
        }
        local_4i->f2C = arg0;
        local_4i->f30 = 0x3f800000;
        local_4i->f34 = 0;
        func_00694048((S_00694048_8 *)((int)local_4i + 56));
        local_4i->fB0 = arg1;
        local_4i->fB4 = arg2;
        local_4i->fB8 = arg3;
        ((int (*)(double, int))func_0065FF27)(arg3->f30 / (float)local_4i->f2C, (int)local_4i + 188);
        func_0065FE40((int)local_4i + 196);
        func_0065FE55((int)local_4i + 188, (int)local_4i + 196);
        func_0067D5E6(0, (int *)((int)local_4i + 212));
    }
    return local_4i;
}

/* @draft 0x00694270 ff7 func_00694270 */
void func_00694270(S_0069412E_m4 *arg0)
{
    if (arg0) {
        arg0->f20 = arg0->f04;
        arg0->f14 = arg0->f1C;
    }
}

/* WHAT IT DOES: Moves a running animation on to the frame that is due.
 * HOW: Compares the clock with the time of the next frame. A frame that is due is counted.
 * With catch-up on, all frames that are due are counted, but if the clock is too far ahead the
 * time is set to now. At the end the animation holds its last frame, starts again, counts a
 * repeat down or calls its own routine; if none of these is set its model is switched off.
 * Entry: the time now or 0 to read the clock, the animation.
 * Exit: the frame number is changed and the frame is set up. */
/* @implements 0x00694293 ff7 func_00694293 */
void func_00694293(S_0065FE93_8 *arg0, S_00694293_C *arg1)
{
    int local_1Cg[2];
    int local_14c;
    int local_10a[2];
    S_0065FE93_8 *local_8g;
    int local_4i;

    local_4i = 0;
    if (arg1 && arg1->f00) {
        if (arg0) {
            local_8g = arg0;
        } else {
            local_8g = (S_0065FE93_8 *)(int)local_10a;
            func_0065FE40((int)local_8g);
        }
        if (func_0065FE93(local_8g, (S_0065FE93_C *)((int)arg1 + 196)) >= 0) {
            func_0065FE55((int)arg1 + 188, (int)arg1 + 196);
            if (arg1->f28) {
                local_14c = 1;
                if (!arg1->f24) {
                    arg1->f20 += arg1->f0C;
                }
                func_0065FE70((int)local_8g, (int)arg1 + 196, (int)local_1Cg);
                if ((float)(u32)local_1Cg[0] > func_00675C8B()->f30) {
                    local_14c = 0;
                    *(Block8 *)((char *)arg1 + 196) = *(Block8 *)arg0;
                    func_0065FE55((int)arg1 + 188, (int)arg1 + 196);
                }
                if (local_14c) {
                    while (func_0065FE93(local_8g, (S_0065FE93_C *)((int)arg1 + 196)) >= 0) {
                        func_0065FE55((int)arg1 + 188, (int)arg1 + 196);
                        if (!arg1->f24) {
                            arg1->f20 += arg1->f0C;
                        } else {
                            break;
                        }
                    }
                }
            } else {
                if (func_0065FE93(local_8g, (S_0065FE93_C *)((int)arg1 + 196)) >= 0) {
                    *(Block8 *)((char *)arg1 + 196) = *(Block8 *)arg0;
                    func_0065FE55((int)arg1 + 188, (int)arg1 + 196);
                }
                if (!arg1->f24) {
                    arg1->f20 += arg1->f0C;
                }
            }
            if (arg1->f20 >= arg1->f08) {
                if (arg1->f18) {
                    arg1->f20 = arg1->f08 - 1;
                    local_4i = 1;
                } else {
                    arg1->f20 = arg1->f04;
                    if (arg1->f10) {
                        local_4i = 1;
                    } else if (arg1->f14 > 0) {
                        arg1->f14--;
                        local_4i = 1;
                    } else if (arg1->fD0) {
                        local_4i = ((int (*)(int))arg1->fD0)((int)arg1);
                    } else {
                        func_0069250D(0, arg1->fB4);
                    }
                }
            } else {
                local_4i = 1;
            }
        } else {
            local_4i = 1;
        }
        if (local_4i) {
            func_0068376A(arg1->f20, arg1->f34, (S_0068376A_10 *)((int)arg1 + 56), arg1->fB4, arg1->fB8);
        }
    }
}

/* @draft 0x0069456D ff7 func_0069456D */
void func_0069456D(int arg0, S_006908CE_m8 *arg1, S_0069412E_m4 *arg2)
{
    if (arg1 && arg2) {
        arg2->f34 = arg1;
        arg2->f04 = 0;
        arg2->f08 = arg1->f04;
        arg2->f10 = 1;
        arg2->f14 = 1;
        arg2->f1C = 1;
    }
}

/* @draft 0x006945BB ff7 func_006945BB */
void func_006945BB(int arg0, int arg1, int arg2, S_0069412E_m4 *arg3)
{
    int local_268i[50];
    int local_1A0b;
    int local_19Ci[50];
    S_006908CE_m8 *local_D4j;
    int local_D0i[50];
    S_00428FFC_mC *local_8g;
    S_006945BB_m4 *local_4i;

    if (arg3) {
        local_4i = arg3->fB0;
        if (local_4i) {
            if (arg1) {
                arg3->fAC += arg1;
                if (arg3->fAC < 0) {
                    arg3->fAC += local_4i->f14;
                }
                if (arg3->fAC >= local_4i->f14) {
                    arg3->fAC -= local_4i->f14;
                }
            } else {
                arg3->fAC = arg0;
                if (arg3->fAC < 0) {
                    arg3->fAC = 0;
                }
                if (arg3->fAC >= local_4i->f14) {
                    arg3->fAC = 0;
                }
            }
            if (arg3->fB0->f18) {
                local_8g = (S_00428FFC_mC *)local_4i->f18[arg3->fAC];
                if (local_8g) {
                    if (arg3->f34) {
                        func_0069058E((S_00428FFC_mC *)arg3->f34);
                        arg3->f34 = 0;
                    }
                    local_1A0b = 0;
                    if (local_4i->f08) {
                        local_1A0b = func_0068E7FC(local_4i->f08, (u8 *)(int)local_268i);
                    }
                    func_0067E201(local_8g, (s8 *)(int)local_D0i);
                    sprintf((int)local_19Ci, (int)D_009071E0, (int)local_D0i, (int)D_009068A8);
                    if (func_00690C4C(local_8g, (S_00428FFC_mC *)(int)local_19Ci)) {
                        local_D4j = func_006908CE((S_0067D642_8 *)((int)arg3 + 212), (S_00428FFC_mC *)(int)local_19Ci);
                        if (local_D4j) {
                            arg3->f34 = local_D4j;
                            arg3->f08 = local_D4j->f04;
                            func_00694270(arg3);
                            ((int (*)(int, int))func_00690B12)(arg3->f30, (int)local_D4j);
                            if (arg2) {
                                func_006842C2((S_00428FFC_mC *)arg3->f34, arg3->fB4);
                            }
                        }
                    }
                    if (local_4i->f08 && local_1A0b) {
                        func_0068E7FC((s8 *)(int)local_268i, 0);
                    }
                }
            }
        }
    }
}

/* @draft 0x0069480D ff7 func_0069480D */
void func_0069480D(S_0069480D_8 *arg0, S_006949A7_C *arg1)
{
    if (arg1) {
        arg1->f3C += arg0->f00;
        arg1->f40 += arg0->f04;
        arg1->f44 += arg0->f08;
    }
}

/* @draft 0x0069484D ff7 func_0069484D */
float func_0069484D(S_006949A7_C *arg0)
{
    float local_4i;

    local_4i = 0.0f;
    if (arg0) {
        *(int *)&local_4i = arg0->f48;
    }
    return local_4i;
}

/* @draft 0x0069486E ff7 func_0069486E */
float func_0069486E(S_006949A7_C *arg0)
{
    float local_4i;

    local_4i = 0.0f;
    if (arg0) {
        *(int *)&local_4i = arg0->f4C;
    }
    return local_4i;
}

/* @draft 0x0069488F ff7 func_0069488F */
float func_0069488F(S_006949A7_C *arg0)
{
    float local_4i;

    local_4i = 0.0f;
    if (arg0) {
        *(int *)&local_4i = arg0->f50;
    }
    return local_4i;
}

/* @draft 0x006948B0 ff7 func_006948B0 */
float func_006948B0(int arg0, S_006949A7_C *arg1)
{
    float local_4i;

    local_4i = 0.0f;
    if (arg1) {
        switch (arg0) {
        case 0:
            *(int *)&local_4i = arg1->f48;
            break;
        case 1:
            *(int *)&local_4i = arg1->f4C;
            break;
        case 2:
            *(int *)&local_4i = arg1->f50;
        }
    }
    return local_4i;
}

/* @draft 0x00694903 ff7 func_00694903 */
void func_00694903(int arg0, S_006949A7_C *arg1)
{
    if (arg1) {
        arg1->f48 = arg0;
    }
}

/* @draft 0x00694917 ff7 func_00694917 */
void func_00694917(int arg0, S_006949A7_C *arg1)
{
    if (arg1) {
        arg1->f4C = arg0;
    }
}

/* @draft 0x0069492B ff7 func_0069492B */
void func_0069492B(int arg0, S_006949A7_C *arg1)
{
    if (arg1) {
        arg1->f50 = arg0;
    }
}

/* @draft 0x0069493F ff7 func_0069493F */
void func_0069493F(int arg0, int arg1, S_006949A7_C *arg2)
{
    if (arg2) {
        switch (arg0) {
        case 0:
            arg2->f48 = arg1;
            break;
        case 1:
            arg2->f4C = arg1;
            break;
        case 2:
            arg2->f50 = arg1;
        }
    }
}

/* @draft 0x00694986 ff7 func_00694986 */
float func_00694986(S_006949A7_C *arg0)
{
    float local_4i;

    local_4i = 1.0f;
    if (arg0) {
        *(int *)&local_4i = arg0->f60;
    }
    return local_4i;
}

/* @draft 0x006949A7 ff7 func_006949A7 */
void func_006949A7(int arg0, S_006949A7_C *arg1)
{
    if (arg1) {
        arg1->f60 = arg0;
        if (arg0 == 0x3f800000) {
            arg1->f38 &= ~0x40;
        } else {
            arg1->f38 |= 0x40;
        }
    }
}

/* @draft 0x006949E2 ff7 func_006949E2 */
S_00428FFC_mC *func_006949E2(S_006945BB_m4 *arg0, S_00673C7E_8 *arg1, S_0040AA70_m8 *arg2)
{
    int local_8a;
    S_00428FFC_mC *local_4i;

    local_8a = 0;
    local_4i = (S_00428FFC_mC *)func_006915E1((int)arg1 + 64, local_8a, arg0->f00);
    if (local_4i) {
        func_00692002(arg0->f04, (int)local_4i, (int)arg1, (int)arg2);
        func_0069250D(1, local_4i);
    }
    return local_4i;
}

/* @draft 0x00694A41 ff7 func_00694A41 */
void func_00694A41(S_00694A41_8 *arg0)
{
    if (arg0) {
        func_006940D7(arg0->f20);
        func_0065F610(arg0->f00, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1001);
        func_0065F610(arg0->f04, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1002);
        func_0065F610(arg0->f08, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1003);
        func_0065F610(arg0->f0C, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1004);
        func_0065F610(arg0->f18, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1005);
        func_0068E0AA(arg0->f1C);
        func_0065F610((int)arg0, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1008);
    }
}

/* @draft 0x00694B00 ff7 func_00694B00 */
S_00428FFC_mC *func_00694B00(void)
{
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 36, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1010);
    return local_4i;
}

/* @draft 0x00694B24 ff7 func_00694B24 */
void func_00694B24(S_00694B24_8 *arg0)
{
    int local_4i;

    if (arg0) {
        if (arg0->f08) {
            for (local_4i = 0; local_4i < arg0->f04; local_4i++) {
                func_00694A41((S_00694A41_8 *)arg0->f08[local_4i]);
            }
            func_0065F610((int)arg0->f08, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1028);
        }
        func_0065F610((int)arg0, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x102b);
    }
}

/* WHAT IT DOES: Reads the text file that lists the animations of a model.
 * HOW: Each entry has five lines: four texts and a number. They are kept, and the last two
 * texts make a search path. The files found with it are put in a list.
 * Entry: name of the file.
 * Exit: returns the list, or 0 if the file could not be read. */
/* @implements 0x00694B9E ff7 func_00694B9E */
S_00428FFC_mC *func_00694B9E(S_00428FFC_mC *arg0)
{
    S_0068E54E_C *local_E0o;
    int local_DCp[50];
    S_00694B9E_m14 *local_14d;
    int local_10c;
    int local_Ch;
    S_006AC677_m1C *local_8g;
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    local_8g = func_006AC88E(0, arg0);
    if (local_8g) {
        local_Ch = 0;
        local_4i = func_0065FA29(1, 12, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x103c);
        if (local_4i) {
            *(int *)((char *)local_4i + 4) = local_8g->f00 / 5;
            if (*(int *)((char *)local_4i + 4) > 0) {
                *(int *)((char *)local_4i + 8) = (int)func_0065FA29(*(int *)((char *)local_4i + 4), 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1042);
                if (*(int *)((char *)local_4i + 8)) {
                    for (local_10c = 0; local_10c < *(int *)((char *)local_4i + 4); local_10c++) {
                        local_14d = (S_00694B9E_m14 *)func_00694B00();
                        if (local_14d) {
                            *(int *)((char *)*(int *)((char *)local_4i + 8) + local_10c * 4) = (int)local_14d;
                            local_14d->f00 = func_0065FE14(func_006AC93A(local_Ch, local_8g));
                            local_Ch++;
                            local_14d->f04 = func_0065FE14(func_006AC93A(local_Ch, local_8g));
                            local_Ch++;
                            local_14d->f08 = func_0065FE14(func_006AC93A(local_Ch, local_8g));
                            local_Ch++;
                            local_14d->f0C = func_0065FE14(func_006AC93A(local_Ch, local_8g));
                            local_Ch++;
                            local_14d->f10 = (S_00428FFC_mC *)atoi((int)func_006AC93A(local_Ch, local_8g));
                            local_Ch++;
                            sprintf((int)local_DCp, (int)D_00907348, (int)local_14d->f08, (int)local_14d->f0C);
                            local_E0o = (S_0068E54E_C *)func_0068E2DC(0, (char *)(int)local_DCp);
                            if (local_E0o) {
                                if (local_E0o->f00 > 0) {
                                    local_14d->f14 = local_E0o->f00;
                                    local_14d->f18 = func_0065FA29(local_E0o->f00, 4, "C:\\lib\\src\\polygon\\plytopd.cpp", 0x1066);
                                    local_14d->f1C = local_E0o;
                                    func_0068E67B(local_E0o);
                                    func_0068E54E((int *)local_14d->f18, local_E0o);
                                } else {
                                    func_0068E0AA((S_00428FFC_mC *)local_E0o);
                                }
                            }
                        }
                    }
                }
            }
        }
        func_006AC62D(local_8g);
    }
    return local_4i;
}

/* @draft 0x00694E22 ff7 func_00694E22 */
void func_00694E22(int arg0, S_00694E22_C *arg1)
{
    if (arg1) {
        arg1->f00 += arg0;
        if (arg1->f00 < 0) {
            arg1->f00 += arg1->f04;
        }
        if (arg1->f00 >= arg1->f04) {
            arg1->f00 -= arg1->f04;
        }
    }
}

/* @draft 0x00694E6F ff7 func_00694E6F */
void func_00694E6F(int arg0, int arg1, int arg2, int arg3, int arg4, S_00694E6F_1C *arg5)
{
    int local_E8b;
    int local_E4p;
    s8 local_E0n;
    int local_DCo;
    int local_D8i[50];
    int local_10;
    S_00694E6F_mC *local_Ci;
    S_00694E6F_m8 *local_8h;
    int local_4i;

    if (arg5) {
        local_4i = arg5->f00;
        if (local_4i >= 0 && local_4i < arg5->f04) {
            local_Ci = (S_00694E6F_mC *)arg5->f08[local_4i];
            if (local_Ci) {
                local_8h = local_Ci->f20;
                if (arg4) {
                    local_10 = 0;
                    local_E8b = 0;
                    local_E4p = 0;
                    local_DCo = (int)D_00DA433C;
                    if (local_8h) {
                        local_10 = local_8h->f08;
                        local_E8b = local_8h->f20;
                        local_E4p = local_8h->f2C;
                        local_DCo = local_Ci->f18[local_8h->fAC];
                    }
                    if (arg0) {
                        local_E0n = 67;
                    } else {
                        local_E0n = 79;
                    }
                    sprintf((int)local_D8i, (int)"%c %03d %03d %02d %d %s  ANM: %s", local_E0n, local_E8b, local_10, local_E4p, local_4i, local_Ci->f00, local_DCo);
                    ((int (*)(int, int, int, int))arg4)(arg1, arg2, (int)local_D8i, arg3);
                }
            }
        }
    }
}

/* @draft 0x00694FA5 ff7 func_00694FA5 */
S_0069530C_m4 *func_00694FA5(S_00694FA5_8 *arg0)
{
    S_0069530C_m4 *local_4i;

    if (arg0) {
        local_4i = (S_0069530C_m4 *)arg0->f08[arg0->f00];
    }
    return local_4i;
}

/* @draft 0x00694FC7 ff7 func_00694FC7 */
S_0069412E_m4 *func_00694FC7(int arg0, int arg1, S_006945BB_m4 *arg2, S_00673C7E_8 *arg3, S_0040AA70_m8 *arg4)
{
    S_00428FFC_mC *local_8a;
    S_0069412E_m4 *local_4i;

    local_4i = 0;
    local_8a = func_006949E2(arg2, arg3, arg4);
    if (local_8a) {
        local_4i = func_0069412E(arg0, arg2, local_8a, arg4);
        if (local_4i) {
            local_4i->f30 = *(int *)((char *)arg3 + 56);
            func_006945BB(arg1, 0, 0, local_4i);
        }
    }
    return local_4i;
}

/* @draft 0x00695039 ff7 func_00695039 */
void func_00695039(S_00695039_8 *arg0)
{
    S_00695039_m14 *local_14i;
    S_00694293_C *local_10e;
    int local_Ch[2];
    int local_4i;

    if (arg0) {
        func_0065FE40((int)local_Ch);
        for (local_4i = 0; local_4i < arg0->f04; local_4i++) {
            local_14i = (S_00695039_m14 *)arg0->f08[local_4i];
            if (local_14i) {
                local_10e = local_14i->f20;
                if (local_10e && local_10e->f00) {
                    func_00694293((S_0065FE93_8 *)(int)local_Ch, local_10e);
                }
            }
        }
    }
}

/* @draft 0x006950B0 ff7 func_006950B0 */
void func_006950B0(S_00694FA5_8 *arg0)
{
    S_0069530C_m4 *local_8a;
    S_006949A7_C *local_4i;

    local_8a = func_00694FA5(arg0);
    if (local_8a) {
        local_4i = local_8a->f20;
        if (local_4i) {
            local_4i->f24 ^= 1;
        }
    }
}

/* @draft 0x006950ED ff7 func_006950ED */
void func_006950ED(S_0069480D_8 *arg0, S_00694FA5_8 *arg1)
{
    S_0069530C_m4 *local_4i;

    local_4i = func_00694FA5(arg1);
    if (local_4i) {
        func_0069480D(arg0, local_4i->f20);
    }
}

/* @draft 0x0069511D ff7 func_0069511D */
float func_0069511D(S_00694FA5_8 *arg0)
{
    float local_8a;
    S_0069530C_m4 *local_4i;

    local_8a = 0.0f;
    local_4i = func_00694FA5(arg0);
    if (local_4i) {
        local_8a = func_0069484D(local_4i->f20);
    }
    return local_8a;
}

/* @draft 0x00695158 ff7 func_00695158 */
float func_00695158(S_00694FA5_8 *arg0)
{
    float local_8a;
    S_0069530C_m4 *local_4i;

    local_8a = 0.0f;
    local_4i = func_00694FA5(arg0);
    if (local_4i) {
        local_8a = func_0069486E(local_4i->f20);
    }
    return local_8a;
}

/* @draft 0x00695193 ff7 func_00695193 */
float func_00695193(S_00694FA5_8 *arg0)
{
    float local_8a;
    S_0069530C_m4 *local_4i;

    local_8a = 0.0f;
    local_4i = func_00694FA5(arg0);
    if (local_4i) {
        local_8a = func_0069488F(local_4i->f20);
    }
    return local_8a;
}

/* @draft 0x006951CE ff7 func_006951CE */
float func_006951CE(int arg0, S_00694FA5_8 *arg1)
{
    float local_8a;
    S_0069530C_m4 *local_4i;

    local_8a = 0.0f;
    local_4i = func_00694FA5(arg1);
    if (local_4i) {
        local_8a = func_006948B0(arg0, local_4i->f20);
    }
    return local_8a;
}

/* @draft 0x0069520D ff7 func_0069520D */
void func_0069520D(int arg0, S_00694FA5_8 *arg1)
{
    S_0069530C_m4 *local_4i;

    local_4i = func_00694FA5(arg1);
    if (local_4i) {
        func_00694903(arg0, local_4i->f20);
    }
}

/* @draft 0x0069523D ff7 func_0069523D */
void func_0069523D(int arg0, S_00694FA5_8 *arg1)
{
    S_0069530C_m4 *local_4i;

    local_4i = func_00694FA5(arg1);
    if (local_4i) {
        func_00694917(arg0, local_4i->f20);
    }
}

/* @draft 0x0069526D ff7 func_0069526D */
void func_0069526D(int arg0, S_00694FA5_8 *arg1)
{
    S_0069530C_m4 *local_4i;

    local_4i = func_00694FA5(arg1);
    if (local_4i) {
        func_0069492B(arg0, local_4i->f20);
    }
}

/* @draft 0x0069529D ff7 func_0069529D */
void func_0069529D(int arg0, int arg1, S_00694FA5_8 *arg2)
{
    S_0069530C_m4 *local_4i;

    local_4i = func_00694FA5(arg2);
    if (local_4i) {
        func_0069493F(arg0, arg1, local_4i->f20);
    }
}

/* @draft 0x006952D1 ff7 func_006952D1 */
float func_006952D1(S_00694FA5_8 *arg0)
{
    float local_8a;
    S_0069530C_m4 *local_4i;

    local_8a = 1.0f;
    local_4i = func_00694FA5(arg0);
    if (local_4i) {
        local_8a = func_00694986(local_4i->f20);
    }
    return local_8a;
}

/* @draft 0x0069530C ff7 func_0069530C */
void func_0069530C(int arg0, S_00694FA5_8 *arg1)
{
    S_0069530C_m4 *local_4i;

    local_4i = func_00694FA5(arg1);
    if (local_4i) {
        func_006949A7(arg0, local_4i->f20);
    }
}

/* @draft 0x0069533C ff7 func_0069533C */
void func_0069533C(S_0069533C_8 *arg0)
{
    S_0069533C_mC *local_Cb;
    S_0069533C_m8 *local_8;
    int local_4i;

    if (arg0) {
        for (local_4i = 0; local_4i < arg0->f04; local_4i++) {
            local_Cb = (S_0069533C_mC *)arg0->f08[local_4i];
            if (local_Cb) {
                local_8 = local_Cb->f20;
                if (local_8) {
                    local_8->f20 = 0;
                }
            }
        }
    }
}

/* @draft 0x00695399 ff7 func_00695399 */
void func_00695399(S_00428FFC_mC *arg0)
{
    int local_8a;
    S_00428FFC_mC *local_4i;

    if (arg0) {
        local_4i = arg0->f68;
        if (local_4i) {
            for (local_8a = 0; local_8a < (int)arg0->f30; local_8a++) {
                func_00693383(1, local_4i->f44, local_4i);
                *(int *)&local_4i += 100;
            }
        }
    }
}
