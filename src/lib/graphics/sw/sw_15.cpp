#include "game.h"

#pragma pack(push, 1)
/* What the line routines work on: the span record with other fields behind the colours. */
struct LineState {
    int _00;
    int pitch;              /* bytes from one row to the next */
    int target;             /* address of the colour buffer */
    int y;
    char _10[4];
    int color;
    char _18[4];
    int x;
    char _20[28];
    int zPitch;
    int zTarget;            /* address of the depth buffer */
    char _44[20];
    u32 z;                  /* depth at the current pixel */
    char _5C[4];
    u32 zStep;
    int zRow;
    char _68[36];
    SpanFixed red;
    SpanFixed redStep;
    SpanFixed green;
    SpanFixed greenStep;
    SpanFixed blue;
    SpanFixed blueStep;
    char _BC[48];
    int count;              /* pixels left */
    int step;               /* bytes to the next pixel */
    int sideStep;           /* bytes to go besides when the error runs over */
    u32 errorStep;
    int zPixelStep;
    int zSideStep;
    char _104[32];
    int *redTable;
    int *greenTable;
    int *blueTable;
    char _130[12];
    int *blendIn;           /* a colour in the form that can be added */
    int *blendOut;          /* the sum of two such forms as a colour */
};
#pragma pack(pop)

/* @draft 0x006B44C0 ff7 func_006B44C0 */
void func_006B44C0(void)
{
}

/* @draft 0x006B44C5 ff7 func_006B44C5 */
void func_006B44C5(S_00680F57_m8 *arg0, S_006B44C5_C *arg1)
{
    switch ((int)arg0->f20) {
    case 0:
        arg1->f28 = D_0090AFB8[arg0->f24];
        break;
    case 1:
        arg1->f28 = D_0090AFD0[arg0->f24];
        break;
    case 2:
        arg1->f28 = (int)func_006B44C0;
        break;
    case 3:
        arg1->f28 = (int)func_006B44C0;
        break;
    case 4:
        arg1->f28 = D_0090AFA0[arg0->f24];
    }
}

/* WHAT IT DOES: Draws a line of one colour behind the depth test.
 * HOW: Hand-written assembly in the original. Steps from pixel to pixel; when the 32 bit error
 *      runs over, one more step goes to the side. A pixel is drawn where its depth is not above
 *      the stored one, which then takes the new depth.
 * Entry: the line record. Reached through a table of line routines.
 * Exit: nothing; the colour buffer, the depth buffer and the record are changed. */
/* @draft 0x006B454F ff7 func_006B454F */
void func_006B454F(LineState *s)
{
    int pixel;
    int depth;
    u32 error;

    pixel = s->target + s->y * s->pitch + s->x * 2;
    s->zRow = s->zTarget + s->y * s->zPitch;
    depth = s->zRow + s->x * 4;
    error = 0;
    do {
        if (s->z <= *(u32 *)depth) {
            *(u16 *)pixel = (u16)s->color;
            *(u32 *)depth = s->z;
        }
        pixel += s->step;
        depth += s->zPixelStep;
        error += s->errorStep;
        if (error < s->errorStep) {
            pixel += s->sideStep;
            depth += s->zSideStep;
        }
        s->z += s->zStep;
        s->count--;
    } while (s->count > 0);
}

/* @draft 0x006B45CB ff7 func_006B45CB */
void func_006B45CB(void)
{
}

/* WHAT IT DOES: Blends a line of one colour behind the depth test.
 * HOW: Hand-written assembly in the original. Steps from pixel to pixel; when the 32 bit error
 *      runs over, one more step goes to the side. A pixel is drawn where its depth is not above
 *      the stored one. The sum of the two blend entries is an index to a second table, which gives
 *      the colour. The depth buffer keeps its values.
 * Entry: the line record. Reached through a table of line routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B45D0 ff7 func_006B45D0 */
void func_006B45D0(LineState *s)
{
    int pixel;
    int depth;
    u32 error;

    pixel = s->target + s->y * s->pitch + s->x * 2;
    s->zRow = s->zTarget + s->y * s->zPitch;
    depth = s->zRow + s->x * 4;
    error = 0;
    do {
        if (s->z <= *(u32 *)depth) {
            *(u16 *)pixel = (u16)s->blendOut[s->blendIn[*(u16 *)pixel] + s->blendIn[s->color]];
        }
        pixel += s->step;
        depth += s->zPixelStep;
        error += s->errorStep;
        if (error < s->errorStep) {
            pixel += s->sideStep;
            depth += s->zSideStep;
        }
        s->z += s->zStep;
        s->count--;
    } while (s->count > 0);
}

