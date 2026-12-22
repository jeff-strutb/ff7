/* @flags /Od /Ob1 /Oi /GX */
#include "game.h"

/* The single precision forms, as the C library header gives them. The brackets round the whole
 * result are the header's too: they make the compiler keep the result in single precision. */
inline float sinf(float x) { return ((float)sin((double)x)); }
inline float cosf(float x) { return ((float)cos((double)x)); }

/* One limb of the rider's model. */
struct C_00725FC0 {
    char _00[204];

    C_00725FC0();
};

/* The rider's model, as it is made: one matrix pair, one place and three turns for each limb. */
struct RiderModel {
    int f00;
    int kind;
    int limbCount;
    void *f0C;
    void *f10;
    void *f14;
    Block12 *turn;
    Block12 *turnFrom;
    Block12 *turnTo;
    int place[3];
    Block12 placeFrom;
    Block12 placeTo;
    C_00725FC0 *limb;
    int f4C;
    void *f50;
    S_0072706E_m184_54 *f54;
};

extern s16 D_00949848[];
extern S_00725FCE_8 *D_00949850[];
extern s16 D_009499E8[];
extern S_0072706E_m184_54 *D_009499F0[];
extern Block12 D_00DC9CE0;

/* @draft 0x00725FC0 ff7 Object::func_00725FC0 */
int Object::func_00725FC0(void)
{
    return (int)this;
}

/* @draft 0x00725FCE ff7 Object::func_00725FCE */
void Object::func_00725FCE(S_00725FCE_8 *arg0)
{
    S_00725FCE_m24C *local_24Co;
    float local_248l;
    float local_244l;
    float local_240m;
    int local_23Cp;
    float local_238m;
    float local_234m;
    float local_230j;
    int local_22Cn;
    float local_228j;
    float local_224k;
    float local_220l;
    int local_21Co;
    int local_218k;
    int local_214i;
    int local_210i;
    int local_20Cl;
    S_00725FCE_m208 *local_208j;
    float local_204j;
    float local_200j;
    float local_1FCd;
    int local_1F8n;
    float local_1F4n;
    float local_1F0o;
    float local_1ECc;
    int local_1E8o;
    float local_1E4p;
    float local_1E0;
    float local_1DCp;
    int local_1D8m;
    int local_1D4m;
    int local_1D0m;
    int local_1CCa;
    int local_1C8n;
    S_00725FCE_m1C4 *local_1C4n;
    float local_1C0k;
    float local_1BCn;
    float local_1B8k;
    int local_1B4k;
    float local_1B0m;
    float local_1ACp;
    float local_1A8l;
    int local_1A4j;
    float local_1A0j;
    float local_19Cc;
    float local_198o;
    int local_194a;
    int local_190a;
    int local_18Cd;
    int local_188n;
    int local_184n;
    int local_180n[16];
    int local_140o[16];
    int local_100a[16];
    int local_C0e[16];
    int local_80l[16];
    int local_40m[16];

    local_1C4n = arg0->f00;
    local_1C0k = (float)local_1C4n->f00 / 4096.0f;
    local_1BCn = (float)local_1C4n->f02 / 4096.0f;
    local_1B8k = (float)local_1C4n->f04 / 4096.0f;
    local_1B4k = 0;
    local_1B0m = (float)local_1C4n->f06 / 4096.0f;
    local_1ACp = (float)local_1C4n->f08 / 4096.0f;
    local_1A8l = (float)local_1C4n->f0A / 4096.0f;
    local_1A4j = 0;
    local_1A0j = (float)local_1C4n->f0C / 4096.0f;
    local_19Cc = (float)local_1C4n->f0E / 4096.0f;
    local_198o = (float)local_1C4n->f10 / 4096.0f;
    local_194a = 0;
    local_190a = 0;
    local_18Cd = 0;
    local_188n = 0;
    local_184n = 0x3f800000;
    *(Block64 *)local_80l = *(Block64 *)&local_1C0k;
    *(Block64 *)local_40m = *(Block64 *)local_80l;
    *(Block64 *)((char *)this + 12) = *(Block64 *)local_40m;
    ((S_00725FCE_m250 *)this)->f08 = arg0->f0C;
    local_208j = arg0->f04;
    local_204j = (float)local_208j->f00 / 4096.0f;
    local_200j = (float)local_208j->f02 / 4096.0f;
    local_1FCd = (float)local_208j->f04 / 4096.0f;
    local_1F8n = 0;
    local_1F4n = (float)local_208j->f06 / 4096.0f;
    local_1F0o = (float)local_208j->f08 / 4096.0f;
    local_1ECc = (float)local_208j->f0A / 4096.0f;
    local_1E8o = 0;
    local_1E4p = (float)local_208j->f0C / 4096.0f;
    local_1E0 = (float)local_208j->f0E / 4096.0f;
    local_1DCp = (float)local_208j->f10 / 4096.0f;
    local_1D8m = 0;
    local_1D4m = 0;
    local_1D0m = 0;
    local_1CCa = 0;
    local_1C8n = 0x3f800000;
    *(Block64 *)local_100a = *(Block64 *)&local_204j;
    *(Block64 *)local_C0e = *(Block64 *)local_100a;
    *(Block64 *)((char *)this + 76) = *(Block64 *)local_C0e;
    ((S_00725FCE_m250 *)this)->f0A = arg0->f0E;
    local_24Co = arg0->f08;
    local_248l = (float)local_24Co->f00 / 4096.0f;
    local_244l = (float)local_24Co->f02 / 4096.0f;
    local_240m = (float)local_24Co->f04 / 4096.0f;
    local_23Cp = 0;
    local_238m = (float)local_24Co->f06 / 4096.0f;
    local_234m = (float)local_24Co->f08 / 4096.0f;
    local_230j = (float)local_24Co->f0A / 4096.0f;
    local_22Cn = 0;
    local_228j = (float)local_24Co->f0C / 4096.0f;
    local_224k = (float)local_24Co->f0E / 4096.0f;
    local_220l = (float)local_24Co->f10 / 4096.0f;
    local_21Co = 0;
    local_218k = 0;
    local_214i = 0;
    local_210i = 0;
    local_20Cl = 0x3f800000;
    *(Block64 *)local_180n = *(Block64 *)&local_248l;
    *(Block64 *)local_140o = *(Block64 *)local_180n;
    *(Block64 *)((char *)this + 140) = *(Block64 *)local_140o;
    ((S_00725FCE_m250 *)this)->f04 = (float)arg0->f10;
    ((S_00725FCE_m250 *)this)->f00 = arg0->f12 ? 1 : 0;
}

