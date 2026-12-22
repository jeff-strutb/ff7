#include "game.h"

/* The part of the light record that holds the fog. */
struct FogState {
    char _00[380];
    int kind;
    int farColor;           /* from farDepth on */
    float depth;
    int color;              /* what belongs to depth */
    float nearDepth;        /* up to here there is no fog */
    float farDepth;
    char _194[8];
    int matrix;
    float scale;            /* from a depth to an entry of colors */
    int colors[1];
};

/* @draft 0x0068BE50 ff7 func_0068BE50 */
void func_0068BE50(int arg0, S_00428FFC_mC *arg1)
{
    int local_14i;
    S_0069F135_m28 *local_10d;
    S_0064F840_C *local_Cf;
    S_0068DC65_m8 *local_8f;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8f = func_0066FB56(arg0, arg1, local_4i);
    if (local_8f) {
        local_Cf = local_8f->f18;
        if (local_Cf) {
            local_10d = local_8f->f08;
            for (local_14i = 0; local_14i < local_8f->f04; local_14i++) {
                local_Cf++;
                local_10d++;
            }
        }
        func_0066FB04(arg0, arg1, local_4i);
    }
}

/* @draft 0x0068BEDC ff7 func_0068BEDC */
void func_0068BEDC(S_00428FFC_mC *arg0)
{
    int local_4i;

    if (arg0) {
        for (local_4i = 0; local_4i < *(int *)((char *)arg0 + 16); local_4i++) {
            func_0068BE50(local_4i, arg0);
        }
    }
}

/* WHAT IT DOES: Adds two colours and stores the sum as bytes.
 * HOW: The rounding is hand-written assembly in the original. Every sum is kept between 0 and 1,
 *      then multiplied by 255 and rounded.
 * Entry: two colours of three floats, the place for three bytes.
 * Exit: nothing; three bytes are written. */
/* @draft 0x0068BF19 ff7 func_0068BF19 */
void func_0068BF19(int first, int second, int result)
{
    float sum;
    int i;

    for (i = 2; i >= 0; i--) {
        sum = ((float *)second)[i] + ((float *)first)[i];
        if (sum < 0.0f) {
            sum = 0.0f;
        }
        if (sum > 1.0f) {
            sum = 1.0f;
        }
        sum *= 255.0f;
        ((u8 *)result)[i] = (u8)func_006B2510(sum);
    }
}

/* WHAT IT DOES: Multiplies two colours with each other and stores the product as bytes.
 * HOW: The rounding is hand-written assembly in the original. Every product is multiplied by 255
 *      and rounded.
 * Entry: two colours of three floats, the place for three bytes.
 * Exit: nothing; three bytes are written. */
/* @draft 0x0068C02E ff7 func_0068C02E */
void func_0068C02E(int first, int second, int result)
{
    float product;
    int i;

    for (i = 2; i >= 0; i--) {
        product = ((float *)second)[i] * ((float *)first)[i] * 255.0f;
        ((u8 *)result)[i] = (u8)func_006B2510(product);
    }
}

/* WHAT IT DOES: Multiplies two colours with each other and stores the product as bytes.
 * HOW: The rounding is hand-written assembly in the original. Every product is multiplied by 1 /
 *      255 and rounded.
 * Entry: two colours of three floats, the place for three bytes.
 * Exit: nothing; three bytes are written. */
/* @draft 0x0068C0A7 ff7 func_0068C0A7 */
void func_0068C0A7(int first, int second, int result)
{
    float product;
    int i;

    for (i = 2; i >= 0; i--) {
        product = ((float *)second)[i] * ((float *)first)[i] * 0.003921568859368563f;
        ((u8 *)result)[i] = (u8)func_006B2510(product);
    }
}

/* WHAT IT DOES: Lights a vertex and stores its colour as bytes. Nothing is known to reach it.
 * HOW: The rounding is hand-written assembly in the original. The products of the normal with the
 *      rows of the light matrix give the strength of the three channels: below 0 the byte is 0,
 *      from 1 on it is the byte of the colour itself, in between it is the rounded product with
 *      the scale.
 * Entry: light matrix, normal, scale of the three channels, the full colour as bytes, the place
 *      for three bytes.
 * Exit: nothing; three bytes are written. */
/* @draft 0x0068C120 ff7 func_0068C120 */
void func_0068C120(int lights, int normal, float *scale, u8 *full, u8 *result)
{
    float light[3];
    float value;
    int i;

    func_0066CA58(lights, normal, (int)light);
    for (i = 2; i >= 0; i--) {
        if (light[i] < 0.0f) {
            result[i] = 0;
        } else if (!(light[i] < 1.0f)) {
            result[i] = full[i];
        } else {
            value = scale[i] * light[i];
            result[i] = (u8)func_006B2510(value);
        }
    }
}

/* WHAT IT DOES: Lights a vertex and stores its colour as bytes.
 * HOW: The rounding is hand-written assembly in the original. The products of the normal with the
 *      rows of the light matrix give the strength of the three channels: below 0 the byte is 0,
 *      otherwise it is the product with the scale, rounded and at most 255.
 * Entry: light matrix, normal, scale of the three channels, a value that is not used, the place
 *      for three bytes.
 * Exit: nothing; three bytes are written. */