/* WHAT IT DOES: Draws a line with a colour that runs from end to end behind the depth test.
 * HOW: Hand-written assembly in the original. Steps from pixel to pixel; when the 32 bit error
 *      runs over, one more step goes to the side. A pixel is drawn where its depth is not above
 *      the stored one, which then takes the new depth.
 * Entry: the line record. Reached through a table of line routines.
 * Exit: nothing; the colour buffer, the depth buffer and the record are changed. */
/* @draft 0x006B4668 ff7 func_006B4668 */
void func_006B4668(LineState *s)
{
    int pixel;
    int depth;
    u32 error;
    int color;

    pixel = s->target + s->y * s->pitch + s->x * 2;
    s->zRow = s->zTarget + s->y * s->zPitch;
    depth = s->zRow + s->x * 4;
    error = 0;
    do {
        if (s->z <= *(u32 *)depth) {
            color = s->redTable[s->red.whole] | s->greenTable[s->green.whole] | s->blueTable[s->blue.whole];
            *(u16 *)pixel = (u16)color;
            *(u32 *)depth = s->z;
        }
        pixel += s->step;
        depth += s->zPixelStep;
        error += s->errorStep;
        if (error < s->errorStep) {
            pixel += s->sideStep;
            depth += s->zSideStep;
        }
        s->red.all += s->redStep.all;
        s->green.all += s->greenStep.all;
        s->blue.all += s->blueStep.all;
        s->z += s->zStep;
        s->count--;
    } while (s->count > 0);
}

/* @draft 0x006B4784 ff7 func_006B4784 */
void func_006B4784(void)
{
}

/* WHAT IT DOES: Blends a line with a colour that runs from end to end behind the depth test.
 * HOW: Hand-written assembly in the original. Steps from pixel to pixel; when the 32 bit error
 *      runs over, one more step goes to the side. A pixel is drawn where its depth is not above
 *      the stored one. The sum of the two blend entries is an index to a second table, which gives
 *      the colour. The depth buffer keeps its values.
 * Entry: the line record. Reached through a table of line routines.
 * Exit: nothing; the colour buffer and the record are changed. */
/* @draft 0x006B4789 ff7 func_006B4789 */
void func_006B4789(LineState *s)
{
    int pixel;
    int depth;
    u32 error;
    int color;

    pixel = s->target + s->y * s->pitch + s->x * 2;
    s->zRow = s->zTarget + s->y * s->zPitch;
    depth = s->zRow + s->x * 4;
    error = 0;
    do {
        if (s->z <= *(u32 *)depth) {
            color = s->redTable[s->red.whole] | s->greenTable[s->green.whole] | s->blueTable[s->blue.whole];
            *(u16 *)pixel = (u16)s->blendOut[s->blendIn[*(u16 *)pixel] + s->blendIn[color]];
        }
        pixel += s->step;
        depth += s->zPixelStep;
        error += s->errorStep;
        if (error < s->errorStep) {
            pixel += s->sideStep;
            depth += s->zSideStep;
        }
        s->red.all += s->redStep.all;
        s->green.all += s->greenStep.all;
        s->blue.all += s->blueStep.all;
        s->z += s->zStep;
        s->count--;
    } while (s->count > 0);
}