/* @draft 0x0072656D ff7 Object::func_0072656D */
void Object::func_0072656D(void)
{
    int local_Cb;
    S_0072656D_m8 *local_8;
    int local_4i;

    ((S_0072656D_m10 *)this)->f58 = (int *)func_0065E6F0(836);
    for (local_4i = 0; local_4i < 209; local_4i++) {
        ((S_0072656D_m10 *)this)->f58[local_4i] = (int)func_0065E6F0(((S_0072656D_m10 *)this)->f08 * 12);
        local_8 = (S_0072656D_m8 *)(D_00953B20[((S_0072656D_m10 *)this)->f04] + local_4i * D_00953B30[((S_0072656D_m10 *)this)->f04] * 4);
        for (local_Cb = 0; local_Cb < ((S_0072656D_m10 *)this)->f08; local_Cb++) {
            *(float *)((char *)((S_0072656D_m10 *)this)->f58[local_4i] + local_Cb * 12) = (float)local_8->f00 * 0.0015339808f;
            *(float *)((char *)((S_0072656D_m10 *)this)->f58[local_4i] + local_Cb * 12 + 4) = (float)local_8->f02 * 0.0015339808f;
            *(float *)((char *)((S_0072656D_m10 *)this)->f58[local_4i] + local_Cb * 12 + 8) = (float)local_8->f04 * 0.0015339808f;
            *(int *)&local_8 += 6;
        }
    }
}