/* @draft 0x0068C235 ff7 func_0068C235 */
void func_0068C235(int lights, int normal, int scale, int unused, int result)
{
    float light[3];
    float value;
    int i;

    func_0066CA58(lights, normal, (int)light);
    for (i = 2; i >= 0; i--) {
        if (light[i] < 0.0f) {
            ((u8 *)result)[i] = 0;
        } else {
            value = ((float *)scale)[i] * light[i];
            if (!(value < 255.0f)) {
                ((u8 *)result)[i] = 255;
            } else {
                ((u8 *)result)[i] = (u8)func_006B2510(value);
            }
        }
    }
}

/* WHAT IT DOES: Lights a vertex that has a colour of its own and stores the result as bytes.
 * HOW: The rounding is hand-written assembly in the original. The products of the normal with the
 *      rows of the light matrix give the strength of the three channels: below 0 the byte is 0.
 *      The product with the scale is compared with 255: from there on the byte is the one of the
 *      colour itself, below it is rounded after the factor of the channel.
 * Entry: the colour as bytes in a word, its factors, light matrix, normal, scale of the three
 *      channels, a value that is not used, the place for three bytes.
 * Exit: nothing; three bytes are written. */
/* @draft 0x0068C33C ff7 func_0068C33C */
void func_0068C33C(int color, int factors, int lights, int normal, int scale, int unused, int result)
{
    float light[3];
    float value;
    double product;
    int whole;
    int i;

    func_0066CA58(lights, normal, (int)light);
    for (i = 2; i >= 0; i--) {
        if (light[i] < 0.0f) {
            ((u8 *)result)[i] = 0;
        } else {
            value = ((float *)scale)[i] * light[i];
            if (!(value < 255.0f)) {
                ((u8 *)result)[i] = ((u8 *)&color)[i];
            } else {
                product = (double)value * ((float *)factors)[i];
                whole = (int)product;
                product -= whole;
                if (product > 0.5 || (product == 0.5 && (whole & 1))) {
                    whole++;
                } else if (product < -0.5 || (product == -0.5 && (whole & 1))) {
                    whole--;
                }
                ((u8 *)result)[i] = (u8)whole;
            }
        }
    }
}

/* WHAT IT DOES: Lights a vertex, not below the ambient light, and stores its colour as bytes.
 * HOW: The rounding is hand-written assembly in the original. The products of the normal with the
 *      rows of the light matrix give the strength of the three channels. Below the fourth number
 *      of the row that number stands in its place. The product with the scale is rounded and at
 *      most 255; the check is left out for the fourth number.
 * Entry: light matrix, normal, scale of the three channels, a value that is not used, the place
 *      for three bytes.
 * Exit: nothing; three bytes are written. */
/* @draft 0x0068C45A ff7 func_0068C45A */
void func_0068C45A(int lights, int normal, int scale, int unused, int result)
{
    float light[3];
    float value;
    int i;

    func_0066CA58(lights, normal, (int)light);
    for (i = 2; i >= 0; i--) {
        if (light[i] < ((float (*)[4])lights)[i][3]) {
            value = ((float *)scale)[i] * ((float (*)[4])lights)[i][3];
            ((u8 *)result)[i] = (u8)func_006B2510(value);
        } else {
            value = ((float *)scale)[i] * light[i];
            if (!(value < 255.0f)) {
                ((u8 *)result)[i] = 255;
            } else {
                ((u8 *)result)[i] = (u8)func_006B2510(value);
            }
        }
    }
}

/* WHAT IT DOES: Lights a vertex that has a colour of its own, not below the ambient light, and
 *      stores the result as bytes.
 * HOW: The rounding is hand-written assembly in the original. The products of the normal with the
 *      rows of the light matrix give the strength of the three channels. Below the fourth number
 *      of the row that number stands in its place. The product with the scale is rounded after the
 *      factor of the channel; from 255 on the byte is the one of the colour itself. The check is
 *      left out for the fourth number.
 * Entry: the colour as bytes in a word, its factors, light matrix, normal, scale of the three
 *      channels, a value that is not used, the place for three bytes.
 * Exit: nothing; three bytes are written. */
/* @draft 0x0068C5A5 ff7 func_0068C5A5 */
void func_0068C5A5(int color, int factors, int lights, int normal, int scale, int unused, int result)
{
    float light[3];
    float value;
    double product;
    int whole;
    int i;

    func_0066CA58(lights, normal, (int)light);
    for (i = 2; i >= 0; i--) {
        if (light[i] < ((float (*)[4])lights)[i][3]) {
            value = ((float *)scale)[i] * ((float (*)[4])lights)[i][3];
            product = (double)value * ((float *)factors)[i];
            whole = (int)product;
            product -= whole;
            if (product > 0.5 || (product == 0.5 && (whole & 1))) {
                whole++;
            } else if (product < -0.5 || (product == -0.5 && (whole & 1))) {
                whole--;
            }
            ((u8 *)result)[i] = (u8)whole;
        } else {
            value = ((float *)scale)[i] * light[i];
            if (!(value < 255.0f)) {
                ((u8 *)result)[i] = ((u8 *)&color)[i];
            } else {
                product = (double)value * ((float *)factors)[i];
                whole = (int)product;
                product -= whole;
                if (product > 0.5 || (product == 0.5 && (whole & 1))) {
                    whole++;
                } else if (product < -0.5 || (product == -0.5 && (whole & 1))) {
                    whole--;
                }
                ((u8 *)result)[i] = (u8)whole;
            }
        }
    }
}

