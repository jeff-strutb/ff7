#include "game.h"

/* @draft 0x006A4B20 ff7 func_006A4B20 */
void func_006A4B20(S_00428FFC_mC *arg0)
{
    if (arg0) {
        func_0065F610(*(int *)((char *)arg0 + 16), "C:\\lib\\src\\graphics\\sw\\sw_vert.cpp", 31);
        func_0065F610((int)arg0, "C:\\lib\\src\\graphics\\sw\\sw_vert.cpp", 32);
    }
}

/* @draft 0x006A4B54 ff7 func_006A4B54 */
S_00428FFC_mC *func_006A4B54(S_00428FFC_mC *arg0)
{
    S_00428FFC_mC *local_8a;
    S_00428FFC_mC *local_4i;

    local_4i = func_0065FA29(1, 80, "C:\\lib\\src\\graphics\\sw\\sw_vert.cpp", 40);
    if (local_4i) {
        *(int *)((char *)local_4i + 8) = (int)arg0;
        *(int *)((char *)local_4i + 16) = (int)func_0065FA29((int)arg0 + 1, 96, "C:\\lib\\src\\graphics\\sw\\sw_vert.cpp", 44);
        if (!*(int *)((char *)local_4i + 16)) {
            func_006A4B20(local_4i);
            local_4i = 0;
        } else {
            local_8a = (S_00428FFC_mC *)*(int *)((char *)local_4i + 16);
            *(int *)((char *)local_4i + 12) = (int)local_8a + 31 & ~0x1f;
        }
    }
    return local_4i;
}

/* @draft 0x006A4BD9 ff7 func_006A4BD9 */
void func_006A4BD9(S_00428FFC_mC *arg0, S_0040AA70_m8 *arg1)
{
    *(int *)((char *)arg0 + 20) = (int)arg1->f848;
    *(int *)((char *)arg0 + 24) = (int)arg1->f84C;
    *(int *)((char *)arg0 + 28) = (int)arg1->f850;
    arg0->f20 = arg1->f854;
    *(int *)((char *)arg0 + 36) = (int)arg1->f858 + 1;
    *(int *)((char *)arg0 + 40) = (int)arg1->f85C + 1;
}

/* @draft 0x006A4C3E ff7 func_006A4C3E */
void func_006A4C3E(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1)
{
    *(int *)((char *)arg1 + 44) = (int)arg0;
}

/* @draft 0x006A4C4C ff7 func_006A4C4C */
void func_006A4C4C(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1)
{
    arg1->f30 = arg0;
}

/* @draft 0x006A4C5A ff7 func_006A4C5A */
void func_006A4C5A(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2)
{
    *(int *)((char *)arg2 + 44) = (int)arg0;
    arg2->f30 = arg1;
}

/* @draft 0x006A4C71 ff7 func_006A4C71 */
void func_006A4C71(float arg0, S_00428FFC_mC *arg1, S_00428FFC_mC *arg2)
{
    arg2->f34 = (S_00428FFC_mC *)*(int *)&arg0;
    arg2->f38 = arg1;
    arg2->f4C = (S_00428FFC_mC *)(int)arg0;
}

/* @draft 0x006A4C96 ff7 func_006A4C96 */
void func_006A4C96(S_00428FFC_mC *arg0, S_005F42BB_m4 *arg1, S_00428FFC_mC *arg2)
{
    arg2->f3C = arg0;
    arg2->f40 = arg1;
}

/* @draft 0x006A4CAD ff7 func_006A4CAD */
void func_006A4CAD(S_006A4CAD_8 *arg0, int *arg1)
{
    S_006A4CAD_mC *local_Cb;
    S_006A4CAD_m8 *local_8;
    S_006A4CAD_m4 *local_4i;

    if (!arg0->f3C) {
        local_4i = (S_006A4CAD_m4 *)arg1[99];
        local_8 = arg0->f38;
        arg0->f00 = arg1[arg0->f2C + 2542];
        arg0->f04 = arg1[arg0->f34 + 2542];
        arg0->f08 *= local_4i->f38;
        arg0->f40 = local_8->f18 * local_4i->f3C;
        arg0->f44 = local_8->f1C * local_4i->f40;
        local_Cb = (S_006A4CAD_mC *)((int)local_8 + 16);
        arg0->f48 = arg1[*(u8 *)((char *)local_Cb + 2) + 2542];
        arg0->f4C = arg1[*(u8 *)((char *)local_Cb + 1) + 2542];
        arg0->f50 = arg1[*(u8 *)local_Cb + 2542];
        arg0->f54 = local_Cb->f00;
    }
}

