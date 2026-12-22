#include "game.h"

/* A packed color, copied as one record. */
struct ColorWord {
    int word;
};

/* @draft 0x00664950 ff7 func_00664950 */
int func_00664950(S_00664950_8 *arg0, S_00664950_C *arg1, S_00664950_10 *arg2)
{
    return (arg0->f00 - arg1->f00) * (arg2->f04 - arg1->f04) <= (arg0->f04 - arg1->f04) * (arg2->f00 - arg1->f00);
}

/* WHAT IT DOES: draws the vertices of a drawing order with the indices of a prepared record.
 * HOW: A texture whose surface reports itself lost is restored through func_00687155 first. The
 *      texture is bound only when it is not the one bound last, which D_00D7FAF8 remembers. The
 *      vertices at +112 are then drawn as an indexed triangle list. A draw answered with
 *      0x8876021C is counted by func_006A00DC and tried again; any other error is reported through
 *      func_006646C9 and ends the loop.
 * Entry: arg0 the drawing order: f14 its texture or 0, f10 the palette number, f0C the record with
 *      the number of vertices, the indices and the flags.
 * Exit: the triangles are drawn and D_00D7FAF8 names the bound texture. */
/* @implements 0x006649A4 ff7 func_006649A4 */
void func_006649A4(S_00664DB5_8 *arg0)
{
    int local_1Ck;
    S_00664AD8_m14 *local_18f;
    int local_14d;
    S_00428FFC_mC *local_10c;
    int *local_Ch;
    S_00428FFC_mC *local_8g;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_Ch = local_4i->f2E0;
    local_8g = arg0->f14;
    if (local_8g) {
        local_10c = (S_00428FFC_mC *)*(int *)((char *)local_8g + 20);
        if (local_10c && *(int *)((char *)local_10c + 8)) {
            local_14d = ((Com24_0 *)*(int *)((char *)local_10c + 8))->m24();
            if (local_14d == -0x7789fe3e) {
                *(int *)((char *)local_8g + 20) = (int)func_00687155(local_10c);
                /* What to do when the texture is still missing has been left empty. */
                if (!*(int *)((char *)local_8g + 20)) {
                }
            }
            func_00689A29(arg0->f10, local_8g);
        }
        if ((int)D_00D7FAF8 != (int)local_8g) {
            D_00D7FAF8 = local_8g;
            func_00660816((int)local_8g, local_4i);
        }
    }
    local_18f = arg0->f0C;
    do {
        local_1Ck = ((Com30_7 *)local_Ch)->m30(4, 3, (int)arg0 + 112, local_18f->f14, local_18f->f18, local_18f->f1C, local_18f->f20);
        switch (local_1Ck) {
        case 0:
            break;
        case -0x7789fde4:
            func_006A00DC(1, (int)local_4i);
            break;
        default:
            func_006646C9(local_1Ck, "C:\\lib\\src\\graphics\\dx_3d2d.cpp", 123);
            local_1Ck = 0;
        }
    } while (local_1Ck);
}

/* WHAT IT DOES: draws the vertex buffer of an object at a place of its own.
 * HOW: A texture whose surface reports itself lost is restored through func_00687155 first. The
 *      texture is bound only when it is not the one in D_00D7FAF8. The world matrix is set from
 *      f5C, or from the matrix at +28 when f5C is 0. Flag 4 of the draw follows f04 of the object:
 *      it is set when f04 is 0. A draw answered with 0x8876021C is counted by func_006A00DC and
 *      tried again; any other error is reported through func_006646C9 and ends the loop.
 * Entry: arg0 the drawing order: f08 the object, f0C the vertex buffer, f14 the texture, f60 the
 *      record that allows the matrix.
 * Exit: the buffer is drawn when there is one. */