/* WHAT IT DOES: Makes the model of the rider.
 * HOW: Takes the number of limbs of the kind from D_00949848, memory for their matrices, places and turns,
 *      and gives each limb its entry of 20 bytes of D_00949850. If a constructor throws, the memory it was to
 *      fill is freed by code the compiler adds.
 * Entry: this = the model; arg0 = the kind
 * Exit: every limb is at its start and func_0072656D has read the poses */
/* @draft 0x0072669B ff7 Object::func_0072669B */
void Object::func_0072669B(int arg0)
{
    int local_14d;

    ((RiderModel *)this)->kind = arg0;
    ((RiderModel *)this)->place[0] = 0;
    ((RiderModel *)this)->place[1] = 0;
    ((RiderModel *)this)->place[2] = 0;
    ((RiderModel *)this)->placeFrom = *(Block12 *)((RiderModel *)this)->place;
    ((RiderModel *)this)->placeTo = *(Block12 *)((RiderModel *)this)->place;
    ((RiderModel *)this)->limbCount = D_00949848[arg0];
    ((RiderModel *)this)->f0C = func_0065E6F0(((RiderModel *)this)->limbCount * 64);
    ((RiderModel *)this)->f10 = func_0065E6F0(((RiderModel *)this)->limbCount * 64);
    ((RiderModel *)this)->f14 = func_0065E6F0(((RiderModel *)this)->limbCount * 12);
    ((RiderModel *)this)->turn = (Block12 *)func_0065E6F0(((RiderModel *)this)->limbCount * 12);
    ((RiderModel *)this)->turnFrom = (Block12 *)func_0065E6F0(((RiderModel *)this)->limbCount * 12);
    ((RiderModel *)this)->turnTo = (Block12 *)func_0065E6F0(((RiderModel *)this)->limbCount * 12);
    ((RiderModel *)this)->limb = new C_00725FC0[((RiderModel *)this)->limbCount];
    for (local_14d = 0; local_14d < ((RiderModel *)this)->limbCount; local_14d++) {
        ((RiderModel *)this)->turn[local_14d] = D_00DC9CE0;
        ((RiderModel *)this)->turnFrom[local_14d] = D_00DC9CE0;
        ((RiderModel *)this)->turnTo[local_14d] = D_00DC9CE0;
        ((Object *)&((RiderModel *)this)->limb[local_14d])->func_00725FCE(&D_00949850[arg0][local_14d]);
    }
    ((RiderModel *)this)->f4C = D_009499E8[arg0];
    ((RiderModel *)this)->f50 = func_0065E6F0(((RiderModel *)this)->f4C * 12);
    ((RiderModel *)this)->f54 = D_009499F0[arg0];
    this->func_0072656D();
}

/* @draft 0x00726953 ff7 Object::func_00726953 */
void Object::func_00726953(void)
{
    int local_2C;
    int local_28h;
    int local_24f;
    int local_20g;
    int local_1Ch;
    int local_18b;
    int local_14p;
    int local_10a;
    int *local_Cj;
    int local_8h;
    int local_4i;

    for (local_4i = 0; local_4i < 209; local_4i++) {
        local_8h = ((S_00726953_m30 *)this)->f58[local_4i];
        func_0065E70A(local_8h);
    }
    local_Cj = ((S_00726953_m30 *)this)->f58;
    func_0065E70A((int)local_Cj);
    local_10a = ((S_00726953_m30 *)this)->f50;
    func_0065E70A(local_10a);
    local_14p = ((S_00726953_m30 *)this)->f48;
    func_0065E70A(local_14p);
    local_18b = ((S_00726953_m30 *)this)->f20;
    func_0065E70A(local_18b);
    local_1Ch = ((S_00726953_m30 *)this)->f1C;
    func_0065E70A(local_1Ch);
    local_20g = ((S_00726953_m30 *)this)->f18;
    func_0065E70A(local_20g);
    local_24f = ((S_00726953_m30 *)this)->f14;
    func_0065E70A(local_24f);
    local_28h = ((S_00726953_m30 *)this)->f10;
    func_0065E70A(local_28h);
    local_2C = ((S_00726953_m30 *)this)->f0C;
    func_0065E70A(local_2C);
    ((S_00726953_m30 *)this)->f58 = 0;
    ((S_00726953_m30 *)this)->f50 = 0;
    ((S_00726953_m30 *)this)->f48 = 0;
    ((S_00726953_m30 *)this)->f20 = 0;
    ((S_00726953_m30 *)this)->f1C = 0;
    ((S_00726953_m30 *)this)->f18 = 0;
    ((S_00726953_m30 *)this)->f14 = 0;
    ((S_00726953_m30 *)this)->f10 = 0;
    ((S_00726953_m30 *)this)->f0C = 0;
}