/* @draft 0x006B48BF ff7 func_006B48BF */
void func_006B48BF(S_006B48BF_8 *arg0, S_006B48BF_C *arg1, S_006B48BF_10 *arg2, S_006B48BF_14 *arg3)
{
    float local_54i;
    float local_50j;
    float local_4Cj;
    float local_48h;
    float local_44h;
    float local_40f;
    float local_3C;
    float local_38c;
    int local_34;
    int local_30e;
    S_006B48BF_m2C *local_2Ce;
    float local_28c;
    float local_24c;
    float local_20p;
    S_006B48BF_m1C *local_1Cd;
    int local_18n;
    int local_14n;
    int local_10o;
    int local_Ck;
    int local_8i;
    int local_4i;

    local_2Ce = arg3->f188;
    local_1Cd = (S_006B48BF_m1C *)((int)local_2Ce + 236);
    local_2Ce->f0C = arg0->f34;
    local_2Ce->f1C = arg0->f2C;
    local_18n = func_006859E1(arg0->f54, func_00675C8B());
    local_14n = arg1->f2C - arg0->f2C;
    if (local_14n < 0) {
        local_8i = -local_14n;
        local_20p = -*(float *)((char *)arg3 + local_8i * 4 + 0x27b8);
    } else {
        local_8i = local_14n;
        *(int *)&local_20p = *(int *)((char *)arg3 + local_8i * 4 + 0x27b8);
    }
    local_10o = arg1->f34 - arg0->f34;
    if (local_10o < 0) {
        local_Ck = -local_10o;
        *(int *)&local_24c = *(int *)((char *)arg3 + local_Ck * 4 + 0x27b8);
    } else {
        local_Ck = local_10o;
        *(int *)&local_24c = *(int *)((char *)arg3 + local_Ck * 4 + 0x27b8);
    }
    arg3->f188->f14 = local_18n;
    if (!local_14n) {
        if (!local_10o) {
            local_1Cd->f04 = 0;
            local_1Cd->f08 = 0;
            local_1Cd->f0C = 0;
            local_1Cd->f00 = 1;
            local_1Cd->f10 = 0;
            local_1Cd->f14 = 0;
            local_4i = 1;
        } else {
            if (local_10o < 0) {
                local_1Cd->f04 = -local_2Ce->f04;
                local_1Cd->f10 = -local_2Ce->f3C;
            } else {
                local_1Cd->f04 = local_2Ce->f04;
                local_1Cd->f10 = local_2Ce->f3C;
            }
            local_1Cd->f08 = 0;
            local_1Cd->f0C = 0;
            local_1Cd->f00 = local_Ck + 1;
            local_1Cd->f14 = 0;
            local_4i = 0;
        }
    } else if (!local_10o) {
        if (local_14n < 0) {
            local_1Cd->f04 = -2;
            local_1Cd->f10 = -4;
        } else {
            local_1Cd->f04 = 2;
            local_1Cd->f10 = 4;
        }
        local_1Cd->f08 = 0;
        local_1Cd->f0C = 0;
        local_1Cd->f00 = local_8i + 1;
        local_1Cd->f14 = 0;
        local_4i = 1;
    } else if (local_8i == local_Ck) {
        if (local_14n < 0) {
            local_1Cd->f04 = -2;
            local_1Cd->f10 = -4;
        } else {
            local_1Cd->f04 = 2;
            local_1Cd->f10 = 4;
        }
        if (local_10o < 0) {
            local_1Cd->f04 += -local_2Ce->f04;
            local_1Cd->f10 += -local_2Ce->f04;
        } else {
            local_1Cd->f04 += local_2Ce->f04;
            local_1Cd->f10 += local_2Ce->f04;
        }
        local_1Cd->f08 = 0;
        local_1Cd->f0C = 0;
        local_1Cd->f00 = local_8i + 1;
        local_1Cd->f14 = 0;
        local_4i = 1;
    } else if (local_8i > local_Ck) {
        local_28c = local_24c / local_20p;
        if (local_14n < 0) {
            local_1Cd->f04 = -2;
            local_1Cd->f10 = -4;
        } else {
            local_1Cd->f04 = 2;
            local_1Cd->f10 = 4;
        }
        if (local_10o < 0) {
            local_1Cd->f08 = -local_2Ce->f04;
            local_1Cd->f14 = -local_2Ce->f3C;
        } else {
            local_1Cd->f08 = local_2Ce->f04;
            local_1Cd->f14 = local_2Ce->f3C;
        }
        func_006B1DE4(*(int *)&local_28c, (int)&local_34);
        if (local_30e >= 0) {
            local_1Cd->f0C = local_34;
        } else {
            func_006B1F54((int)&local_34);
            local_1Cd->f0C = local_34;
        }
        local_1Cd->f00 = local_8i + 1;
        local_4i = 1;
    } else {
        local_28c = local_20p / local_24c;
        if (local_10o < 0) {
            local_1Cd->f04 = -local_2Ce->f04;
            local_1Cd->f10 = -local_2Ce->f3C;
        } else {
            local_1Cd->f04 = local_2Ce->f04;
            local_1Cd->f10 = local_2Ce->f3C;
        }
        if (local_14n < 0) {
            local_1Cd->f08 = -2;
            local_1Cd->f14 = -4;
        } else {
            local_1Cd->f08 = 2;
            local_1Cd->f14 = 4;
        }
        func_006B1DE4(*(int *)&local_28c, (int)&local_34);
        if (local_30e >= 0) {
            local_1Cd->f0C = local_34;
        } else {
            func_006B1F54((int)&local_34);
            local_1Cd->f0C = local_34;
        }
        local_1Cd->f00 = local_Ck + 1;
        local_4i = 0;
    }
    if (local_4i) {
        if (local_20p != 0.0f) {
            if (local_20p > 0.0f) {
                local_38c = (arg1->f08 - arg0->f08) / local_20p;
            } else {
                local_38c = (arg0->f08 - arg1->f08) / local_20p;
            }
        } else {
            local_38c = 0.0f;
        }
        func_006B1DE4(*(int *)&local_38c, (int)local_2Ce + 92);
        switch (arg2->f00) {
        case 0:
            break;
        case 1:
            if (local_20p != 0.0f) {
                if (local_20p > 0.0f) {
                    local_40f = (arg1->f48 - arg0->f48) / local_20p;
                    local_44h = (arg1->f4C - arg0->f4C) / local_20p;
                    local_3C = (arg1->f50 - arg0->f50) / local_20p;
                } else {
                    local_40f = (arg0->f48 - arg1->f48) / local_20p;
                    local_44h = (arg0->f4C - arg1->f4C) / local_20p;
                    local_3C = (arg0->f50 - arg1->f50) / local_20p;
                }
            } else {
                local_40f = 0.0f;
                local_44h = 0.0f;
                local_3C = 0.0f;
            }
            func_006B1DE4(*(int *)&local_40f, (int)local_2Ce + 148);
            func_006B1DE4(*(int *)&local_44h, (int)local_2Ce + 164);
            func_006B1DE4(*(int *)&local_3C, (int)local_2Ce + 180);
            func_006B1DE4(*(int *)((char *)arg0 + 72), (int)local_2Ce + 140);
            func_006B1DE4(*(int *)((char *)arg0 + 76), (int)local_2Ce + 156);
            func_006B1DE4(*(int *)((char *)arg0 + 80), (int)local_2Ce + 172);
        }
        func_006B1DE4(*(int *)((char *)arg0 + 8), (int)local_2Ce + 84);
        local_2Ce->f58 += local_2Ce->f144;
        ((int (*)(int))arg2->f28)((int)local_2Ce);
    } else {
        if (local_24c != 0.0f) {
            local_48h = (arg1->f08 - arg0->f08) / local_24c;
        } else {
            local_48h = 0.0f;
        }
        func_006B1DE4(*(int *)&local_48h, (int)local_2Ce + 92);
        switch (arg2->f00) {
        case 0:
            break;
        case 1:
            if (local_24c != 0.0f) {
                local_54i = (arg1->f48 - arg0->f48) / local_24c;
                local_4Cj = (arg1->f4C - arg0->f4C) / local_24c;
                local_50j = (arg1->f50 - arg0->f50) / local_24c;
            } else {
                local_54i = 0.0f;
                local_4Cj = 0.0f;
                local_50j = 0.0f;
            }
            func_006B1DE4(*(int *)&local_54i, (int)local_2Ce + 148);
            func_006B1DE4(*(int *)&local_4Cj, (int)local_2Ce + 164);
            func_006B1DE4(*(int *)&local_50j, (int)local_2Ce + 180);
            func_006B1DE4(*(int *)((char *)arg0 + 72), (int)local_2Ce + 140);
            func_006B1DE4(*(int *)((char *)arg0 + 76), (int)local_2Ce + 156);
            func_006B1DE4(*(int *)((char *)arg0 + 80), (int)local_2Ce + 172);
        }
        func_006B1DE4(*(int *)((char *)arg0 + 8), (int)local_2Ce + 84);
        local_2Ce->f58 += local_2Ce->f144;
        ((int (*)(int))arg2->f28)((int)local_2Ce);
    }
}