/* @implements 0x00664AD8 ff7 func_00664AD8 */
void func_00664AD8(S_00664DB5_8 *arg0)
{
    int local_28k;
    int local_24i;
    S_00428FFC_mC *local_20f;
    int *local_1Cg;
    S_00664AD8_m18 *local_18e;
    S_00664AD8_m14 *local_14c;
    S_00428FFC_mC *local_10a;
    S_0040AA70_m8 *local_Ci;
    int local_8h;
    S_00664AD8_m4 *local_4i;

    local_Ci = func_00675C8B();
    local_1Cg = local_Ci->f2E0;
    local_4i = arg0->f08;
    local_14c = arg0->f0C;
    local_10a = arg0->f14;
    local_18e = arg0->f60;
    if (arg0->f5C) {
        local_8h = arg0->f5C;
    } else {
        local_8h = (int)arg0 + 28;
    }
    if (local_10a) {
        local_20f = (S_00428FFC_mC *)*(int *)((char *)local_10a + 20);
        if (local_20f && *(int *)((char *)local_20f + 8)) {
            local_24i = ((Com24_0 *)*(int *)((char *)local_20f + 8))->m24();
            if (local_24i == -0x7789fe3e) {
                *(int *)((char *)local_10a + 20) = (int)func_00687155(local_20f);
                /* What to do when the texture is still missing has been left empty. */
                if (!*(int *)((char *)local_10a + 20)) {
                }
            }
            func_00689A29(arg0->f10, local_10a);
        }
        if ((int)D_00D7FAF8 != (int)local_10a) {
            D_00D7FAF8 = local_10a;
            func_00660816((int)local_10a, local_Ci);
        }
    }
    if (local_14c) {
        if (local_18e && local_18e->f20) {
            ((Com26_2 *)local_1Cg)->m26(1, local_8h);
        }
        if (!local_4i->f04) {
            local_14c->f20 |= 4;
        } else {
            local_14c->f20 &= ~0x4;
        }
        do {
            local_28k = ((Com30_7 *)local_1Cg)->m30(local_14c->f08, local_14c->f0C, local_14c->f10, local_14c->f14, local_14c->f18, local_14c->f1C, local_14c->f20);
            switch (local_28k) {
            case 0:
                break;
            case -0x7789fde4:
                func_006A00DC(1, (int)local_Ci);
                break;
            default:
                func_006646C9(local_28k, "C:\\lib\\src\\graphics\\dx_3d2d.cpp", 298);
                local_28k = 0;
            }
        } while (local_28k);
    }
}

/* WHAT IT DOES: draws one triangle of a drawing order without indices.
 * HOW: A texture whose surface reports itself lost is restored through func_00687155 first. The
 *      texture is bound only when it is not the one bound last, which D_00D7FAF8 remembers. The
 *      three vertices stand at +112. A draw answered with 0x8876021C is counted by func_006A00DC
 *      and tried again; any other error is reported through func_006646C9 and ends the loop.
 * Entry: arg0 the drawing order: f14 its texture or 0, f10 the palette number.
 * Exit: the triangle is drawn and D_00D7FAF8 names the bound texture. */
/* @implements 0x00664C9F ff7 func_00664C9F */
void func_00664C9F(S_00664DB5_8 *arg0)
{
    int local_18;
    int local_14g;
    S_00428FFC_mC *local_10e;
    int *local_Cg;
    S_00428FFC_mC *local_8g;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_Cg = local_4i->f2E0;
    local_8g = arg0->f14;
    if (local_8g) {
        local_10e = (S_00428FFC_mC *)*(int *)((char *)local_8g + 20);
        if (local_10e && *(int *)((char *)local_10e + 8)) {
            local_14g = ((Com24_0 *)*(int *)((char *)local_10e + 8))->m24();
            if (local_14g == -0x7789fe3e) {
                *(int *)((char *)local_8g + 20) = (int)func_00687155(local_10e);
                /* What to do when the texture is still missing has been left empty. */
                if (!*(int *)((char *)local_8g + 20)) {
                }
            }
            func_00689A29(arg0->f10, local_8g);
        }
        if ((int)D_00D7FAF8 != (int)local_8g) {
            D_00D7FAF8 = local_8g;
            func_00660816((int)local_8g, local_4i);
        }
    }
    do {
        local_18 = ((Com29_5 *)local_Cg)->m29(4, 3, (int)arg0 + 112, 3, 8);
        switch (local_18) {
        case 0:
            break;
        case -0x7789fde4:
            func_006A00DC(1, (int)local_4i);
            break;
        default:
            func_006646C9(local_18, "C:\\lib\\src\\graphics\\dx_3d2d.cpp", 410);
            local_18 = 0;
        }
    } while (local_18);
}

/* WHAT IT DOES: draws a run of indexed vertices that lies in the buffers of a drawing list.
 * HOW: A texture whose surface reports itself lost is restored through func_00687155 first. The
 *      texture of the list is bound only when it is not the one in D_00D7FAF8. The vertices, their
 *      number and the indices come from f68, f6C and the list in f64. A draw answered with
 *      0x8876021C is counted by func_006A00DC and tried again; any other error is reported through
 *      func_006646C9 and ends the loop.
 * Entry: arg0 the drawing order: f64 the list, f68 the first vertex, f6C the first index, f10 the
 *      palette number.
 * Exit: the triangles are drawn and D_00D7FAF8 names the bound texture. */