/* @draft 0x006A4D95 ff7 func_006A4D95 */
void func_006A4D95(S_006A4D95_8 *arg0, int *arg1)
{
    int *local_Cb;
    int local_8;
    S_006A4D95_m4 *local_4i;

    if (!arg0->f3C) {
        local_4i = (S_006A4D95_m4 *)arg1[99];
        local_8 = arg0->f38;
        arg0->f00 = arg1[arg0->f2C + 2542];
        arg0->f04 = arg1[arg0->f34 + 2542];
        arg0->f08 *= local_4i->f38;
        local_Cb = (int *)(local_8 + 16);
        arg0->f54 = *local_Cb;
    }
}

/* @draft 0x006A4E0E ff7 func_006A4E0E */
void func_006A4E0E(S_006A4E0E_8 *arg0, int *arg1)
{
    int *local_Cb;
    int local_8;
    int local_4i;

    if (!arg0->f3C) {
        local_4i = arg1[99];
        local_8 = arg0->f38;
        arg0->f00 = arg1[arg0->f2C + 2542];
        arg0->f04 = arg1[arg0->f34 + 2542];
        local_Cb = (int *)(local_8 + 16);
        arg0->f54 = *local_Cb;
    }
}

/* @draft 0x006A4E75 ff7 func_006A4E75 */
void func_006A4E75(S_006A4E75_8 *arg0, int *arg1)
{
    S_006A4E75_m8 *local_8a;
    S_006A4E75_m4 *local_4i;

    if (!arg0->f3C) {
        local_4i = (S_006A4E75_m4 *)arg1[99];
        local_8a = arg0->f38;
        arg0->f00 = arg1[arg0->f2C + 2542];
        arg0->f04 = arg1[arg0->f34 + 2542];
        arg0->f08 *= local_4i->f38;
        arg0->f40 = local_8a->f18 * local_4i->f3C;
        arg0->f44 = local_8a->f1C * local_4i->f40;
    }
}

/* @draft 0x006A4EFE ff7 func_006A4EFE */
void func_006A4EFE(S_006A4EFE_8 *arg0, int *arg1)
{
    S_006A4EFE_m8 *local_8a;
    S_006A4EFE_m4 *local_4i;

    if (!arg0->f3C) {
        local_4i = (S_006A4EFE_m4 *)arg1[99];
        local_8a = arg0->f38;
        arg0->f00 = arg1[arg0->f2C + 2542];
        arg0->f04 = arg1[arg0->f34 + 2542];
        arg0->f40 = local_8a->f18 * local_4i->f3C;
        arg0->f44 = local_8a->f1C * local_4i->f40;
    }
}

/* @draft 0x006A4F75 ff7 func_006A4F75 */
void func_006A4F75(S_006A4F75_8 *arg0, int *arg1)
{
    S_006A4F75_mC *local_Cb;
    int local_8;
    S_006A4F75_m4 *local_4i;

    if (!arg0->f3C) {
        local_4i = (S_006A4F75_m4 *)arg1[99];
        local_8 = arg0->f38;
        arg0->f00 = arg1[arg0->f2C + 2542];
        arg0->f04 = arg1[arg0->f34 + 2542];
        arg0->f08 *= local_4i->f38;
        local_Cb = (S_006A4F75_mC *)(local_8 + 16);
        arg0->f48 = arg1[*(u8 *)((char *)local_Cb + 2) + 2542];
        arg0->f4C = arg1[*(u8 *)((char *)local_Cb + 1) + 2542];
        arg0->f50 = arg1[*(u8 *)local_Cb + 2542];
        arg0->f54 = local_Cb->f00;
    }
}

/* @draft 0x006A5039 ff7 func_006A5039 */
void func_006A5039(S_006A5039_8 *arg0, int *arg1)
{
    S_006A5039_mC *local_Cb;
    int local_8;
    int local_4i;

    if (!arg0->f3C) {
        local_4i = arg1[99];
        local_8 = arg0->f38;
        arg0->f00 = arg1[arg0->f2C + 2542];
        arg0->f04 = arg1[arg0->f34 + 2542];
        local_Cb = (S_006A5039_mC *)(local_8 + 16);
        arg0->f48 = arg1[*(u8 *)((char *)local_Cb + 2) + 2542];
        arg0->f4C = arg1[*(u8 *)((char *)local_Cb + 1) + 2542];
        arg0->f50 = arg1[*(u8 *)local_Cb + 2542];
        arg0->f54 = local_Cb->f00;
    }
}