/* @draft 0x006B50A9 ff7 func_006B50A9 */
void func_006B50A9(S_006B50A9_8 *arg0, S_006B50A9_C *arg1, S_006B50A9_10 *arg2, S_006B48BF_10 *arg3, S_006B48BF_14 *arg4)
{
    S_006B48BF_m2C *local_C4b;
    int local_C0c[2];
    int local_B8c;
    int unused_B4l[8];
    int local_94g;
    int unused_90m;
    int local_8Cg;
    int unused_88k[4];
    int local_78e;
    int local_74;
    int local_70d;
    int local_6Cg;
    int unused_68l[2];
    int local_60a[2];
    int local_58b;
    int unused_54[8];
    int local_34p;
    int unused_30k;
    int local_2Ca;
    int unused_28i[4];
    int local_18o;
    int local_14;
    int local_10l;
    int local_Cl;
    int unused_8l[2];

    local_C4b = arg4->f188;
    local_94g = arg0->f08;
    local_8Cg = arg0->f0C;
    local_34p = arg0->f10;
    local_2Ca = arg0->f14;
    if (arg0->f1C < 0) {
        if (arg1->f20) {
        } else {
            ((int (*)(int, int))arg3->f20)((int)arg1, (int)arg4);
        }
        if (arg2->f20) {
        } else {
            ((int (*)(int, int))arg3->f20)((int)arg2, (int)arg4);
        }
        local_6Cg = arg2->f54;
        local_Cl = arg1->f54;
        local_B8c = arg2->f08;
        local_58b = arg1->f08;
        local_78e = arg2->f48;
        local_74 = arg2->f4C;
        local_70d = arg2->f50;
        local_18o = arg1->f48;
        local_14 = arg1->f4C;
        local_10l = arg1->f50;
    } else {
        if (arg1->f20) {
        } else {
            ((int (*)(int, int))arg3->f20)((int)arg1, (int)arg4);
        }
        if (arg2->f20) {
        } else {
            ((int (*)(int, int))arg3->f20)((int)arg2, (int)arg4);
        }
        local_6Cg = arg1->f54;
        local_Cl = arg2->f54;
        local_B8c = arg1->f08;
        local_58b = arg2->f08;
        local_78e = arg1->f48;
        local_74 = arg1->f4C;
        local_70d = arg1->f50;
        local_18o = arg2->f48;
        local_14 = arg2->f4C;
        local_10l = arg2->f50;
    }
    func_006B48BF((S_006B48BF_8 *)(int)local_C0c, (S_006B48BF_C *)(int)local_60a, arg3, arg4);
}