/* @implements 0x00664DB5 ff7 func_00664DB5 */
void func_00664DB5(S_00664DB5_8 *arg0)
{
    int local_1Ck;
    int local_18f;
    S_00428FFC_mC *local_14d;
    int *local_10c;
    S_00664DB5_mC *local_Ch;
    S_00428FFC_mC *local_8g;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_10c = local_4i->f2E0;
    local_Ch = arg0->f64;
    local_8g = local_Ch->f14->f34;
    if (local_8g) {
        local_14d = (S_00428FFC_mC *)*(int *)((char *)local_8g + 20);
        if (local_14d && *(int *)((char *)local_14d + 8)) {
            local_18f = ((Com24_0 *)*(int *)((char *)local_14d + 8))->m24();
            if (local_18f == -0x7789fe3e) {
                *(int *)((char *)local_8g + 20) = (int)func_00687155(local_14d);
                /* What to do when the texture is still missing has been left empty. */
                if (!*(int *)((char *)local_8g + 20)) {
                }
            }
            func_00689A29(arg0->f10, local_8g);
        }
        if ((int)D_00D7FAF8 != (int)local_8g) {
            D_00D7FAF8 = local_8g;
            func_00660816((int)local_8g, local_4i);
        }
    }
    do {
        local_1Ck = ((Com30_7 *)local_10c)->m30(4, 3, arg0->f68, local_Ch->f38, arg0->f6C, local_Ch->f3C, 8);
        switch (local_1Ck) {
        case 0:
            break;
        case -0x7789fde4:
            func_006A00DC(1, (int)local_4i);
            break;
        default:
            func_006646C9(local_1Ck, "C:\\lib\\src\\graphics\\dx_3d2d.cpp", 526);
            local_1Ck = 0;
        }
    } while (local_1Ck);
}

/* @draft 0x00664EEA ff7 func_00664EEA */
void func_00664EEA(S_00664DB5_8 *arg0)
{
    S_00664DB5_8 *local_4i;

    local_4i = arg0;
    switch (local_4i->f00) {
    case 0:
        func_006649A4(local_4i);
        break;
    case 1:
        func_006649A4(local_4i);
        break;
    case 2:
        func_00664DB5(local_4i);
        break;
    case 3:
        func_00664DB5(local_4i);
        break;
    case 4:
        func_00664AD8(local_4i);
        break;
    case 5:
        func_00664C9F(local_4i);
    }
}

/* @draft 0x00664F7C ff7 func_00664F7C */
void func_00664F7C(S_00428FFC_mC *arg0)
{
    if (arg0) {
        func_006A0D80((S_006A118A_C *)arg0->f20);
        func_006A099E((S_00428FFC_mC *)*(int *)((char *)arg0 + 36));
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\dx_3d2d.cpp", 599);
    }
}

/* @draft 0x00664FBB ff7 func_00664FBB */
S_00428FFC_mC *func_00664FBB(int arg0, int arg1, int arg2)
{
    int local_8a;
    S_00428FFC_mC *local_4i;

    local_8a = 1;
    local_4i = func_0065FA29(1, 40, "C:\\lib\\src\\graphics\\dx_3d2d.cpp", 609);
    if (local_4i) {
        local_4i->f18 = 1e-45f;
        *(int *)((char *)local_4i + 8) = arg1;
        local_4i->f0C = (float)arg1;
        *(int *)((char *)local_4i + 16) = arg2;
        local_4i->f14 = (float)arg2;
        local_4i->f20 = func_006A0F70(240, arg0 * 240, 0);
        if (local_4i->f20) {
            *(int *)((char *)local_4i + 36) = (int)func_006A0850(arg2, arg0);
            if (*(int *)((char *)local_4i + 36)) {
                local_8a = 0;
            }
        }
    }
    if (local_8a) {
        func_00664F7C(local_4i);
        local_4i = 0;
    }
    return local_4i;
}

/* @draft 0x00665083 ff7 func_00665083 */
S_00428FFC_mC *func_00665083(int arg0, S_006650EB_8 *arg1)
{
    S_00428FFC_mC *local_8a;
    S_00428FFC_mC *local_4i;

    local_4i = 0;
    if (arg1) {
        local_8a = func_006A128D(arg0, arg1->f20);
        local_4i = local_8a;
    }
    return local_4i;
}

/* @draft 0x006650B9 ff7 func_006650B9 */
void func_006650B9(S_006650EB_8 *arg0, int arg1)
{
    if (arg0) {
        arg0->f00 = 0;
        func_006A0FC6(arg0->f20);
        func_006A0A4B(arg0->f24);
    }
}

/* @draft 0x006650EB ff7 func_006650EB */
void func_006650EB(S_006650EB_8 *arg0, S_0040AA70_m8 *arg1)
{
    S_0066003E_m8 *local_4i;

    if (arg0) {
        local_4i = func_0066667E(arg1);
        if (arg0->f1C) {
            func_00660965(1, arg1);
        }
        if (arg0->f18) {
            func_0066070A(15, 1, arg1);
        }
        if (arg0->f24) {
            D_00D7FAF8 = 0;
            func_006A0CC7(arg0->f24, local_4i->f90);
        }
    }
}