/* WHAT IT DOES: Transforms, projects and clips the vertices of a model for the software renderer.
 * HOW: Hand-written assembly in the original. Every vertex goes through the matrix. One in front
 *      of the eye is divided by its depth; when the depth lies between 0 and 1 the position is
 *      turned into fixed point and compared with the four sides of the picture, and a vertex
 *      inside is passed to the routine for its colour and texture. What is wrong with a vertex is
 *      kept as flags: left, right, above, below, nearer than 0, beyond 1, behind the eye. When
 *      there are more vertices than room only a message is printed.
 * Entry: number of vertices, the vertices, the vertex buffer with matrix and picture sides, the
 *      graphics state.
 * Exit: nothing; the buffer is filled, and it holds the flags that any vertex has and those that
 *      all have. */
/* @draft 0x006A50EB ff7 func_006A50EB */
void func_006A50EB(int count, int source, int buffer, int graphics)
{
    float transformed[4];
    S_006B3A81_m1498 *vertex;
    S_006A5251_mC *screen;
    S_006A5251_10 *output;
    S_006A5251_m10 *routines;
    int flags;

    vertex = (S_006B3A81_m1498 *)source;
    output = (S_006A5251_10 *)buffer;
    screen = output->f0C;
    output->f00 = 0;
    output->f04 = -1;
    routines = (S_006A5251_m10 *)(graphics + 340);
    if (count <= output->f08) {
        do {
            func_0066C8B0(*(int *)(buffer + 48), (int)vertex, (int)transformed);
            screen->f38 = vertex;
            screen->f3C = 0;
            screen->f20 = 0;
            screen->f24 = 0;
            if (transformed[3] > 0.0f) {
                func_0067B154((S_0067B154_8 *)transformed, (S_006AEDD1_10 *)screen);
                if (*(int *)&screen->f08 & 0x80000000) {
                    flags = 16;
                } else if (screen->f08 < 1.0f) {
                    func_006B1DE4(screen->f00, (int)screen + 40);
                    func_006B1DE4(screen->f04, (int)screen + 48);
                    flags = 0;
                    if (screen->f2C < output->f14) {
                        flags |= 1;
                    }
                    if (screen->f2C > output->f24) {
                        flags |= 2;
                    }
                    if (screen->f34 < output->f18) {
                        flags |= 4;
                    }
                    if (screen->f34 > output->f28) {
                        flags |= 8;
                    }
                    if (!flags) {
                        ((void (*)(S_006A5251_mC *, int))routines->f1C)(screen, graphics);
                        *(u8 *)&screen->f20 = 1;
                    }
                } else {
                    flags = 32;
                }
            } else {
                flags = 256;
            }
            screen->f24 = flags;
            output->f00 |= flags;
            output->f04 &= flags;
            count--;
            vertex++;
            *(int *)&screen += 96;
        } while (count > 0);
    } else {
        func_006648F0("ERROR: SW VERTEX OVERFLOW \n");
    }
}

/* @draft 0x006A5251 ff7 func_006A5251 */
void func_006A5251(int arg0, S_006B3A81_m1498 *arg1, S_006A5251_10 *arg2, int arg3)
{
    int local_14i;
    S_006A5251_m10 *local_10d;
    S_006A5251_mC *local_Cf;
    S_006B3A81_m1498 *local_8f;
    int local_4i;

    local_8f = arg1;
    local_Cf = arg2->f0C;
    arg2->f00 = 0;
    arg2->f04 = -1;
    local_10d = (S_006A5251_m10 *)(arg3 + 340);
    if (arg0 <= arg2->f08) {
        for (local_4i = arg0; local_4i > 0; local_4i--) {
            local_Cf->f38 = local_8f;
            local_Cf->f20 = 0;
            local_Cf->f3C = 0;
            local_Cf->f24 = 0;
            if (local_8f->f0C > 0.0f) {
                local_Cf->f00 = *(int *)local_8f;
                local_Cf->f04 = *(int *)((char *)local_8f + 4);
                local_Cf->f08 = local_8f->f08;
                local_Cf->f0C = *(int *)((char *)local_8f + 12);
                local_14i = *(int *)((char *)local_Cf + 8);
                if (!(local_14i & ~0x7fffffff)) {
                    if (local_Cf->f08 < 1.0f) {
                        func_006B1DE4(local_Cf->f00, (int)local_Cf + 40);
                        func_006B1DE4(local_Cf->f04, (int)local_Cf + 48);
                        if (local_Cf->f2C < arg2->f14) {
                            local_Cf->f24 |= 1;
                        }
                        if (local_Cf->f2C > arg2->f24) {
                            local_Cf->f24 |= 2;
                        }
                        if (local_Cf->f34 < arg2->f18) {
                            local_Cf->f24 |= 4;
                        }
                        if (local_Cf->f34 > arg2->f28) {
                            local_Cf->f24 |= 8;
                        }
                        if (!local_Cf->f24) {
                            ((int (*)(int, int))local_10d->f1C)((int)local_Cf, arg3);
                            local_Cf->f20 = 1;
                        }
                    } else {
                        local_Cf->f24 = 32;
                    }
                } else {
                    local_Cf->f24 = 16;
                }
            } else {
                local_Cf->f24 = 256;
            }
            arg2->f00 |= local_Cf->f24;
            arg2->f04 &= local_Cf->f24;
            local_8f++;
            *(int *)&local_Cf += 96;
        }
    } else {
        func_006648F0("ERROR: SW VERTEX OVERFLOW \n");
    }
}