/* @draft 0x0068C718 ff7 func_0068C718 */
void func_0068C718(S_00428FFC_mC *arg0, int arg1, S_00428FFC_mC *arg2)
{
    int local_10i;
    S_0069F135_m28 *local_Cd;
    S_0068DC65_m8 *local_8e;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8e = func_0066FB56(arg1, arg2, local_4i);
    if (local_8e) {
        local_Cd = local_8e->f08;
        for (local_10i = 0; local_10i < local_8e->f04; local_10i++) {
            local_Cd->f10 = arg0;
            local_Cd++;
        }
        func_0066FB04(arg1, arg2, local_4i);
    }
}

/* @draft 0x0068C795 ff7 func_0068C795 */
void func_0068C795(u8 arg0, int arg1, S_00428FFC_mC *arg2)
{
    int local_14i;
    S_0069F135_m28 *local_10d;
    int local_Cf[1];
    S_0068DC65_m8 *local_8f;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8f = func_0066FB56(arg1, arg2, local_4i);
    if (local_8f) {
        local_10d = local_8f->f08;
        for (local_14i = 0; local_14i < local_8f->f04; local_14i++) {
            local_Cf[0] = (int)local_10d->f10;
            *(u8 *)((char *)local_Cf + 3) = arg0;
            local_10d->f10 = (S_00428FFC_mC *)local_Cf[0];
            local_10d++;
        }
        func_0066FB04(arg1, arg2, local_4i);
    }
}

/* @draft 0x0068C821 ff7 func_0068C821 */
void func_0068C821(int arg0, int arg1, S_00428FFC_mC *arg2)
{
    int local_18i;
    S_0069F135_m28 *local_14d;
    u8 local_10c[8];
    S_0068DC65_m8 *local_8f;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8f = func_0066FB56(arg1, arg2, local_4i);
    if (local_8f) {
        *(int *)((char *)local_10c + 4) = (int)local_8f->f18;
        if (*(int *)((char *)local_10c + 4)) {
            local_14d = local_8f->f08;
            for (local_18i = 0; local_18i < local_8f->f04; local_18i++) {
                *(int *)local_10c = *(int *)((char *)*(int *)((char *)local_10c + 4) + 20);
                local_10c[3] = 255;
                local_10c[2] = local_10c[2] * arg0 / 255;
                local_10c[1] = local_10c[1] * arg0 / 255;
                local_10c[0] = local_10c[0] * arg0 / 255;
                local_14d->f10 = (S_00428FFC_mC *)*(int *)local_10c;
                *(int *)((char *)local_10c + 4) += 24;
                local_14d++;
            }
        }
        func_0066FB04(arg1, arg2, local_4i);
    }
}

/* @draft 0x0068C913 ff7 func_0068C913 */
void func_0068C913(int arg0, S_0068BA18_10 *arg1, int arg2, S_00428FFC_mC *arg3)
{
    int local_10i;
    S_0069F135_m28 *local_Cd;
    S_0068DC65_m8 *local_8e;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8e = func_0066FB56(arg2, arg3, local_4i);
    if (local_8e) {
        local_Cd = local_8e->f08;
        for (local_10i = 0; local_10i < local_8e->f04; local_10i++) {
            ((int (*)(int, int))arg0)((int)local_Cd + 16, (int)arg1);
            local_Cd++;
        }
        func_0066FB04(arg2, arg3, local_4i);
    }
}

/* @draft 0x0068C998 ff7 func_0068C998 */
void func_0068C998(int arg0, int arg1, S_00428FFC_mC *arg2)
{
    int local_10i;
    S_0069F135_m28 *local_Cd;
    S_0068DC65_m8 *local_8e;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8e = func_0066FB56(arg1, arg2, local_4i);
    if (local_8e) {
        local_Cd = local_8e->f08;
        for (local_10i = 0; local_10i < local_8e->f04; local_10i++) {
            ((int (*)(int, int))arg0)((int)local_Cd, (int)local_Cd + 16);
            local_Cd++;
        }
        func_0066FB04(arg1, arg2, local_4i);
    }
}

/* @draft 0x0068CA1D ff7 func_0068CA1D */
void func_0068CA1D(int arg0, int arg1, S_00428FFC_mC *arg2)
{
    int local_14i;
    S_0069F135_m28 *local_10d;
    S_0064F840_C *local_Cf;
    S_0068DC65_m8 *local_8f;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8f = func_0066FB56(arg1, arg2, local_4i);
    if (local_8f) {
        local_Cf = local_8f->f18;
        if (local_Cf) {
            local_10d = local_8f->f08;
            for (local_14i = 0; local_14i < local_8f->f04; local_14i++) {
                ((int (*)(int, int, int))arg0)((int)local_Cf + 20, (int)local_10d, (int)local_10d + 16);
                local_Cf++;
                local_10d++;
            }
        }
        func_0066FB04(arg1, arg2, local_4i);
    }
}