/* @draft 0x00665164 ff7 func_00665164 */
void func_00665164(S_0040AA70_m8 *arg0)
{
    if (arg0 && arg0->f91C) {
        func_006650B9(arg0->f920, (int)arg0);
    }
}

/* @draft 0x00665191 ff7 func_00665191 */
void func_00665191(S_0040AA70_m8 *arg0)
{
    if (arg0 && arg0->f91C) {
        func_006650EB(arg0->f920, arg0);
    }
}

/* WHAT IT DOES: Looks up the entry of a depth table that belongs to a depth.
 * HOW: The rounding is hand-written assembly in the original. The depth is turned round (1 minus
 *      it), its product with the row factor gives the row, less 1, and that with the column factor
 *      the column.
 * Entry: the depth as a float, the record that takes the entry, the table.
 * Exit: 1 when the row lies in the table; otherwise 0, and nothing is stored. */
/* @draft 0x006651BE ff7 func_006651BE */
int func_006651BE(int depthBits, int entry, int table)
{
    int found;
    float depth;
    float scaledRow;
    float scaledColumn;
    int row;
    int column;

    found = 0;
    depth = 1.0f - *(float *)&depthBits;
    scaledRow = depth * *(float *)(table + 20);
    row = func_006B2510(scaledRow);
    row -= 1;
    if (row >= 0 && row < *(int *)(table + 16)) {
        scaledColumn = depth * *(float *)(table + 12);
        column = func_006B2510(scaledColumn);
        *(float *)(entry + 4) = scaledColumn;
        func_006A0B01(*(S_006A0B01_8 **)(table + 36), column, row, entry);
        found = 1;
    }
    return found;
}