/* @draft 0x006B5246 ff7 func_006B5246 */
void func_006B5246(S_006B50A9_C *arg0, S_006B50A9_10 *arg1, S_006B48BF_10 *arg2, S_006B48BF_14 *arg3)
{
    int local_34i[10];
    int local_Cd;
    S_0040AA70_m8 *local_8e;
    int local_4i;

    local_8e = func_00675C8B();
    local_Cd = arg0->f24 | arg1->f24;
    local_4i = arg0->f24 & arg1->f24;
    if (local_4i) {
    } else if (local_Cd & 0x130) {
    } else {
        func_006A3221(arg0->f2C, arg0->f34, arg1->f2C, arg1->f34, (S_006A3221_18 *)(int)local_34i, local_8e);
        if (!local_34i[0]) {
            func_006B50A9((S_006B50A9_8 *)(int)local_34i, arg0, arg1, arg2, arg3);
        }
    }
}

/* @draft 0x006B52DA ff7 func_006B52DA */
void func_006B52DA(int arg0, u16 *arg1, int arg2, S_006B3A81_m1498 *arg3, S_006B52DA_18 *arg4)
{
    S_006B50A9_10 *local_30k;
    S_006B50A9_C *local_2Ck;
    S_006B52DA_m28 *local_28i;
    int local_24g;
    S_006B48BF_10 *local_20d;
    int local_1Ch;
    int local_18c;
    S_006A5251_mC *local_14p;
    S_006A5251_10 *local_10a;
    int local_Cj;
    S_006B52DA_m8 *local_8h;
    S_006B48BF_14 *local_4i;

    local_8h = arg4->f930;
    local_4i = (S_006B48BF_14 *)((int)local_8h + 56);
    local_10a = local_8h->f548FC;
    func_006A5251(arg0, arg3, local_10a, (int)local_4i);
    if (local_10a->f04) {
    } else {
        local_20d = (S_006B48BF_10 *)((int)local_4i + 340);
        local_14p = local_10a->f0C;
        local_Cj = arg4->f944;
        local_28i = local_8h->f54A60;
        local_28i->f144 = local_10a->f4C;
        for (local_24g = arg2; local_24g > 0; local_24g--) {
            local_18c = *arg1;
            arg1++;
            local_2Ck = (S_006B50A9_C *)((int)local_14p + local_18c * 96);
            local_1Ch = *arg1;
            arg1++;
            local_30k = (S_006B50A9_10 *)((int)local_14p + local_1Ch * 96);
            func_006B5246(local_2Ck, local_30k, local_20d, local_4i);
        }
    }
}