/* @draft 0x0068CAC1 ff7 func_0068CAC1 */
void func_0068CAC1(int arg0, S_00428FFC_mC *arg1)
{
    int local_14i;
    S_0069F135_m28 *local_10d;
    S_0064F840_C *local_Cf;
    S_0068DC65_m8 *local_8f;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8f = func_0066FB56(arg0, arg1, local_4i);
    if (local_8f) {
        local_Cf = local_8f->f18;
        if (local_Cf) {
            local_10d = local_8f->f08;
            for (local_14i = 0; local_14i < local_8f->f04; local_14i++) {
                local_10d->f10 = local_Cf->f14;
                local_10d++;
                local_Cf++;
            }
        }
        func_0066FB04(arg0, arg1, local_4i);
    }
}

/* @draft 0x0068CB59 ff7 func_0068CB59 */
void func_0068CB59(int arg0, S_00428FFC_mC *arg1)
{
    int local_14i;
    S_0069F135_m28 *local_10d;
    S_0064F840_C *local_Cf;
    S_0068DC65_m8 *local_8f;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8f = func_0066FB56(arg0, arg1, local_4i);
    if (local_8f) {
        local_Cf = local_8f->f18;
        if (local_Cf) {
            local_10d = local_8f->f08;
            for (local_14i = 0; local_14i < local_8f->f04; local_14i++) {
                local_Cf->f14 = local_10d->f10;
                func_0069A610((int)local_Cf->f14, (S_0069A610_C *)((int)local_Cf + 4));
                local_10d++;
                local_Cf++;
            }
        }
        func_0066FB04(arg0, arg1, local_4i);
    }
}

/* @draft 0x0068CC07 ff7 func_0068CC07 */
void func_0068CC07(S_00428FFC_mC *arg0, S_00428FFC_mC *arg1)
{
    int local_4i;

    if (arg1) {
        for (local_4i = 0; local_4i < *(int *)((char *)arg1 + 16); local_4i++) {
            func_0068C718(arg0, local_4i, arg1);
        }
    }
}

/* @draft 0x0068CC48 ff7 func_0068CC48 */
void func_0068CC48(u8 arg0, S_00428FFC_mC *arg1)
{
    int local_4i;

    if (arg1) {
        for (local_4i = 0; local_4i < *(int *)((char *)arg1 + 16); local_4i++) {
            func_0068C795(arg0, local_4i, arg1);
        }
    }
}

/* @draft 0x0068CC89 ff7 func_0068CC89 */
void func_0068CC89(int arg0, S_00428FFC_mC *arg1)
{
    int local_34h[4];
    int local_24f;
    S_0069F135_m28 *local_20d;
    int local_1Cf;
    S_0068DC65_m8 *local_18a;
    S_0040AA70_m8 *local_14o;
    int local_10m[4];

    func_0069A610(arg0, (S_0069A610_C *)(int)local_10m);
    func_0069A79F((S_0069A79F_8 *)(int)local_10m);
    if (arg1) {
        local_14o = func_00675C8B();
        for (local_1Cf = 0; local_1Cf < *(int *)((char *)arg1 + 16); local_1Cf++) {
            local_18a = func_0066FB56(local_1Cf, arg1, local_14o);
            if (local_18a) {
                local_20d = local_18a->f08;
                for (local_24f = 0; local_24f < local_18a->f04; local_24f++) {
                    func_0069A610((int)local_20d->f10, (S_0069A610_C *)(int)local_34h);
                    func_0069A79F((S_0069A79F_8 *)(int)local_34h);
                    func_0068C02E((int)local_10m, (int)local_34h, (int)local_20d + 16);
                    local_20d++;
                }
                func_0066FB04(local_1Cf, arg1, local_14o);
            }
        }
    }
}

/* @draft 0x0068CD7F ff7 func_0068CD7F */
void func_0068CD7F(int arg0, S_00428FFC_mC *arg1)
{
    int local_24[4];
    int local_14g;
    S_0069F135_m28 *local_10e;
    int local_Cg;
    S_0068DC65_m8 *local_8g;
    S_0040AA70_m8 *local_4i;

    if (arg1) {
        local_4i = func_00675C8B();
        for (local_Cg = 0; local_Cg < *(int *)((char *)arg1 + 16); local_Cg++) {
            local_8g = func_0066FB56(local_Cg, arg1, local_4i);
            if (local_8g) {
                local_10e = local_8g->f08;
                for (local_14g = 0; local_14g < local_8g->f04; local_14g++) {
                    func_0069A610((int)local_10e->f10, (S_0069A610_C *)(int)local_24);
                    func_0069A79F((S_0069A79F_8 *)(int)local_24);
                    func_0068BF19(arg0, (int)local_24, (int)local_10e + 16);
                    local_10e++;
                }
                func_0066FB04(local_Cg, arg1, local_4i);
            }
        }
    }
}

/* @draft 0x0068CE59 ff7 func_0068CE59 */
void func_0068CE59(S_00428FFC_mC *arg0)
{
    int local_4i;

    if (arg0) {
        for (local_4i = 0; local_4i < *(int *)((char *)arg0 + 16); local_4i++) {
            func_0068CAC1(local_4i, arg0);
        }
    }
}