/* @draft 0x00665253 ff7 func_00665253 */
void func_00665253(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2, S_00428FFC_mC *arg3, S_00428FFC_mC *arg4, S_00428FFC_mC *arg5, S_0040AA70_m8 *arg6)
{
    float local_C4b;
    S_00665253_mC0 *local_C0c;
    S_00665253_mBC *local_BCf;
    S_00665253_mB8 *local_B8p;
    S_00665253_mB4 *local_B4p;
    S_00428FFC_mC *local_B0a;
    u16 *local_ACa;
    S_00665253_mA8 *local_A8n;
    int local_A4o[4];
    S_00665253_m94 *local_94e;
    S_00428FFC_mC *local_90b;
    int local_8Cf[16];
    S_00428FFC_mC *local_4Cg;
    int local_48a;
    S_00428FFC_mC *local_44a;
    S_00428FFC_mC *local_40c;
    S_005F42BB_m4 *local_3Cc;
    S_00428FFC_mC *local_38;
    S_00428FFC_mC *local_34a;
    int local_30a[2];
    int local_28n;
    int unused_24i;
    int local_20o[4];
    int local_10l;
    S_00428FFC_mC *local_Ck;
    S_00428FFC_mC *local_8i;
    S_006650EB_8 *local_4i;

    if (arg6->f91C) {
        local_4i = arg6->f920;
        if (!arg4->f4C) {
            local_8i = func_00665083(1, local_4i);
            if (local_8i) {
                if (arg1) {
                    local_Ck = arg1;
                } else {
                    local_Ck = arg0;
                }
                func_0067C6F6(local_Ck, (S_0067B097_8 *)(int)local_20o, (S_0067B097_C *)(int)local_30a);
                local_10l = local_28n;
                if (func_006651BE(local_10l, (int)local_8i, (int)local_4i)) {
                    local_8i->f00 = 6e-45f;
                    *(int *)((char *)local_8i + 8) = (int)arg3;
                    *(int *)((char *)local_8i + 12) = (int)arg2;
                    local_8i->f10 = 0.0f;
                    *(int *)((char *)local_8i + 20) = (int)arg4;
                    *(int *)((char *)local_8i + 24) = (int)arg5;
                    local_8i->f5C = arg1;
                    if (arg0) {
                        *(Block64 *)((char *)local_8i + 28) = *(Block64 *)arg0;
                    } else if (!arg1) {
                        func_0066BF60((S_005EF440_m4 *)((int)local_8i + 28));
                    }
                    local_8i->f60 = arg3->f40;
                }
            }
        } else {
            if (arg5) {
                local_44a = (S_00428FFC_mC *)*(int *)((char *)arg5 + 8);
                local_40c = (S_00428FFC_mC *)*(int *)((char *)arg5 + 16);
                local_3Cc = (S_005F42BB_m4 *)((int)arg3->f30->f40 + *(int *)((char *)arg5 + 12) * 12);
                local_34a = (S_00428FFC_mC *)((int)arg3->f58 + *(int *)((char *)arg5 + 12) * 20);
            } else {
                local_44a = (S_00428FFC_mC *)*(int *)((char *)arg3->f30 + 36);
                local_40c = (S_00428FFC_mC *)*(int *)((char *)arg3->f30 + 12);
                local_3Cc = arg3->f30->f40;
                local_34a = arg3->f58;
            }
            local_38 = (S_00428FFC_mC *)*(int *)((char *)arg2 + 16);
            local_8i = func_00665083((int)local_44a, local_4i);
            if (local_8i) {
                if (arg1) {
                    local_4Cg = arg1;
                } else {
                    local_4Cg = arg0;
                }
                if (arg3->f58 && func_0067C523(local_4Cg, (int)local_8Cf)) {
                    local_B0a = local_34a;
                    for (local_48a = (int)local_40c; local_48a > 0; local_48a--) {
                        func_0066C8B0((int)local_8Cf, (int)local_3Cc, (int)local_A4o);
                        func_0067B0F6((S_0067B0F6_8 *)(int)local_A4o, (S_0067B0F6_C *)local_B0a);
                        *(int *)&local_3Cc += 12;
                        *(int *)&local_B0a += 20;
                    }
                    local_ACa = (u16 *)*(int *)((char *)arg2 + 24);
                    for (local_90b = local_44a; (int)local_90b > 0; (*(int *)&local_90b)--) {
                        local_48a = *local_ACa;
                        local_ACa++;
                        local_BCf = (S_00665253_mBC *)((int)local_34a + local_48a * 20);
                        local_B4p = (S_00665253_mB4 *)((int)local_38 + local_48a * 32);
                        local_48a = *local_ACa;
                        local_ACa++;
                        local_C0c = (S_00665253_mC0 *)((int)local_34a + local_48a * 20);
                        local_B8p = (S_00665253_mB8 *)((int)local_38 + local_48a * 32);
                        local_48a = *local_ACa;
                        local_ACa++;
                        local_A8n = (S_00665253_mA8 *)((int)local_34a + local_48a * 20);
                        local_94e = (S_00665253_m94 *)((int)local_38 + local_48a * 32);
                        if (local_BCf->f10 > 0.0 && (local_C0c->f10 > 0.0 && (local_A8n->f10 > 0.0 && (local_BCf->f00 - local_C0c->f00) * (local_A8n->f04 - local_C0c->f04) <= (local_BCf->f04 - local_C0c->f04) * (local_A8n->f00 - local_C0c->f00)))) {
                            local_C4b = (local_BCf->f08 + local_C0c->f08 + local_A8n->f08) * 0.33333334f;
                            if (func_006651BE(*(int *)&local_C4b, (int)local_8i, (int)local_4i)) {
                                local_8i->f00 = 7e-45f;
                                *(int *)((char *)local_8i + 12) = (int)arg2;
                                local_8i->f10 = 0.0f;
                                *(int *)((char *)local_8i + 20) = (int)arg4;
                                local_8i->f70 = (S_00428FFC_mC *)*(int *)local_BCf;
                                local_8i->f74 = (S_00428FFC_mC *)*(int *)((char *)local_BCf + 4);
                                local_8i->f78 = (u8 *)*(int *)((char *)local_BCf + 8);
                                local_8i->f7C = local_BCf->f0C;
                                local_8i->f80 = local_B4p->f10;
                                local_8i->f84 = local_B4p->f14;
                                local_8i->f88 = local_B4p->f18;
                                local_8i->f8C = local_B4p->f1C;
                                local_8i->f90 = *(int *)local_C0c;
                                local_8i->f94 = *(int *)((char *)local_C0c + 4);
                                local_8i->f98 = (int *)*(int *)((char *)local_C0c + 8);
                                local_8i->f9C = local_C0c->f0C;
                                local_8i->fA0 = local_B8p->f10;
                                local_8i->fA4 = local_B8p->f14;
                                local_8i->fA8 = local_B8p->f18;
                                local_8i->fAC = local_B8p->f1C;
                                local_8i->fB0 = *(int *)local_A8n;
                                local_8i->fB4 = *(int *)((char *)local_A8n + 4);
                                local_8i->fB8 = *(int *)((char *)local_A8n + 8);
                                local_8i->fBC = local_A8n->f0C;
                                local_8i->fC0 = local_94e->f10;
                                local_8i->fC4 = local_94e->f14;
                                local_8i->fC8 = local_94e->f18;
                                local_8i->fCC = local_94e->f1C;
                                *(int *)&local_8i += 240;
                            }
                        }
                    }
                }
            }
        }
    }
}