/* @draft 0x00726AAF ff7 Object::func_00726AAF */
void Object::func_00726AAF(void)
{
    this->func_00726953();
}

/* @draft 0x00726AC2 ff7 Object::func_00726AC2 */
void Object::func_00726AC2(S_00726AC2_8 *arg0, S_00726AC2_C *arg1)
{
    int local_4i;

    for (local_4i = 0; local_4i < ((S_00726AC2_m8 *)this)->f08; local_4i++) {
        arg1[local_4i].f00 = arg0[local_4i].f00;
        arg1[local_4i].f04 = arg0[local_4i].f04;
        arg1[local_4i].f08 = arg0[local_4i].f08;
    }
}

/* @draft 0x00726B3E ff7 Object::func_00726B3E */
void Object::func_00726B3E(int arg0)
{
    this->func_00726AC2((S_00726AC2_8 *)((S_00726B3E_m4 *)this)->f58[arg0], ((S_00726B3E_m4 *)this)->f1C);
    *(Block12 *)((char *)this + 48) = *(Block12 *)((char *)this + 36);
}

/* @draft 0x00726B83 ff7 func_00726B83 */
float func_00726B83(float arg0)
{
    return arg0;
}

/* @draft 0x00726B8B ff7 func_00726B8B */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
float func_00726B8B(float arg0)
{
    float local_4i;

    local_4i = sin((double)((arg0 - 0.5f) * 3.1415927f));
    return (local_4i + 1.0f) * 0.5f;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Gives a curve that starts slowly and ends fast.
 * HOW: One less the sine of (arg0 + 1) / 2 of half a turn.
 * Entry: arg0 = how far, 0 to 1
 * Exit: returns how far on the curve, 0 to 1 */
/* @implements 0x00726BB6 ff7 func_00726BB6 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
float func_00726BB6(float arg0)
{
    return 1.0f - sinf((arg0 + 1.0f) * 0.5f * 3.1415927f);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00726BE1 ff7 func_00726BE1 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
float func_00726BE1(float arg0)
{
    float local_8a;
    float local_4i;

    local_4i = (arg0 + 2.0f) * 1.570796326795;
    local_8a = sin((double)local_4i);
    return -local_8a;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00726C07 ff7 Object::func_00726C07 */
void Object::func_00726C07(int arg0, int arg1, int arg2)
{
    this->func_00726AC2(((S_00726C07_m4 *)this)->f18, ((S_00726C07_m4 *)this)->f1C);
    this->func_00726AC2((S_00726AC2_8 *)((S_00726C07_m4 *)this)->f58[arg0], ((S_00726C07_m4 *)this)->f20);
    *(Block12 *)((char *)this + 48) = *(Block12 *)((char *)this + 36);
    *(Block12 *)((char *)this + 60) = *(Block12 *)((char *)D_00953B40[((S_00726C07_m4 *)this)->f04] + arg0 * 12);
    ((S_00726C07_m4 *)this)->f60 = (float)arg1;
    ((S_00726C07_m4 *)this)->f5C = (float)arg1;
    ((S_00726C07_m4 *)this)->f64 = D_00953B50[arg2];
}

/* WHAT IT DOES: Goes one step on from one pose to another.
 * HOW: The time left gets smaller by arg0, or by 2 when arg0 is not between 0 and 8. The function in f64
 *      turns the part of the time that has passed into the part of the way.
 * Entry: this = the model; arg0 = the time that has passed
 * Exit: the turns of the limbs and the place are between the two poses; nothing is done when no time is
 *      left */
/* @implements 0x00726CAF ff7 Object::func_00726CAF */
void Object::func_00726CAF(float arg0)
{
    int local_8a;
    float local_4i;

    if (((S_00726CAF_mC *)this)->f5C == 0.0f) {
        return;
    }
    if (arg0 > 8.0f || arg0 <= 0.0f) {
        arg0 = 2.0f;
    }
    ((S_00726CAF_mC *)this)->f5C -= arg0;
    if (((S_00726CAF_mC *)this)->f5C < 0.0f) {
        ((S_00726CAF_mC *)this)->f5C = 0.0f;
    }
    local_4i = ((float (*)(float))((S_00726CAF_mC *)this)->f64)((((S_00726CAF_mC *)this)->f60 - ((S_00726CAF_mC *)this)->f5C) / ((S_00726CAF_mC *)this)->f60);
    if (local_4i < 0.0f) {
        local_4i = 0.0f;
    }
    if (local_4i > 1.0f) {
        local_4i = 1.0f;
    }
    for (local_8a = 0; local_8a < ((S_00726CAF_mC *)this)->f08; local_8a++) {
        ((S_00726CAF_mC *)this)->f18[local_8a].f00 = ((S_00726CAF_mC *)this)->f1C[local_8a].f00 + (((S_00726CAF_mC *)this)->f20[local_8a].f00 - ((S_00726CAF_mC *)this)->f1C[local_8a].f00) * local_4i;
        ((S_00726CAF_mC *)this)->f18[local_8a].f04 = ((S_00726CAF_mC *)this)->f1C[local_8a].f04 + (((S_00726CAF_mC *)this)->f20[local_8a].f04 - ((S_00726CAF_mC *)this)->f1C[local_8a].f04) * local_4i;
        ((S_00726CAF_mC *)this)->f18[local_8a].f08 = ((S_00726CAF_mC *)this)->f1C[local_8a].f08 + (((S_00726CAF_mC *)this)->f20[local_8a].f08 - ((S_00726CAF_mC *)this)->f1C[local_8a].f08) * local_4i;
    }
    ((S_00726CAF_mC *)this)->f24 = ((S_00726CAF_mC *)this)->f30 + (((S_00726CAF_mC *)this)->f3C - ((S_00726CAF_mC *)this)->f30) * local_4i;
    ((S_00726CAF_mC *)this)->f28 = ((S_00726CAF_mC *)this)->f34 + (((S_00726CAF_mC *)this)->f40 - ((S_00726CAF_mC *)this)->f34) * local_4i;
    ((S_00726CAF_mC *)this)->f2C = ((S_00726CAF_mC *)this)->f38 + (((S_00726CAF_mC *)this)->f44 - ((S_00726CAF_mC *)this)->f38) * local_4i;
}

/* WHAT IT DOES: Puts the model between two poses.
 * HOW: Every turn of every limb and the place are taken in a straight line between the two.
 * Entry: this = the model; arg0 = the first pose, below 0 for the one kept in the model; arg1 = the second
 *      pose; arg2 = how far, 0 to 1
 * Exit: nothing */
/* @implements 0x00726EBB ff7 Object::func_00726EBB */
void Object::func_00726EBB(int arg0, int arg1, float arg2)
{
    S_00726EBB_m18 *local_18;
    S_00726EBB_m14 *local_14g;
    int local_10e;
    S_00726EBB_mC *local_Cg;
    float local_8g;
    S_00726EBB_m4 *local_4i;

    local_4i = arg0 < 0 ? ((S_00726EBB_m1C *)this)->f1C : (S_00726EBB_m4 *)((S_00726EBB_m1C *)this)->f58[arg0];
    local_14g = (S_00726EBB_m14 *)((S_00726EBB_m1C *)this)->f58[arg1];
    local_8g = arg2;
    for (local_10e = 0; local_10e < ((S_00726EBB_m1C *)this)->f08; local_10e++) {
        ((S_00726EBB_m1C *)this)->f18[local_10e].f00 = local_4i[local_10e].f00 + (local_14g[local_10e].f00 - local_4i[local_10e].f00) * local_8g;
        ((S_00726EBB_m1C *)this)->f18[local_10e].f04 = local_4i[local_10e].f04 + (local_14g[local_10e].f04 - local_4i[local_10e].f04) * local_8g;
        ((S_00726EBB_m1C *)this)->f18[local_10e].f08 = local_4i[local_10e].f08 + (local_14g[local_10e].f08 - local_4i[local_10e].f08) * local_8g;
    }
    local_Cg = (S_00726EBB_mC *)(arg0 < 0 ? (int)this + 48 : D_00953B40[((S_00726EBB_m1C *)this)->f04] + arg0 * 12);
    local_18 = (S_00726EBB_m18 *)(D_00953B40[((S_00726EBB_m1C *)this)->f04] + arg1 * 12);
    ((S_00726EBB_m1C *)this)->f24 = local_Cg->f00 + (local_18->f00 - local_Cg->f00) * local_8g;
    ((S_00726EBB_m1C *)this)->f28 = local_Cg->f04 + (local_18->f04 - local_Cg->f04) * local_8g;
    ((S_00726EBB_m1C *)this)->f2C = local_Cg->f08 + (local_18->f08 - local_Cg->f08) * local_8g;
}

/* WHAT IT DOES: Works out where every limb of the model is, and draws the parts of the model.
 * HOW: The matrix of a limb is its turns about z, x and y between its two fixed matrices, times the matrix
 *      of the limb it hangs on. The places of the limbs are added up in the same way. Each part in f54 is then
 *      drawn with the matrix of its limb at the place of the limb it names.
 * Entry: this = the model; arg0 = the matrix of the whole model
 * Exit: f10 holds the matrices, f14 the places of the limbs, f50 the places of the parts */
/* @implements 0x0072706E ff7 Object::func_0072706E */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void Object::func_0072706E(int arg0)
{
    S_0072706E_m180 *local_180l;
    float local_17Co;
    float local_178m;
    float local_174m;
    S_0072706E_m170 *local_170m;
    float local_16Cn;
    float local_168j;
    float local_164j;
    S_0072706E_m160 *local_160l;
    float local_15Co;
    float local_158k;
    float local_154i;
    S_0072706E_m150 *local_150i;
    float local_14Cm;
    float local_148j;
    int local_144j;
    int local_140g;
    int local_13Cj;
    int local_138;
    int local_134h;
    int local_130h;
    int local_12Cl;
    int local_128e;
    int local_124e;
    int local_120g;
    int local_11Cj;
    int local_118f[16];
    float local_D8g;
    float local_D4g;
    float local_D0h;
    int local_CCl[16];
    float local_8Cb;
    float local_88o;
    float local_84l;
    int local_80m[12];
    int local_50n;
    int local_4Ca;
    int local_48n;
    int unused_44g;
    int local_40l[12];
    float local_10l;
    float local_Cl;
    float local_8i;
    int unused_4m;

    for (local_11Cj = 0; local_11Cj < ((S_0072706E_m184 *)this)->f08; local_11Cj++) {
        *(int *)&local_154i = ((S_0072706E_m184 *)this)->f18[local_11Cj].f08;
        local_150i = (S_0072706E_m150 *)(int)local_80m;
        local_14Cm = sinf(local_154i);
        local_148j = cosf(local_154i);
        local_150i->f00 = *(int *)&local_148j;
        local_150i->f04 = -local_14Cm;
        local_150i->f08 = 0;
        local_150i->f0C = 0;
        local_150i->f10 = *(int *)&local_14Cm;
        local_150i->f14 = *(int *)&local_148j;
        local_150i->f18 = 0;
        local_150i->f1C = 0;
        local_150i->f20 = 0;
        local_150i->f24 = 0;
        local_150i->f28 = 0x3f800000;
        local_150i->f2C = 0;
        local_150i->f30 = 0;
        local_150i->f34 = 0;
        local_150i->f38 = 0;
        local_150i->f3C = 0x3f800000;
        *(int *)&local_164j = ((S_0072706E_m184 *)this)->f18[local_11Cj].f00;
        local_160l = (S_0072706E_m160 *)(int)local_CCl;
        local_15Co = sinf(local_164j);
        local_158k = cosf(local_164j);
        local_160l->f00 = 0x3f800000;
        local_160l->f04 = 0;
        local_160l->f08 = 0;
        local_160l->f0C = 0;
        local_160l->f10 = 0;
        local_160l->f14 = *(int *)&local_158k;
        local_160l->f18 = -local_15Co;
        local_160l->f1C = 0;
        local_160l->f20 = 0;
        local_160l->f24 = *(int *)&local_15Co;
        local_160l->f28 = *(int *)&local_158k;
        local_160l->f2C = 0;
        local_160l->f30 = 0;
        local_160l->f34 = 0;
        local_160l->f38 = 0;
        local_160l->f3C = 0x3f800000;
        func_0066BFDE((int)local_80m, (int)local_CCl, (int)local_118f);
        *(int *)&local_174m = ((S_0072706E_m184 *)this)->f18[local_11Cj].f04;
        local_170m = (S_0072706E_m170 *)(int)local_CCl;
        local_16Cn = sinf(local_174m);
        local_168j = cosf(local_174m);
        local_170m->f00 = *(int *)&local_168j;
        local_170m->f04 = 0;
        local_170m->f08 = *(int *)&local_16Cn;
        local_170m->f0C = 0;
        local_170m->f10 = 0;
        local_170m->f14 = 0x3f800000;
        local_170m->f18 = 0;
        local_170m->f1C = 0;
        local_170m->f20 = -local_16Cn;
        local_170m->f24 = 0;
        local_170m->f28 = *(int *)&local_168j;
        local_170m->f2C = 0;
        local_170m->f30 = 0;
        local_170m->f34 = 0;
        local_170m->f38 = 0;
        local_170m->f3C = 0x3f800000;
        func_0066BFDE((int)local_118f, (int)local_CCl, (int)local_80m);
        func_0066BFDE((int)((S_0072706E_m184 *)this)->f48 + local_11Cj * 204 + 76, (int)local_80m, (int)local_CCl);
        func_0066BFDE((int)local_CCl, (int)((S_0072706E_m184 *)this)->f48 + local_11Cj * 204 + 140, ((S_0072706E_m184 *)this)->f10 + local_11Cj * 64);
    }
    local_8Cb = 0.0f;
    local_88o = 0.0f;
    for (local_120g = 0; local_120g < ((S_0072706E_m184 *)this)->f08; local_120g++) {
        local_124e = ((S_0072706E_m184 *)this)->f48[local_120g].f0A;
        if (local_124e >= 0 && local_124e < local_120g) {
            func_0066BFDE(((S_0072706E_m184 *)this)->f10 + local_124e * 64, ((S_0072706E_m184 *)this)->f10 + local_120g * 64, (int)local_80m);
            *(Block64 *)((char *)((S_0072706E_m184 *)this)->f10 + local_120g * 64) = *(Block64 *)local_80m;
        }
        if (!((S_0072706E_m184 *)this)->f48[local_120g].f00) {
            func_0066BFDE(((S_0072706E_m184 *)this)->f10 + local_120g * 64, (int)((S_0072706E_m184 *)this)->f48 + local_120g * 204 + 12, (int)local_80m);
            local_84l = ((S_0072706E_m184 *)this)->f48[local_120g].f04 * 0.125f;
            func_0066C9EE((int)local_80m, (int)&local_8Cb, (int)((S_0072706E_m184 *)this)->f14 + local_120g * 12);
        }
    }
    for (local_128e = 0; local_128e < ((S_0072706E_m184 *)this)->f08; local_128e++) {
        local_12Cl = ((S_0072706E_m184 *)this)->f48[local_128e].f08;
        if (local_12Cl >= 0 && local_12Cl < local_128e) {
            ((S_0072706E_m184 *)this)->f14[local_128e].f00 += ((S_0072706E_m184 *)this)->f14[local_12Cl].f00;
            ((S_0072706E_m184 *)this)->f14[local_128e].f04 += ((S_0072706E_m184 *)this)->f14[local_12Cl].f04;
            ((S_0072706E_m184 *)this)->f14[local_128e].f08 += ((S_0072706E_m184 *)this)->f14[local_12Cl].f08;
        }
    }
    local_138 = 0x3f800000;
    local_134h = -0x40800000;
    local_130h = -0x40800000;
    *(Block64 *)local_40l = *(Block64 *)arg0;
    func_0066C9EE((int)local_40l, (int)this + 36, (int)&local_8Cb);
    local_88o -= 1031.0f;
    func_0067B39E((S_0067B39E_8 *)(int)&local_138, (S_005EF440_m4 *)(int)local_CCl);
    func_0066BFDE((int)local_40l, (int)local_CCl, (int)local_80m);
    local_D8g = local_8Cb * 0.0625f + local_10l;
    local_D4g = local_88o * 0.0625f + local_Cl;
    local_D0h = local_84l * 0.0625f + local_8i;
    for (local_13Cj = 0; local_13Cj < ((S_0072706E_m184 *)this)->f4C; local_13Cj++) {
        local_140g = ((S_0072706E_m184 *)this)->f54[local_13Cj].f06;
        if (((S_0072706E_m184 *)this)->f54[local_13Cj].f06 >= 0) {
            func_0066C9EE((int)local_80m, (int)((S_0072706E_m184 *)this)->f14 + local_140g * 12, (int)((S_0072706E_m184 *)this)->f50 + local_13Cj * 12);
            ((S_0072706E_m184 *)this)->f50[local_13Cj].f00 += local_D8g;
            ((S_0072706E_m184 *)this)->f50[local_13Cj].f04 += local_D4g;
            ((S_0072706E_m184 *)this)->f50[local_13Cj].f08 += local_D0h;
        } else {
            ((S_0072706E_m184 *)this)->f50[local_13Cj].f00 = local_D8g;
            ((S_0072706E_m184 *)this)->f50[local_13Cj].f04 = local_D4g;
            ((S_0072706E_m184 *)this)->f50[local_13Cj].f08 = local_D0h;
        }
    }
    for (local_144j = 0; local_144j < ((S_0072706E_m184 *)this)->f4C; local_144j++) {
        local_180l = (S_0072706E_m180 *)(int)local_118f;
        local_17Co = sinf(3.1415927f);
        local_178m = cosf(3.1415927f);
        local_180l->f00 = 0x3f800000;
        local_180l->f04 = 0;
        local_180l->f08 = 0;
        local_180l->f0C = 0;
        local_180l->f10 = 0;
        local_180l->f14 = *(int *)&local_178m;
        local_180l->f18 = -local_17Co;
        local_180l->f1C = 0;
        local_180l->f20 = 0;
        local_180l->f24 = *(int *)&local_17Co;
        local_180l->f28 = *(int *)&local_178m;
        local_180l->f2C = 0;
        local_180l->f30 = 0;
        local_180l->f34 = 0;
        local_180l->f38 = 0;
        local_180l->f3C = 0x3f800000;
        func_0066BFDE(((S_0072706E_m184 *)this)->f10 + ((S_0072706E_m184 *)this)->f54[local_144j].f04 * 64, (int)local_118f, (int)local_CCl);
        func_0066BFDE((int)local_118f, (int)local_CCl, (int)local_80m);
        func_0066BFDE((int)local_40l, (int)local_80m, (int)local_CCl);
        func_0067B8F1((S_0067B8F1_8 *)(int)local_CCl, (S_0067B8F1_C *)(int)local_80m);
        *(Block12 *)&local_D8g = *(Block12 *)((char *)((S_0072706E_m184 *)this)->f50 + local_144j * 12);
        func_0066BFAC((S_005EF440_m4 *)(int)local_CCl);
        local_50n = *(int *)&local_D8g;
        local_4Ca = *(int *)&local_D4g;
        local_48n = *(int *)&local_D0h;
        ((Object *)((S_0072706E_m184 *)this)->f00)->func_00728319((int)local_80m, ((S_0072706E_m184 *)this)->f54[local_144j].f00, ((S_0072706E_m184 *)this)->f54[local_144j].f02, 0);
    }
    ((Object *)((S_0072706E_m184 *)this)->f00)->func_00728F7B();
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Frees the memory of a new in Object::func_0072669B when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB520 ff7 by Object::func_0072669B */