/* @draft 0x0068CE96 ff7 func_0068CE96 */
void func_0068CE96(S_00428FFC_mC *arg0)
{
    int local_4i;

    if (arg0) {
        for (local_4i = 0; local_4i < *(int *)((char *)arg0 + 16); local_4i++) {
            func_0068CB59(local_4i, arg0);
        }
    }
}

/* @draft 0x0068CED3 ff7 func_0068CED3 */
void func_0068CED3(S_0068CED3_8 *arg0)
{
    arg0->f14 = -0x1000000;
}

/* @draft 0x0068CEE2 ff7 func_0068CEE2 */
void func_0068CEE2(S_0068CEE2_8 *arg0, S_0068CEE2_C *arg1)
{
    arg0->f14 = arg1->f180;
}

/* @draft 0x0068CEF6 ff7 func_0068CEF6 */
void func_0068CEF6(S_0068CEF6_8 *arg0, S_0068CEF6_C *arg1)
{
    arg0->f14 = arg1->f188;
}

/* WHAT IT DOES: Gives a vertex the fog that belongs to its depth.
 * HOW: The rounding is hand-written assembly in the original. Transforms only the depth. Up to the
 *      near depth the vertex takes the value without fog, from the far depth on the last one, and
 *      in between an entry of a table.
 * Entry: the vertex and the light record with the fog. Reached only through a table.
 * Exit: nothing; the fog value of the vertex is changed. */
/* @draft 0x0068CF0A ff7 func_0068CF0A */
void func_0068CF0A(int *vertex, FogState *fog)
{
    float view[3];
    float position;

    func_0066C9BD(fog->matrix, (int)vertex, (int)view);
    if (view[2] <= fog->nearDepth) {
        vertex[5] = 0xff000000;
    } else if (!(view[2] < fog->farDepth)) {
        vertex[5] = fog->farColor;
    } else {
        position = view[2] * fog->scale;
        vertex[5] = fog->colors[func_006B2510(position)];
    }
}

/* @draft 0x0068CF9F ff7 func_0068CF9F */
void func_0068CF9F(void)
{
}

/* WHAT IT DOES: Works out the fog value for the depth that the light record holds.
 * HOW: The rounding is hand-written assembly in the original. Works only for the second kind of
 *      fog. Up to the near depth it takes the value without fog, from the far depth on the last
 *      one, and in between an entry of a table.
 * Entry: the light record with the fog.
 * Exit: nothing; the fog value in the record is changed. */
/* @draft 0x0068CFA4 ff7 func_0068CFA4 */
void func_0068CFA4(int light)
{
    FogState *fog;
    float position;

    fog = (FogState *)light;
    switch (fog->kind) {
    case 2:
        if (fog->depth <= fog->nearDepth) {
            fog->color = 0xff000000;
        } else if (!(fog->depth < fog->farDepth)) {
            fog->color = fog->farColor;
        } else {
            position = fog->depth * fog->scale;
            fog->color = fog->colors[func_006B2510(position)];
        }
    }
}