/* @draft 0x0066585A ff7 func_0066585A */
void func_0066585A(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2, S_00428FFC_mC *arg3, S_0066585A_18 *arg4, S_0040AA70_m8 *arg5)
{
    S_0066585A_mD0 *local_D0b;
    S_0066585A_mCC *local_CCf;
    float local_C8o;
    int local_C4a[16];
    int local_84d;
    S_00671105_mC *local_80f;
    S_0067B0F6_C *local_7Cf;
    S_0066585A_m78 *local_78c;
    S_0066585A_m74 *local_74d;
    S_00428FFC_mC *local_70a;
    int local_6Ce;
    S_006650EB_8 *local_68o;
    int local_64p[4];
    S_00428FFC_mC *local_54m;
    int local_50n[5];
    int local_3Co[5];
    int local_28m[5];
    int local_14m[5];

    if (arg5->f91C) {
        local_68o = arg5->f920;
        local_70a = func_00665083(1, local_68o);
        if (local_70a) {
            local_84d = (int)arg4 + 12;
            local_54m = arg1;
            local_80f = arg4->f00;
            switch (local_80f->f00) {
            case 0:
            case 2:
            case 4:
                *(int *)&local_C8o = (int)arg4->f14;
                if (func_006651BE(*(int *)&local_C8o, (int)local_70a, (int)local_68o)) {
                    local_70a->f00 = 0.0f;
                    *(int *)((char *)local_70a + 12) = (int)arg2;
                    *(int *)((char *)local_70a + 16) = (int)arg4->f80;
                    *(int *)((char *)local_70a + 20) = (int)arg3;
                    local_70a->f70 = arg4->f0C;
                    local_70a->f74 = arg4->f10;
                    local_70a->f78 = arg4->f14;
                    local_70a->f7C = arg4->f6C;
                    local_70a->f80 = arg4->f5C;
                    local_70a->f84 = (S_00428FFC_mC *)-0x1000000;
                    local_70a->f88 = arg4->f3C;
                    local_70a->f8C = arg4->f40;
                    local_70a->f90 = arg4->f18;
                    local_70a->f94 = arg4->f1C;
                    local_70a->f98 = arg4->f20;
                    local_70a->f9C = arg4->f70;
                    local_70a->fA0 = arg4->f60;
                    local_70a->fA4 = (int *)-0x1000000;
                    local_70a->fA8 = arg4->f44;
                    local_70a->fAC = arg4->f48;
                    local_70a->fB0 = arg4->f24;
                    local_70a->fB4 = arg4->f28;
                    local_70a->fB8 = arg4->f2C;
                    local_70a->fBC = arg4->f74;
                    local_70a->fC0 = arg4->f64;
                    local_70a->fC4 = (S_00428FFC_mC *)-0x1000000;
                    local_70a->fC8 = arg4->f4C;
                    local_70a->fCC = arg4->f50;
                    local_70a->fD0 = arg4->f30;
                    local_70a->fD4 = arg4->f34;
                    local_70a->fD8 = arg4->f38;
                    local_70a->fDC = arg4->f78;
                    local_70a->fE0 = arg4->f68;
                    local_70a->fE4 = -0x1000000;
                    local_70a->fE8 = arg4->f54;
                    local_70a->fEC = arg4->f58;
                }
                break;
            case 8:
            case 10:
            case 12:
            case 17:
                *(int *)&local_C8o = (int)arg4->f14;
                if (func_006651BE(*(int *)&local_C8o, (int)local_70a, (int)local_68o)) {
                    local_70a->f00 = 1e-45f;
                    *(int *)((char *)local_70a + 12) = (int)arg2;
                    *(int *)((char *)local_70a + 16) = (int)arg4->f80;
                    *(int *)((char *)local_70a + 20) = (int)arg3;
                    local_70a->f70 = arg4->f0C;
                    local_70a->f74 = arg4->f10;
                    local_70a->f78 = arg4->f14;
                    local_70a->f7C = arg4->f6C;
                    local_70a->f80 = arg4->f5C;
                    local_70a->f84 = (S_00428FFC_mC *)-0x1000000;
                    local_70a->f88 = arg4->f3C;
                    local_70a->f8C = arg4->f40;
                    local_70a->f90 = arg4->f18;
                    local_70a->f94 = arg4->f1C;
                    local_70a->f98 = arg4->f20;
                    local_70a->f9C = arg4->f70;
                    local_70a->fA0 = arg4->f60;
                    local_70a->fA4 = (int *)-0x1000000;
                    local_70a->fA8 = arg4->f44;
                    local_70a->fAC = arg4->f48;
                    local_70a->fB0 = arg4->f24;
                    local_70a->fB4 = arg4->f28;
                    local_70a->fB8 = arg4->f2C;
                    local_70a->fBC = arg4->f74;
                    local_70a->fC0 = arg4->f64;
                    local_70a->fC4 = (S_00428FFC_mC *)-0x1000000;
                    local_70a->fC8 = arg4->f4C;
                    local_70a->fCC = arg4->f50;
                    local_70a->fD0 = arg4->f30;
                    local_70a->fD4 = arg4->f34;
                    local_70a->fD8 = arg4->f38;
                    local_70a->fDC = arg4->f78;
                    local_70a->fE0 = arg4->f68;
                    local_70a->fE4 = -0x1000000;
                    local_70a->fE8 = arg4->f54;
                    local_70a->fEC = arg4->f58;
                }
                break;
            case 1:
            case 3:
            case 5:
                if (func_0067C523(arg0, (int)local_C4a)) {
                    local_7Cf = (S_0067B0F6_C *)(int)local_50n;
                    for (local_6Ce = 3; local_6Ce > 0; local_6Ce--) {
                        func_0066C8B0((int)local_C4a, local_84d, (int)local_64p);
                        func_0067B0F6((S_0067B0F6_8 *)(int)local_64p, local_7Cf);
                        local_84d += 12;
                        *(int *)&local_7Cf += 20;
                    }
                    local_CCf = (S_0066585A_mCC *)(int)local_50n;
                    local_D0b = (S_0066585A_mD0 *)(int)local_3Co;
                    local_74d = (S_0066585A_m74 *)(int)local_28m;
                    if (local_CCf->f10 > 0.0 && (local_D0b->f10 > 0.0 && (local_74d->f10 > 0.0 && (local_CCf->f00 - local_D0b->f00) * (local_74d->f04 - local_D0b->f04) >= (local_CCf->f04 - local_D0b->f04) * (local_74d->f00 - local_D0b->f00)))) {
                        local_C8o = (local_CCf->f08 + local_D0b->f08 + local_74d->f08) * 0.33333334f;
                        if (func_006651BE(*(int *)&local_C8o, (int)local_70a, (int)local_68o)) {
                            local_70a->f00 = 0.0f;
                            *(int *)((char *)local_70a + 12) = (int)arg2;
                            *(int *)((char *)local_70a + 16) = (int)arg4->f80;
                            *(int *)((char *)local_70a + 20) = (int)arg3;
                            local_70a->f70 = (S_00428FFC_mC *)*(int *)local_CCf;
                            local_70a->f74 = (S_00428FFC_mC *)*(int *)((char *)local_CCf + 4);
                            local_70a->f78 = (u8 *)*(int *)((char *)local_CCf + 8);
                            local_70a->f7C = local_CCf->f0C;
                            local_70a->f80 = arg4->f5C;
                            local_70a->f84 = (S_00428FFC_mC *)-0x1000000;
                            local_70a->f88 = arg4->f3C;
                            local_70a->f8C = arg4->f40;
                            local_70a->f90 = *(int *)local_D0b;
                            local_70a->f94 = *(int *)((char *)local_D0b + 4);
                            local_70a->f98 = (int *)*(int *)((char *)local_D0b + 8);
                            local_70a->fA0 = arg4->f60;
                            local_70a->fA4 = (int *)-0x1000000;
                            local_70a->fA8 = arg4->f44;
                            local_70a->fAC = arg4->f48;
                            local_70a->f9C = local_D0b->f0C;
                            local_70a->fB0 = *(int *)local_74d;
                            local_70a->fB4 = *(int *)((char *)local_74d + 4);
                            local_70a->fB8 = *(int *)((char *)local_74d + 8);
                            local_70a->fBC = local_74d->f0C;
                            local_70a->fC0 = arg4->f64;
                            local_70a->fC4 = (S_00428FFC_mC *)-0x1000000;
                            local_70a->fC8 = arg4->f4C;
                            local_70a->fCC = arg4->f50;
                        }
                    }
                }
                break;
            case 9:
            case 11:
            case 13:
                if (func_0067C523(arg0, (int)local_C4a)) {
                    local_7Cf = (S_0067B0F6_C *)(int)local_50n;
                    for (local_6Ce = 4; local_6Ce > 0; local_6Ce--) {
                        func_0066C8B0((int)local_C4a, local_84d, (int)local_64p);
                        func_0067B0F6((S_0067B0F6_8 *)(int)local_64p, local_7Cf);
                        local_84d += 12;
                        *(int *)&local_7Cf += 20;
                    }
                    local_CCf = (S_0066585A_mCC *)(int)local_50n;
                    local_D0b = (S_0066585A_mD0 *)(int)local_3Co;
                    local_74d = (S_0066585A_m74 *)(int)local_28m;
                    local_78c = (S_0066585A_m78 *)(int)local_14m;
                    if (local_CCf->f10 > 0.0 && (local_D0b->f10 > 0.0 && (local_74d->f10 > 0.0 && (local_78c->f10 > 0.0 && (local_CCf->f00 - local_D0b->f00) * (local_74d->f04 - local_D0b->f04) >= (local_CCf->f04 - local_D0b->f04) * (local_74d->f00 - local_D0b->f00))))) {
                        local_C8o = (local_CCf->f08 + local_D0b->f08 + local_74d->f08 + local_78c->f08) * 0.25f;
                        if (func_006651BE(*(int *)&local_C8o, (int)local_70a, (int)local_68o)) {
                            local_70a->f00 = 1e-45f;
                            *(int *)((char *)local_70a + 12) = (int)arg2;
                            *(int *)((char *)local_70a + 16) = (int)arg4->f80;
                            *(int *)((char *)local_70a + 20) = (int)arg3;
                            local_70a->f70 = (S_00428FFC_mC *)*(int *)local_CCf;
                            local_70a->f74 = (S_00428FFC_mC *)*(int *)((char *)local_CCf + 4);
                            local_70a->f78 = (u8 *)*(int *)((char *)local_CCf + 8);
                            local_70a->f7C = local_CCf->f0C;
                            local_70a->f80 = arg4->f5C;
                            local_70a->f84 = (S_00428FFC_mC *)-0x1000000;
                            local_70a->f88 = arg4->f3C;
                            local_70a->f8C = arg4->f40;
                            local_70a->f90 = *(int *)local_D0b;
                            local_70a->f94 = *(int *)((char *)local_D0b + 4);
                            local_70a->f98 = (int *)*(int *)((char *)local_D0b + 8);
                            local_70a->f9C = local_D0b->f0C;
                            local_70a->fA0 = arg4->f60;
                            local_70a->fA4 = (int *)-0x1000000;
                            local_70a->fA8 = arg4->f44;
                            local_70a->fAC = arg4->f48;
                            local_70a->fB0 = *(int *)local_74d;
                            local_70a->fB4 = *(int *)((char *)local_74d + 4);
                            local_70a->fB8 = *(int *)((char *)local_74d + 8);
                            local_70a->fBC = local_74d->f0C;
                            local_70a->fC0 = arg4->f64;
                            local_70a->fC4 = (S_00428FFC_mC *)-0x1000000;
                            local_70a->fC8 = arg4->f4C;
                            local_70a->fCC = arg4->f50;
                            local_70a->fD0 = local_78c->f00;
                            local_70a->fD4 = local_78c->f04;
                            local_70a->fD8 = (S_00428FFC_mC *)*(int *)((char *)local_78c + 8);
                            local_70a->fDC = local_78c->f0C;
                            local_70a->fE0 = arg4->f68;
                            local_70a->fE4 = -0x1000000;
                            local_70a->fE8 = arg4->f54;
                            local_70a->fEC = arg4->f58;
                        }
                    }
                }
            }
        }
    }
}