/* WHAT IT DOES: Finishes a vertex on the screen: position, scaled depth, texture coordinates and
 *      colour. Nothing is known to reach it.
 * HOW: Hand-written assembly in the original. A vertex that has the mark is left alone. The whole
 *      parts of x and y become floats through a table.
 * Entry: the vertex on the screen and the graphics state.
 * Exit: nothing; the vertex is changed. */
/* @draft 0x006A547A ff7 func_006A547A */
void func_006A547A(S_006A547A_8 *arg0, int *arg1)
{
    if (!arg0->f3C) {
        arg0->f00 = arg1[arg0->f2C + 2542];
        arg0->f04 = arg1[arg0->f34 + 2542];
        arg0->f08 *= *(float *)((char *)arg1[99] + 56);
        arg0->f40 = arg0->f38->f18 * *(float *)((char *)arg1[99] + 60);
        arg0->f44 = arg0->f38->f1C * *(float *)((char *)arg1[99] + 64);
        arg0->f48 = arg1[*(u8 *)((char *)arg0->f38 + 18) + 2542];
        arg0->f4C = arg1[*(u8 *)((char *)arg0->f38 + 17) + 2542];
        arg0->f50 = arg1[*(u8 *)((char *)arg0->f38 + 16) + 2542];
        arg0->f54 = arg0->f38->f10;
    }
}

/* WHAT IT DOES: Finishes a vertex on the screen: position, scaled depth and the colour as one
 *      word.
 * HOW: Hand-written assembly in the original. A vertex that has the mark is left alone. The whole
 *      parts of x and y become floats through a table.
 * Entry: the vertex on the screen and the graphics state. Reached through a table of vertex
 *      routines.
 * Exit: nothing; the vertex is changed. */
/* @draft 0x006A54EF ff7 func_006A54EF */
void func_006A54EF(S_006A54EF_8 *arg0, int *arg1)
{
    if (!arg0->f3C) {
        arg0->f00 = arg1[arg0->f2C + 2542];
        arg0->f04 = arg1[arg0->f34 + 2542];
        arg0->f08 *= *(float *)((char *)arg1[99] + 56);
        arg0->f54 = arg0->f38->f10;
    }
}

/* WHAT IT DOES: Finishes a vertex on the screen: position and the colour as one word.
 * HOW: Hand-written assembly in the original. A vertex that has the mark is left alone. The whole
 *      parts of x and y become floats through a table.
 * Entry: the vertex on the screen and the graphics state. Reached through a table of vertex
 *      routines.
 * Exit: nothing; the vertex is changed. */
/* @draft 0x006A5535 ff7 func_006A5535 */
void func_006A5535(S_006A5535_8 *arg0, int *arg1)
{
    if (!arg0->f3C) {
        arg0->f00 = arg1[arg0->f2C + 2542];
        arg0->f04 = arg1[arg0->f34 + 2542];
        arg0->f54 = arg0->f38->f10;
    }
}

/* WHAT IT DOES: Finishes a vertex on the screen: position, scaled depth and texture coordinates.
 * HOW: Hand-written assembly in the original. A vertex that has the mark is left alone. The whole
 *      parts of x and y become floats through a table.
 * Entry: the vertex on the screen and the graphics state. Reached through a table of vertex
 *      routines.
 * Exit: nothing; the vertex is changed. */