/* @draft 0x0068D051 ff7 func_0068D051 */
void func_0068D051(S_00428FFC_mC *arg0, S_0068D051_C *arg1)
{
    int local_7Cl[4];
    int local_6C[4];
    int local_5Cj;
    S_0069F135_m28 *local_58h;
    S_0064F840_C *local_54e;
    int local_50f;
    S_0069F135_m28 *local_4Ci;
    S_0064F840_C *local_48c;
    int local_44d[4];
    int local_34b[4];
    int local_24c;
    S_0069F135_m28 *local_20p;
    S_0064F840_C *local_1Cc;
    int local_18a;
    int local_14n;
    S_0069F135_m28 *local_10o;
    int local_Ck;
    S_0068DC65_m8 *local_8i;
    S_0040AA70_m8 *local_4i;

    if (arg0 && arg1) {
        local_4i = func_00675C8B();
        local_18a = arg1->f00 & 3;
        switch (local_18a) {
        case 0:
            break;
        case 1:
            for (local_14n = 0; local_14n < *(int *)((char *)arg0 + 16); local_14n++) {
                local_8i = func_0066FB56(local_14n, arg0, local_4i);
                if (local_8i) {
                    local_1Cc = local_8i->f18;
                    if (local_1Cc) {
                        local_20p = local_8i->f08;
                        if (arg1->f00 & 8) {
                            if (arg1->f00 & 4) {
                                func_0069A610(arg1->f5A8, (S_0069A610_C *)(int)local_34b);
                                func_0069A79F((S_0069A79F_8 *)(int)local_34b);
                                for (local_24c = local_8i->f04; local_24c > 0; local_24c--) {
                                    func_0068C5A5(arg1->f5A8, (int)local_34b, (int)arg1 + 248, local_1Cc->f00, (int)local_1Cc + 4, (int)local_1Cc + 20, (int)local_20p + 16);
                                    local_20p++;
                                    local_1Cc++;
                                }
                            } else {
                                for (local_24c = local_8i->f04; local_24c > 0; local_24c--) {
                                    func_0068C45A((int)arg1 + 248, local_1Cc->f00, (int)local_1Cc + 4, (int)local_1Cc + 20, (int)local_20p + 16);
                                    local_20p++;
                                    local_1Cc++;
                                }
                            }
                        } else if (arg1->f00 & 4) {
                            func_0069A610(arg1->f5A8, (S_0069A610_C *)(int)local_44d);
                            func_0069A79F((S_0069A79F_8 *)(int)local_44d);
                            for (local_24c = local_8i->f04; local_24c > 0; local_24c--) {
                                func_0068C33C(arg1->f5A8, (int)local_44d, (int)arg1 + 248, local_1Cc->f00, (int)local_1Cc + 4, (int)local_1Cc + 20, (int)local_20p + 16);
                                local_20p++;
                                local_1Cc++;
                            }
                        } else {
                            for (local_24c = local_8i->f04; local_24c > 0; local_24c--) {
                                func_0068C235((int)arg1 + 248, local_1Cc->f00, (int)local_1Cc + 4, (int)local_1Cc + 20, (int)local_20p + 16);
                                local_20p++;
                                local_1Cc++;
                            }
                        }
                    }
                    func_0066FB04(local_14n, arg0, local_4i);
                }
            }
            break;
        case 2:
            func_0068CFA4((int)arg1);
            local_Ck = D_009066C0[arg1->f17C];
            for (local_14n = 0; local_14n < *(int *)((char *)arg0 + 16); local_14n++) {
                local_8i = func_0066FB56(local_14n, arg0, local_4i);
                if (local_8i) {
                    local_48c = local_8i->f18;
                    if (local_48c) {
                        local_4Ci = local_8i->f08;
                        for (local_50f = local_8i->f04; local_50f > 0; local_50f--) {
                            local_10o = local_4Ci;
                            ((int (*)(int, int))local_Ck)((int)local_10o, (int)arg1);
                            local_4Ci++;
                            local_48c++;
                        }
                    }
                    func_0066FB04(local_14n, arg0, local_4i);
                }
            }
            break;
        case 3:
            func_0068CFA4((int)arg1);
            local_Ck = D_009066C0[arg1->f17C];
            for (local_14n = 0; local_14n < *(int *)((char *)arg0 + 16); local_14n++) {
                local_8i = func_0066FB56(local_14n, arg0, local_4i);
                if (local_8i) {
                    local_54e = local_8i->f18;
                    if (local_54e) {
                        local_58h = local_8i->f08;
                        if (arg1->f00 & 8) {
                            if (arg1->f00 & 4) {
                                func_0069A610(arg1->f5A8, (S_0069A610_C *)(int)local_6C);
                                func_0069A79F((S_0069A79F_8 *)(int)local_6C);
                                for (local_5Cj = local_8i->f04; local_5Cj > 0; local_5Cj--) {
                                    func_0068C5A5(arg1->f5A8, (int)local_6C, (int)arg1 + 248, local_54e->f00, (int)local_54e + 4, (int)local_54e + 20, (int)local_58h + 16);
                                    local_10o = local_58h;
                                    ((int (*)(int, int))local_Ck)((int)local_10o, (int)arg1);
                                    local_58h++;
                                    local_54e++;
                                }
                            } else {
                                for (local_5Cj = local_8i->f04; local_5Cj > 0; local_5Cj--) {
                                    func_0068C45A((int)arg1 + 248, local_54e->f00, (int)local_54e + 4, (int)local_54e + 20, (int)local_58h + 16);
                                    local_10o = local_58h;
                                    ((int (*)(int, int))local_Ck)((int)local_10o, (int)arg1);
                                    local_58h++;
                                    local_54e++;
                                }
                            }
                        } else if (arg1->f00 & 4) {
                            func_0069A610(arg1->f5A8, (S_0069A610_C *)(int)local_7Cl);
                            func_0069A79F((S_0069A79F_8 *)(int)local_7Cl);
                            for (local_5Cj = local_8i->f04; local_5Cj > 0; local_5Cj--) {
                                func_0068C33C(arg1->f5A8, (int)local_7Cl, (int)arg1 + 248, local_54e->f00, (int)local_54e + 4, (int)local_54e + 20, (int)local_58h + 16);
                                local_10o = local_58h;
                                ((int (*)(int, int))local_Ck)((int)local_10o, (int)arg1);
                                local_58h++;
                                local_54e++;
                            }
                        } else {
                            for (local_5Cj = local_8i->f04; local_5Cj > 0; local_5Cj--) {
                                func_0068C235((int)arg1 + 248, local_54e->f00, (int)local_54e + 4, (int)local_54e + 20, (int)local_58h + 16);
                                local_10o = local_58h;
                                ((int (*)(int, int))local_Ck)((int)local_10o, (int)arg1);
                                local_58h++;
                                local_54e++;
                            }
                        }
                    }
                    func_0066FB04(local_14n, arg0, local_4i);
                }
            }
        }
    }
}

/* WHAT IT DOES: Multiplies a colour by a number and stores it as bytes.
 * HOW: Hand-written assembly in the original. Every product is rounded.
 * Entry: the number as a float, a colour of three floats, the place for three bytes.
 * Exit: nothing; three bytes are written. */
/* @draft 0x0068D6F2 ff7 func_0068D6F2 */
void func_0068D6F2(int factorBits, int color, int result)
{
    float factor;
    double product;
    int whole;
    int i;

    factor = *(float *)&factorBits;
    for (i = 0; i < 3; i++) {
        product = (double)factor * ((float *)color)[i];
        whole = (int)product;
        product -= whole;
        if (product > 0.5 || (product == 0.5 && (whole & 1))) {
            whole++;
        } else if (product < -0.5 || (product == -0.5 && (whole & 1))) {
            whole--;
        }
        ((u8 *)result)[i] = (u8)whole;
    }
}