/* WHAT IT DOES: puts the faces of an object into the list that is sorted by depth.
 * HOW: For every group of faces a run of 240-byte records is taken from the pool. func_006651BE
 *      puts each record in the list by the depth of the first corner of the face; when the depth
 *      is in range, the record gets the kind (2 for the types up to 5, 3 above), the palette
 *      number of the face when f48 is 2, the object, the corners and the indices of the group.
 * Entry: arg0 the object: f8C its list of groups, f38 the number of 32-byte corners in a face.
 *      arg1 the graphics record.
 * Exit: the records are filled. Nothing happens when f8C or f90 is 0. */
/* @implements 0x0066641C ff7 func_0066641C */
void func_0066641C(S_0066641C_8 *arg0, S_0040AA70_m8 *arg1)
{
    int local_20k;
    S_00428FFC_mC *local_1Cl;
    S_00428FFC_mC *local_18g;
    int local_14e;
    S_00428FFC_mC *local_10c;
    S_006650EB_8 *local_Ch;
    S_0066641C_m8 *local_8g;
    u8 *local_4i;

    local_8g = arg0->f8C;
    if (local_8g && arg0->f90) {
        local_Ch = arg1->f920;
        if (arg0->f00 <= 5) {
            local_14e = 2;
        } else {
            local_14e = 3;
        }
        local_18g = 0;
        if (0) {
            /* left out by the compiler */
        }
        do {
            local_10c = func_00665083(local_8g->f08, local_Ch);
            if (local_10c) {
                local_1Cl = local_8g->f14;
                local_4i = local_8g->f28;
                for (local_20k = local_8g->f08; local_20k > 0; local_20k--) {
                    if (func_006651BE(*(int *)((char *)local_1Cl + 8), (int)local_10c, (int)local_Ch)) {
                        *(int *)local_10c = local_14e;
                        if (arg0->f48 == 2) {
                            *(int *)((char *)local_10c + 16) = *local_4i;
                        } else {
                            *(int *)((char *)local_10c + 16) = (int)local_18g;
                        }
                        local_10c->f64 = arg0;
                        local_10c->f68 = local_1Cl;
                        *(ColorWord *)&local_10c->f6C = *(ColorWord *)&local_8g->f20;
                    }
                    *(int *)&local_1Cl += arg0->f38 * 32;
                    local_4i++;
                    *(int *)&local_10c += 240;
                }
            }
            local_8g = local_8g->f00;
        } while (local_8g);
    }
}