/* @draft 0x006A5572 ff7 func_006A5572 */
void func_006A5572(S_006A5572_8 *arg0, int *arg1)
{
    if (!arg0->f3C) {
        arg0->f00 = arg1[arg0->f2C + 2542];
        arg0->f04 = arg1[arg0->f34 + 2542];
        arg0->f08 *= *(float *)((char *)arg1[99] + 56);
        arg0->f40 = arg0->f38->f18 * *(float *)((char *)arg1[99] + 60);
        arg0->f44 = arg0->f38->f1C * *(float *)((char *)arg1[99] + 64);
    }
}

/* WHAT IT DOES: Finishes a vertex on the screen: position and texture coordinates.
 * HOW: Hand-written assembly in the original. A vertex that has the mark is left alone. The whole
 *      parts of x and y become floats through a table.
 * Entry: the vertex on the screen and the graphics state. Reached through a table of vertex
 *      routines.
 * Exit: nothing; the vertex is changed. */
/* @draft 0x006A55C4 ff7 func_006A55C4 */
void func_006A55C4(S_006A55C4_8 *arg0, int *arg1)
{
    if (!arg0->f3C) {
        arg0->f00 = arg1[arg0->f2C + 2542];
        arg0->f04 = arg1[arg0->f34 + 2542];
        arg0->f40 = arg0->f38->f18 * *(float *)((char *)arg1[99] + 60);
        arg0->f44 = arg0->f38->f1C * *(float *)((char *)arg1[99] + 64);
    }
}

/* WHAT IT DOES: Finishes a vertex on the screen: position, scaled depth and texture coordinates. Nothing is known to reach it.
 * HOW: Hand-written assembly in the original. A vertex that has the mark is left alone. The whole
 *      parts of x and y become floats through a table.
 * Entry: the vertex on the screen and the graphics state.
 * Exit: nothing; the vertex is changed. */
/* @draft 0x006A560D ff7 func_006A560D */
void func_006A560D(S_006A5572_8 *vertex, int *graphics)
{
    if (!vertex->f3C) {
        vertex->f00 = graphics[vertex->f2C + 2542];
        vertex->f04 = graphics[vertex->f34 + 2542];
        vertex->f08 *= *(float *)((char *)graphics[99] + 56);
        vertex->f40 = vertex->f38->f18 * *(float *)((char *)graphics[99] + 60);
        vertex->f44 = vertex->f38->f1C * *(float *)((char *)graphics[99] + 64);
    }
}

/* WHAT IT DOES: Finishes a vertex on the screen: position, scaled depth and colour.
 * HOW: Hand-written assembly in the original. A vertex that has the mark is left alone. The whole
 *      parts of x and y become floats through a table.
 * Entry: the vertex on the screen and the graphics state. Reached through a table of vertex
 *      routines.
 * Exit: nothing; the vertex is changed. */
/* @draft 0x006A5661 ff7 func_006A5661 */
void func_006A5661(S_006A5661_8 *arg0, int *arg1)
{
    if (!arg0->f3C) {
        arg0->f00 = arg1[arg0->f2C + 2542];
        arg0->f04 = arg1[arg0->f34 + 2542];
        arg0->f08 *= *(float *)((char *)arg1[99] + 56);
        arg0->f48 = arg1[*(u8 *)((char *)arg0->f38 + 18) + 2542];
        arg0->f4C = arg1[*(u8 *)((char *)arg0->f38 + 17) + 2542];
        arg0->f50 = arg1[*(u8 *)((char *)arg0->f38 + 16) + 2542];
        arg0->f54 = arg0->f38->f10;
    }
}

/* WHAT IT DOES: Finishes a vertex on the screen: position and colour.
 * HOW: Hand-written assembly in the original. A vertex that has the mark is left alone. The whole
 *      parts of x and y become floats through a table.
 * Entry: the vertex on the screen and the graphics state. Reached through a table of vertex
 *      routines.
 * Exit: nothing; the vertex is changed. */
/* @draft 0x006A56C4 ff7 func_006A56C4 */
void func_006A56C4(S_006A56C4_8 *arg0, int *arg1)
{
    if (!arg0->f3C) {
        arg0->f00 = arg1[arg0->f2C + 2542];
        arg0->f04 = arg1[arg0->f34 + 2542];
        arg0->f48 = arg1[*(u8 *)((char *)arg0->f38 + 18) + 2542];
        arg0->f4C = arg1[*(u8 *)((char *)arg0->f38 + 17) + 2542];
        arg0->f50 = arg1[*(u8 *)((char *)arg0->f38 + 16) + 2542];
        arg0->f54 = arg0->f38->f10;
    }
}