/* WHAT IT DOES: Mixes two colours in the third channel only and stores the result as bytes.
 *      Nothing is known to reach it.
 * HOW: The rounding is hand-written assembly in the original. The first two channels take only the
 *      second colour with its factor.
 * Entry: the factor of the second and of the first colour, the two colours of three floats, the
 *      place for three bytes.
 * Exit: nothing; three bytes are written. */
/* @draft 0x0068D733 ff7 func_0068D733 */
void func_0068D733(float secondFactor, float firstFactor, float *first, float *second, u8 *result)
{
    float value;

    value = second[2] * secondFactor + first[2] * firstFactor;
    result[2] = (u8)func_006B2510(value);
    value = second[1] * secondFactor;
    result[1] = (u8)func_006B2510(value);
    value = second[0] * secondFactor;
    result[0] = (u8)func_006B2510(value);
}

/* WHAT IT DOES: Mixes two colours and stores the result as bytes.
 * HOW: The rounding is hand-written assembly in the original. Each colour is multiplied by its
 *      factor.
 * Entry: the factor of the second and of the first colour, the two colours of three floats, the
 *      place for three bytes.
 * Exit: nothing; three bytes are written. */
/* @draft 0x0068D79D ff7 func_0068D79D */
void func_0068D79D(float secondFactor, float firstFactor, int first, int second, int result)
{
    float value;
    int i;

    for (i = 2; i >= 0; i--) {
        value = ((float *)second)[i] * secondFactor + ((float *)first)[i] * firstFactor;
        ((u8 *)result)[i] = (u8)func_006B2510(value);
    }
}

/* @draft 0x0068D81C ff7 func_0068D81C */
void func_0068D81C(int arg0, int arg1, S_00428FFC_mC *arg2)
{
    int local_14i;
    S_0069F135_m28 *local_10d;
    S_0064F840_C *local_Cf;
    S_0068DC65_m8 *local_8f;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8f = func_0066FB56(arg1, arg2, local_4i);
    if (local_8f) {
        local_Cf = local_8f->f18;
        if (local_Cf) {
            local_10d = local_8f->f08;
            for (local_14i = 0; local_14i < local_8f->f04; local_14i++) {
                func_0068D6F2(arg0, (int)local_Cf + 4, (int)local_10d + 16);
                local_Cf++;
                local_10d++;
            }
        }
        func_0066FB04(arg1, arg2, local_4i);
    }
}

/* @draft 0x0068D8C2 ff7 func_0068D8C2 */
void func_0068D8C2(int arg0, float arg1, int arg2, int arg3, S_00428FFC_mC *arg4)
{
    int local_14i;
    S_0069F135_m28 *local_10d;
    S_0064F840_C *local_Cf;
    S_0068DC65_m8 *local_8f;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8f = func_0066FB56(arg3, arg4, local_4i);
    if (local_8f) {
        local_Cf = local_8f->f18;
        if (local_Cf) {
            local_10d = local_8f->f08;
            for (local_14i = 0; local_14i < local_8f->f04; local_14i++) {
                ((int (*)(int, int, int, int, int))func_0068D79D)(arg0, *(int *)&arg1, arg2, (int)local_Cf + 4, (int)local_10d + 16);
                local_Cf++;
                local_10d++;
            }
        }
        func_0066FB04(arg3, arg4, local_4i);
    }
}

/* @draft 0x0068D970 ff7 func_0068D970 */
void func_0068D970(int arg0, S_00428FFC_mC *arg1)
{
    int local_4i;

    if (arg1) {
        for (local_4i = 0; local_4i < *(int *)((char *)arg1 + 16); local_4i++) {
            func_0068D81C(arg0, local_4i, arg1);
        }
    }
}

/* @draft 0x0068D9B1 ff7 func_0068D9B1 */
void func_0068D9B1(int arg0, int arg1, int arg2, S_00428FFC_mC *arg3)
{
    int local_4i;

    if (arg3) {
        for (local_4i = 0; local_4i < *(int *)((char *)arg3 + 16); local_4i++) {
            ((int (*)(int, int, int, int, int))func_0068D8C2)(arg0, arg1, arg2, local_4i, (int)arg3);
        }
    }
}

/* @draft 0x0068D9FA ff7 func_0068D9FA */
void func_0068D9FA(int arg0, int arg1, int arg2, S_00428FFC_mC *arg3)
{
    int local_1Ck;
    S_0069F135_m28 *local_18f;
    S_0064F840_C *local_14d;
    S_00428FFC_mC *local_10c;
    int local_Ch;
    S_0068DC65_m8 *local_8g;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8g = func_0066FB56(arg2, arg3, local_4i);
    if (local_8g) {
        if (local_8g->f20 && local_8g->f20->f8C) {
            local_10c = local_8g->f20->f8C;
            local_Ch = arg1 * *(int *)((char *)local_10c + 16);
            func_006A14E0(arg0, arg1, local_8g->f20->f8C);
            func_006609E2(local_Ch, (S_00428FFC_mC *)*(int *)((char *)local_10c + 16), (S_00428FFC_mC *)*(int *)((char *)local_10c + 24), local_Ch, local_10c);
            func_00660A20(arg1, local_8g->f20);
        } else {
            local_14d = local_8g->f18;
            if (local_14d) {
                local_18f = local_8g->f08;
                for (local_1Ck = 0; local_1Ck < local_8g->f04; local_1Ck++) {
                    func_0068D6F2(arg0, (int)local_14d + 4, (int)local_18f + 16);
                    local_14d++;
                    local_18f++;
                }
            }
        }
        func_0066FB04(arg2, arg3, local_4i);
    }
}

/* @draft 0x0068DB2C ff7 func_0068DB2C */
void func_0068DB2C(int arg0, float arg1, int arg2, int arg3, int arg4, S_00428FFC_mC *arg5)
{
    int local_1Ck;
    S_0069F135_m28 *local_18f;
    S_0064F840_C *local_14d;
    S_00428FFC_mC *local_10c;
    int local_Ch;
    S_0068DC65_m8 *local_8g;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8g = func_0066FB56(arg4, arg5, local_4i);
    if (local_8g) {
        if (local_8g->f20 && local_8g->f20->f8C) {
            local_10c = local_8g->f20->f8C;
            local_Ch = arg3 * *(int *)((char *)local_10c + 16);
            func_006A157B(arg0, *(int *)&arg1, arg2, arg3, local_10c);
            func_006609E2(local_Ch, (S_00428FFC_mC *)*(int *)((char *)local_10c + 16), (S_00428FFC_mC *)*(int *)((char *)local_10c + 24), local_Ch, local_10c);
            func_00660A20(arg3, local_8g->f20);
        } else {
            local_14d = local_8g->f18;
            if (local_14d) {
                local_18f = local_8g->f08;
                for (local_1Ck = 0; local_1Ck < local_8g->f04; local_1Ck++) {
                    ((int (*)(int, int, int, int, int))func_0068D79D)(arg0, *(int *)&arg1, arg2, (int)local_14d + 4, (int)local_18f + 16);
                    local_14d++;
                    local_18f++;
                }
            }
        }
        func_0066FB04(arg4, arg5, local_4i);
    }
}

/* @draft 0x0068DC65 ff7 func_0068DC65 */
void func_0068DC65(int arg0, int arg1, int arg2, S_00428FFC_mC *arg3)
{
    int local_1Ck;
    S_0069F135_m28 *local_18f;
    S_0064F840_C *local_14d;
    S_00428FFC_mC *local_10c;
    int local_Ch;
    S_0068DC65_m8 *local_8g;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8g = func_0066FB56(arg2, arg3, local_4i);
    if (local_8g) {
        if (local_8g->f20 && local_8g->f20->f8C) {
            local_10c = local_8g->f20->f8C;
            local_Ch = arg1 * *(int *)((char *)local_10c + 16);
            func_006A1622(arg0, arg1, local_10c);
            func_006609E2(local_Ch, (S_00428FFC_mC *)*(int *)((char *)local_10c + 16), (S_00428FFC_mC *)*(int *)((char *)local_10c + 24), local_Ch, local_10c);
            func_00660A20(arg1, local_8g->f20);
        } else {
            local_14d = local_8g->f18;
            if (local_14d) {
                local_18f = local_8g->f08;
                for (local_1Ck = 0; local_1Ck < local_8g->f04; local_1Ck++) {
                    func_0068C02E(arg0, (int)local_14d + 4, (int)local_18f + 16);
                    local_14d++;
                    local_18f++;
                }
            }
        }
        func_0066FB04(arg2, arg3, local_4i);
    }
}

/* @draft 0x0068DD8E ff7 func_0068DD8E */
void func_0068DD8E(int arg0, int arg1, S_00428FFC_mC *arg2)
{
    int local_20k;
    float local_1Cl;
    int local_18g;
    S_0069F135_m28 *local_14e;
    int local_10c;
    S_0068DD8E_mC *local_Ch;
    S_0068DC65_m8 *local_8g;
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    local_8g = func_0066FB56(arg1, arg2, local_4i);
    if (local_8g) {
        local_18g = arg0 >> 8;
        local_Ch = (S_0068DD8E_mC *)local_8g->f18;
        if (local_Ch) {
            local_14e = local_8g->f08;
            for (local_20k = 0; local_20k < local_8g->f04; local_20k++) {
                local_10c = local_Ch->f14 & local_18g;
                local_1Cl = (float)local_10c;
                local_Ch->f15 = local_10c;
                local_Ch->f16 = local_10c;
                local_Ch->f0C = *(int *)&local_1Cl;
                local_Ch->f08 = *(int *)&local_1Cl;
                local_Ch++;
                local_14e++;
            }
        }
        func_0066FB04(arg1, arg2, local_4i);
    }
}

/* @draft 0x0068DE5F ff7 func_0068DE5F */
void func_0068DE5F(int arg0, S_00428FFC_mC *arg1)
{
    int local_4i;

    if (arg1) {
        for (local_4i = 0; local_4i < 1; local_4i++) {
            func_0068DD8E(arg0, local_4i, arg1);
        }
    }
}
