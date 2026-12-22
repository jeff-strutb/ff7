/* @flags /Od /Ob1 /GX */
#include "game.h"

/* One of the 80 pieces the road is built from. */
struct C_00656980 {
    char _00[176];

    C_00656980();
};

/* The pictures of the road and of its sides. */
struct C_0065C3E0 {
    char _00[32];

    C_0065C3E0(int *names, int count);
    ~C_0065C3E0();
};

/* What the road owns, as it is made. */
struct RoadParts {
    C_0065C3E0 *pictures;
    C_0065C3E0 *morePictures;
    void *tracks;
    C_00656980 *pieces;
    int course;
};

extern int D_008FF548[];
extern int D_008FF578[];

/* @draft 0x00656980 ff7 Object::func_00656980 */
S_00656980_m8 *Object::func_00656980(void)
{
    int local_4i;

    ((S_00656980_m8 *)this)->f00 = 0;
    ((S_00656980_m8 *)this)->f04 = 0;
    ((S_00656980_m8 *)this)->f08 = 0;
    ((S_00656980_m8 *)this)->f10 = 0;
    ((S_00656980_m8 *)this)->f12 = 0;
    ((S_00656980_m8 *)this)->f14 = 0;
    func_006613F9((S_006613F9_8 *)((int)this + 24));
    ((S_00656980_m8 *)this)->f3C = 0;
    ((S_00656980_m8 *)this)->f40 = 0;
    ((S_00656980_m8 *)this)->f44 = 0;
    for (local_4i = 0; local_4i < 10; local_4i++) {
        *(s16 *)((char *)this + local_4i * 2 + 70) = 0;
    }
    for (local_4i = 0; local_4i < 20; local_4i++) {
        *(int *)((char *)this + local_4i * 4 + 92) = 0;
    }
    ((S_00656980_m8 *)this)->fAC = 0;
    return (S_00656980_m8 *)this;
}

/* @draft 0x00656A4D ff7 Object::func_00656A4D */
int Object::func_00656A4D(int arg0)
{
    int local_50h;
    int local_4Cf;
    int local_48b;
    int local_44m;
    int local_40m[16];

    *(Block16 *)&local_50h = *(Block16 *)((char *)D_00D7EAC8 + 8);
    ((S_00656A4D_m54 *)this)->f2A = (int)((float)(((S_00656A4D_m54 *)this)->f00 - local_50h) * 1.0f);
    ((S_00656A4D_m54 *)this)->f2E = (int)((float)(((S_00656A4D_m54 *)this)->f04 - local_4Cf) * 1.0f);
    ((S_00656A4D_m54 *)this)->f32 = (int)((float)(((S_00656A4D_m54 *)this)->f08 - local_48b) * 1.0f);
    func_00660F25((S_00663133_8 *)((int)this + 24), (S_00660F25_C *)(int)local_40m);
    *(Block64 *)arg0 = *(Block64 *)local_40m;
    return arg0;
}

/* @draft 0x00656B01 ff7 Object::func_00656B01 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void Object::func_00656B01(S_00656B01_8 *arg0)
{
    int local_78h;
    int local_74j;
    int local_70;
    int local_6Ck[14];
    s16 local_34f[4];
    s16 local_2Cj;
    int unused_28o;
    s16 local_24e[2];
    int unused_20n;
    s16 local_1Cf[2];
    int unused_18l;
    int local_14a;
    int local_10n;
    int local_Cj;
    int local_8h;
    int unused_4m;

    local_10n = D_00D7EAC8->f08;
    local_Cj = D_00D7EAC8->f0C;
    local_8h = D_00D7EAC8->f10;
    ((S_00656B01_m7C *)this)->f2A = ((S_00656B01_m7C *)this)->f00 - local_10n;
    ((S_00656B01_m7C *)this)->f2E = ((S_00656B01_m7C *)this)->f04 - local_Cj;
    ((S_00656B01_m7C *)this)->f32 = ((S_00656B01_m7C *)this)->f08 - local_8h;
    memset((char *)(int)local_34f, 0, 32);
    local_34f[0] = -(((S_00656B01_m7C *)this)->f44 / 2 - 30);
    local_2Cj = ((S_00656B01_m7C *)this)->f44 / 2 - 30;
    local_24e[0] = -(((S_00656B01_m7C *)this)->f44 / 2);
    local_24e[1] = 0xffa6;
    local_1Cf[0] = ((S_00656B01_m7C *)this)->f44 / 2;
    local_1Cf[1] = 0xffa6;
    func_00663133((S_00663133_8 *)((int)this + 24));
    func_006631C7((S_00660E0B_8 *)((int)this + 24));
    for (local_14a = 0; local_14a < 4; local_14a++) {
        func_0066298C((P_009E5084 *)((int)local_34f + local_14a * 8), (P_00A21A58 *)((int)&local_74j + local_14a * 16), (int *)(int)&local_78h);
        arg0[local_14a].f00 = (float)*(int *)((char *)&local_74j + local_14a * 16) * 1.0f;
        arg0[local_14a].f04 = (float)*(int *)((char *)&local_70 + local_14a * 16) * 1.0f;
        arg0[local_14a].f08 = (float)*(int *)((char *)local_6Ck + local_14a * 16) * 1.0f;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* WHAT IT DOES: Makes the road: picks its course, makes its 80 pieces and its two sets of pictures, then
 *      lays it out from the start.
 * HOW: The course is block 15 of the game file, or block 29 when D_00D76FDC is set. If a constructor
 *      throws, the memory it was to fill is freed by code the compiler adds.
 * Entry: this = the road
 * Exit: returns this */
/* @draft 0x00656C73 ff7 Object::func_00656C73 */
Object *Object::func_00656C73(void)
{
    if (!D_00D76FDC) {
        ((RoadParts *)this)->course = Block_00D76F64(15);
    } else {
        ((RoadParts *)this)->course = Block_00D76F64(29);
    }
    ((RoadParts *)this)->pieces = new C_00656980[80];
    ((RoadParts *)this)->pictures = new C_0065C3E0(D_008FF548, 80);
    ((RoadParts *)this)->morePictures = new C_0065C3E0(D_008FF578, 160);
    ((RoadParts *)this)->tracks = operator new(1248);
    this->func_00656F10();
    return this;
}

/* WHAT IT DOES: Frees what the road owns.
 * HOW: The two sets of pictures have a destructor; the other two blocks are only freed. A pointer that is
 *      zero is left alone.
 * Entry: this = the road
 * Exit: nothing */
/* @implements 0x00656E52 ff7 Object::func_00656E52 */
void Object::func_00656E52(void)
{
    delete (Block64 *)((RoadParts *)this)->tracks;
    delete ((RoadParts *)this)->pictures;
    delete ((RoadParts *)this)->morePictures;
    delete ((RoadParts *)this)->pieces;
}

/* WHAT IT DOES: Puts the road back to its start and lays its first 80 pieces.
 * HOW: Clears the counters, finds block 16 (block 30 when D_00D76FDC is set), clears the ten entries of
 *      every piece and the ten places beside the road, then calls func_00657183 once for each piece.
 * Entry: this = the road
 * Exit: the 80 pieces are laid; D_00D76FF8 has grown by 80 */
/* @implements 0x00656F10 ff7 Object::func_00656F10 */
void Object::func_00656F10(void)
{
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    ((Object *)((S_00656F10_m24 *)this)->f08)->func_0065D6F0();
    ((S_00656F10_m24 *)this)->f14 = ((S_00656F10_m24 *)this)->f10;
    ((S_00656F10_m24 *)this)->f5C = 0;
    ((S_00656F10_m24 *)this)->f60 = 0;
    ((S_00656F10_m24 *)this)->f20 = 0;
    ((S_00656F10_m24 *)this)->f24 = 0;
    ((S_00656F10_m24 *)this)->f28 = 0;
    ((S_00656F10_m24 *)this)->f37 = 1;
    ((S_00656F10_m24 *)this)->f32 = 0;
    ((S_00656F10_m24 *)this)->f58 = 0;
    ((S_00656F10_m24 *)this)->f5C = 0;
    ((S_00656F10_m24 *)this)->f48 = 0;
    ((S_00656F10_m24 *)this)->f4C = 0;
    ((S_00656F10_m24 *)this)->f50 = 0;
    ((S_00656F10_m24 *)this)->f54 = 0;
    ((S_00656F10_m24 *)this)->f38 = 0;
    ((S_00656F10_m24 *)this)->f3C = 0;
    ((S_00656F10_m24 *)this)->f40 = 0;
    ((S_00656F10_m24 *)this)->f44 = 0;
    if (!D_00D76FDC) {
        ((S_00656F10_m24 *)this)->f6C = Block_00D76F64(16);
    } else {
        ((S_00656F10_m24 *)this)->f6C = Block_00D76F64(30);
    }
    ((S_00656F10_m24 *)this)->f18 = 0;
    ((S_00656F10_m24 *)this)->f1C = 0;
    ((S_00656F10_m24 *)this)->f78 = 0;
    ((S_00656F10_m24 *)this)->f79 = 0;
    ((S_00656F10_m24 *)this)->f7A = 0;
    ((S_00656F10_m24 *)this)->f7B = 0;
    for (local_Ch = 0; local_Ch < 80; local_Ch++) {
        for (local_10c = 0; local_10c < 10; local_10c++) {
            *(s16 *)((char *)((S_00656F10_m24 *)this)->f0C + local_Ch * 176 + local_10c * 2 + 70) = 0;
        }
    }
    for (local_4i = 0; local_4i < 10; local_4i++) {
        *(int *)((char *)this + local_4i * 16 + 124) = 0;
        *(int *)((char *)this + local_4i * 16 + 128) = 0;
        *(int *)((char *)this + local_4i * 16 + 132) = 0;
    }
    for (local_8g = 0; local_8g < 80; local_8g++) {
        ((S_00656F10_m24 *)this)->f0C[local_8g].f4C = local_8g % 8;
        this->func_00657183();
        D_00D76FF8++;
    }
}

/* WHAT IT DOES: Lays the next piece of the road.
 * HOW: When the last course entry is used up it reads the next one and works out how much the turn, the
 *      height and the slope change with each piece. It then moves one step of 256 on in the direction of the
 *      road and writes place, angles and kind into the piece.
 * Entry: this = the road
 * Exit: piece f18 is written and f18 has gone on by one, back to 0 after 79 */
/* @implements 0x00657183 ff7 Object::func_00657183 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void Object::func_00657183(void)
{
    s16 local_54j;
    int local_50g;
    int local_4Ck;
    int local_48e;
    S_00657183_m44 *local_44f;
    s16 local_40[4] = {0, 0, 256};
    s16 local_38b[4] = {0, 0, 256};
    int local_30a;
    int local_2Ca[8];
    s16 local_Cj[4] = {0, 0, 0};
    s16 local_4i;

    func_0065F23F((S_0065F23F_8 *)(int)local_2Ca);
    if (((S_00657183_m58 *)this)->f37) {
        ((S_00657183_m58 *)this)->f3C = ((S_00657183_m58 *)this)->f38;
        ((S_00657183_m58 *)this)->f44 = 0;
        ((S_00657183_m58 *)this)->f4C = ((S_00657183_m58 *)this)->f48;
        ((S_00657183_m58 *)this)->f54 = 0;
        ((S_00657183_m58 *)this)->f30 = ((S_00657183_m58 *)this)->f14->f02;
        ((S_00657183_m58 *)this)->f36 = ((S_00657183_m58 *)this)->f14->f00;
        ((S_00657183_m58 *)this)->f34 = ((S_00657183_m58 *)this)->f14->f08;
        ((S_00657183_m58 *)this)->f48 = ((S_00657183_m58 *)this)->f14->f06;
        ((S_00657183_m58 *)this)->f38 = ((S_00657183_m58 *)this)->f14->f04;
        ((S_00657183_m58 *)this)->f68 = ((S_00657183_m58 *)this)->f14->f0A;
        local_4Ck = ((S_00657183_m58 *)this)->f14->f01;
        local_48e = local_4Ck * local_4Ck << 12;
        local_50g = local_48e > 0x400 ? func_00657A7C(local_48e - 0x400) : 0;
        ((S_00657183_m58 *)this)->f50 = (((S_00657183_m58 *)this)->f48 - ((S_00657183_m58 *)this)->f4C << 16) / ((S_00657183_m58 *)this)->f30;
        ((S_00657183_m58 *)this)->f40 = (((S_00657183_m58 *)this)->f38 - ((S_00657183_m58 *)this)->f3C << 16) / ((S_00657183_m58 *)this)->f30;
        ((S_00657183_m58 *)this)->f58 = func_00657A9A(0x800, local_50g) * 2;
        ((S_00657183_m58 *)this)->f37 = 0;
        ((S_00657183_m58 *)this)->f60 = 0;
        ((S_00657183_m58 *)this)->f64 = local_4Ck;
        ((S_00657183_m58 *)this)->f7A = 0;
        ((S_00657183_m58 *)this)->f7B = 0;
        ((S_00657183_m58 *)this)->f78 = *(u8 *)((char *)((S_00657183_m58 *)this)->f6C + ((S_00657183_m58 *)this)->f68 + 1);
        ((S_00657183_m58 *)this)->f79 = *(u8 *)((char *)((S_00657183_m58 *)this)->f6C + ((S_00657183_m58 *)this)->f68 + 1);
        local_54j = *(u8 *)((char *)((S_00657183_m58 *)this)->f6C + ((S_00657183_m58 *)this)->f6C->f00 + ((S_00657183_m58 *)this)->f68 * 2 + 1);
        ((S_00657183_m58 *)this)->f70 = (u8 *)((int)((S_00657183_m58 *)this)->f6C + local_54j);
        ((S_00657183_m58 *)this)->f74 = (int)((S_00657183_m58 *)this)->f6C + local_54j;
        ((S_00657183_m58 *)this)->f14++;
        ((S_00657183_m58 *)this)->f32++;
    }
    ((S_00657183_m58 *)this)->f7A++;
    ((S_00657183_m58 *)this)->f7A = ((S_00657183_m58 *)this)->f7A % ((S_00657183_m58 *)this)->f78;
    ((S_00657183_m58 *)this)->f7B++;
    ((S_00657183_m58 *)this)->f7B = ((S_00657183_m58 *)this)->f7B % ((S_00657183_m58 *)this)->f78;
    ((S_00657183_m58 *)this)->f0C[((S_00657183_m58 *)this)->f18].f46 = ((S_00657183_m58 *)this)->f70[((S_00657183_m58 *)this)->f7A];
    if (((S_00657183_m58 *)this)->f1C) {
        ((S_00657183_m58 *)this)->f0C[((S_00657183_m58 *)this)->f18].f58 = 1;
    }
    if (((S_00657183_m58 *)this)->f0C[((S_00657183_m58 *)this)->f18].f46 == 4) {
        ((S_00657183_m58 *)this)->f1C = 1;
    }
    if (((S_00657183_m58 *)this)->f36 == 1) {
        ((S_00657183_m58 *)this)->f5C += ((S_00657183_m58 *)this)->f58;
        ((S_00657183_m58 *)this)->f60 += ((S_00657183_m58 *)this)->f58;
    }
    if (((S_00657183_m58 *)this)->f36 == 2) {
        ((S_00657183_m58 *)this)->f5C -= ((S_00657183_m58 *)this)->f58;
        ((S_00657183_m58 *)this)->f60 += ((S_00657183_m58 *)this)->f58;
    }
    ((S_00657183_m58 *)this)->f30--;
    if (!((S_00657183_m58 *)this)->f30) {
        ((S_00657183_m58 *)this)->f37 = 1;
    }
    if (((S_00657183_m58 *)this)->f5C < 0) {
        ((S_00657183_m58 *)this)->f5C += 0x1000;
    }
    ((S_00657183_m58 *)this)->f5C %= 0x1000;
    ((S_00657183_m58 *)this)->f44 += ((S_00657183_m58 *)this)->f40;
    local_30a = ((S_00657183_m58 *)this)->f3C + (((S_00657183_m58 *)this)->f44 >> 16);
    ((S_00657183_m58 *)this)->f54 += ((S_00657183_m58 *)this)->f50;
    *(int *)&local_4i = ((S_00657183_m58 *)this)->f4C + (((S_00657183_m58 *)this)->f54 >> 16);
    local_Cj[0] = local_4i;
    local_Cj[1] = ((S_00657183_m58 *)this)->f5C;
    local_Cj[2] = 0;
    func_0065F1CC((S_0065F1CC_8 *)(int)local_Cj, (s16 *)(int)local_2Ca);
    func_0065EB5B((S_0065EB5B_8 *)(int)local_2Ca, (S_0065EB5B_C *)(int)local_40, (int)local_38b);
    ((S_00657183_m58 *)this)->f20 += local_38b[0];
    ((S_00657183_m58 *)this)->f24 += local_38b[1];
    ((S_00657183_m58 *)this)->f28 += local_38b[2];
    local_44f = (S_00657183_m44 *)((int)((S_00657183_m58 *)this)->f0C + ((S_00657183_m58 *)this)->f18 * 176);
    local_44f->f00 = ((S_00657183_m58 *)this)->f20;
    local_44f->f04 = ((S_00657183_m58 *)this)->f24;
    local_44f->f08 = ((S_00657183_m58 *)this)->f28;
    local_44f->f3C = ((S_00657183_m58 *)this)->f64;
    local_44f->f40 = ((S_00657183_m58 *)this)->f36;
    local_44f->f44 = ((S_00657183_m58 *)this)->f34;
    local_44f->f10 = 0;
    local_44f->f12 = ((S_00657183_m58 *)this)->f5C;
    local_44f->f14 = local_30a;
    func_0065F157((S_0065F157_8 *)((int)local_44f + 16), (s16 *)((int)local_44f + 24));
    local_44f->f2A = 0;
    local_44f->f2E = 0;
    local_44f->f32 = 0;
    local_44f->f10 = local_4i;
    this->func_00657FE2();
    ((S_00657183_m58 *)this)->f18++;
    ((S_00657183_m58 *)this)->f18 %= 80;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00657712 ff7 Object::func_00657712 */
void Object::func_00657712(void)
{
    S_00657712_m8 *local_8a;
    int local_4i;

    local_8a = (S_00657712_m8 *)(((S_00657712_mC *)this)->f0C + ((S_00657712_mC *)this)->f18 * 176);
    for (local_4i = 0; local_4i < local_8a->fAC; local_4i++) {
        ((Object *)*(int *)((char *)local_8a + local_4i * 4 + 92))->func_0065933B();
    }
    local_8a->fAC = 0;
}

/* @draft 0x00657773 ff7 Object::func_00657773 */
void Object::func_00657773(void)
{
    int local_74j;
    u8 local_70;
    int local_6Ck;
    S_00657773_m68 *local_68e;
    int local_64c;
    int local_60d[3];
    int local_54a[3];
    int local_48b[3];
    int local_3Cd[3];
    int local_30n[3];
    int local_24o[3];
    int local_18l[3];
    int local_Cl[3];

    local_68e = 0;
    local_68e = (S_00657773_m68 *)(((S_00657773_m78 *)this)->f0C + D_00D76FF8 % 80 * 176);
    ((Object *)local_68e)->func_00656B01((S_00656B01_8 *)(int)local_60d);
    for (local_64c = 1; local_64c < 80; local_64c++) {
        local_70 = local_64c < 40;
        local_68e = (S_00657773_m68 *)(((S_00657773_m78 *)this)->f0C + (D_00D76FF8 + local_64c) % 80 * 176);
        if (local_68e->f58) {
            continue;
        }
        ((Object *)local_68e)->func_00656B01((S_00656B01_8 *)(int)local_30n);
        ((Object *)((S_00657773_m78 *)this)->f00)->func_0065C5C8(local_68e->f46, local_64c - 1, (int)local_30n, (int)local_60d, (int)local_24o, (int)local_54a, 0, local_70);
        ((Object *)((S_00657773_m78 *)this)->f04)->func_0065C5C8(local_68e->f4C, local_64c - 1, (int)local_30n, (int)local_18l, (int)local_60d, (int)local_48b, 0, local_70);
        ((Object *)((S_00657773_m78 *)this)->f04)->func_0065C5C8(local_68e->f4C, local_64c + 79, (int)local_54a, (int)local_3Cd, (int)local_24o, (int)local_Cl, 1, local_70);
        for (local_6Ck = 0; local_6Ck < local_68e->fAC; local_6Ck++) {
            ((Object *)*(int *)((char *)local_68e + local_6Ck * 4 + 92))->func_006594E3(0);
        }
        for (local_74j = 0; local_74j < 4; local_74j++) {
            *(Block12 *)((char *)local_60d + local_74j * 12) = *(Block12 *)((char *)local_30n + local_74j * 12);
        }
    }
    ((Object *)((S_00657773_m78 *)this)->f00)->func_0065D556();
    ((Object *)((S_00657773_m78 *)this)->f04)->func_0065D556();
}

/* @draft 0x0065792F ff7 Object::func_0065792F */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void Object::func_0065792F(u8 arg0, int arg1, S_0065792F_10 *arg2)
{
    int local_60i;
    int local_5Cm;
    int local_58j;
    int local_54g;
    int local_50h;
    int local_4Ck;
    int local_48e;
    int local_44f;
    int unused_40p;
    int local_3Cg;
    int local_38d;
    int local_34e;
    int unused_30n;
    S_0065792F_m2C *local_2Cf;
    S_0065792F_m28 *local_28c;
    int local_24p;
    int local_20a;
    int local_1Cd;
    int unused_18j;
    int local_14o;
    int local_10o;
    int local_Ck;
    int unused_8l;
    int local_4i;

    local_5Cm = arg1 << 18;
    local_58j = 0;
    local_54g = 0;
    memset((char *)(int)&local_50h, 0, 4);
    local_4i = *(int *)&arg0 >> 8;
    local_60i = arg0;
    local_2Cf = (S_0065792F_m2C *)(((S_0065792F_m64 *)this)->f0C + local_4i % 80 * 176);
    local_28c = (S_0065792F_m28 *)(((S_0065792F_m64 *)this)->f0C + (local_4i + 1) % 80 * 176);
    func_0065ED27((S_0065ED27_8 *)((int)local_2Cf + 24), (S_0065ED27_C *)(int)&local_5Cm, (S_0065ED27_10 *)(int)&local_14o);
    func_0065ED27((S_0065ED27_8 *)((int)local_28c + 24), (S_0065ED27_C *)(int)&local_5Cm, (S_0065ED27_10 *)(int)&local_24p);
    local_4Ck = local_2Cf->f00 + (local_14o >> 18);
    local_48e = local_2Cf->f04 + (local_10o >> 18);
    local_44f = local_2Cf->f08 + (local_Ck >> 18);
    local_3Cg = local_28c->f00 + (local_24p >> 18);
    local_38d = local_28c->f04 + (local_20a >> 18);
    local_34e = local_28c->f08 + (local_1Cd >> 18);
    arg2->f00 = ((local_3Cg - local_4Ck) * local_60i >> 8) + local_4Ck;
    arg2->f04 = ((local_38d - local_48e) * local_60i >> 8) + local_48e;
    arg2->f08 = ((local_34e - local_44f) * local_60i >> 8) + local_44f;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00657A7C ff7 func_00657A7C */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00657A7C(int arg0)
{
    return (int)(sqrt((float)arg0 / 4096.0) * 4096.0);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00657A9A ff7 func_00657A9A */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_00657A9A(int arg0, int arg1)
{
    return (int)(atan2((float)arg0, (float)arg1) * 4096.0 / 6.28318530718);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00657ABB ff7 Object::func_00657ABB */
void Object::func_00657ABB(int arg0, int arg1, S_006523B4_m20 *arg2, S_00657ABB_14 *arg3)
{
    int local_68i;
    int local_64j;
    int local_60j;
    int local_5Cj;
    int unused_58b;
    int local_54h;
    int local_50e;
    int local_4Ch;
    int unused_48p;
    int local_44c;
    int local_40;
    int local_3Ch;
    int unused_38n;
    S_00657ABB_m34 *local_34b;
    S_00657ABB_m30 *local_30c;
    s16 local_2Cf;
    s16 local_28p;
    int local_24a;
    int local_20a;
    int local_1Ca;
    int unused_18j;
    int local_14o;
    int local_10l;
    int local_Ck;
    int unused_8l;
    int local_4i;

    local_4i = arg0 >> 8;
    local_68i = arg0 & 0xff;
    local_34b = (S_00657ABB_m34 *)(((S_00657ABB_m6C *)this)->f0C + local_4i % 80 * 176);
    local_30c = (S_00657ABB_m30 *)(((S_00657ABB_m6C *)this)->f0C + (local_4i + 1) % 80 * 176);
    local_64j = arg1 << 18;
    local_60j = 0;
    local_5Cj = 0;
    func_0065ED27((S_0065ED27_8 *)((int)local_34b + 24), (S_0065ED27_C *)(int)&local_64j, (S_0065ED27_10 *)(int)&local_14o);
    func_0065ED27((S_0065ED27_8 *)((int)local_30c + 24), (S_0065ED27_C *)(int)&local_64j, (S_0065ED27_10 *)(int)&local_24a);
    local_54h = local_34b->f00 + (local_14o >> 18);
    local_50e = local_34b->f04 + (local_10l >> 18);
    local_4Ch = local_34b->f08 + (local_Ck >> 18);
    local_44c = local_30c->f00 + (local_24a >> 18);
    local_40 = local_30c->f04 + (local_20a >> 18);
    local_3Ch = local_30c->f08 + (local_1Ca >> 18);
    arg2->f00 = ((local_44c - local_54h) * local_68i >> 8) + local_54h;
    arg2->f04 = ((local_40 - local_50e) * local_68i >> 8) + local_50e;
    arg2->f08 = ((local_3Ch - local_4Ch) * local_68i >> 8) + local_4Ch;
    arg3->f00 = local_34b->f10;
    arg3->f02 = local_34b->f12;
    arg3->f04 = local_34b->f14;
    local_28p = local_30c->f10;
    local_2Cf = local_34b->f10;
    if (local_28p - local_2Cf > 0x800) {
        local_2Cf += 0x1000;
    }
    if (local_2Cf - local_28p > 0x800) {
        local_28p += 0x1000;
    }
    arg3->f00 += (local_28p - local_2Cf) * local_68i >> 8;
    local_28p = local_30c->f12;
    local_2Cf = local_34b->f12;
    if (local_28p - local_2Cf > 0x800) {
        local_2Cf += 0x1000;
    }
    if (local_2Cf - local_28p > 0x800) {
        local_28p += 0x1000;
    }
    arg3->f02 += (local_28p - local_2Cf) * local_68i >> 8;
    local_28p = local_30c->f14;
    local_2Cf = local_34b->f14;
    if (local_28p - local_2Cf > 0x800) {
        local_2Cf += 0x1000;
    }
    if (local_2Cf - local_28p > 0x800) {
        local_28p += 0x1000;
    }
    arg3->f04 += (local_28p - local_2Cf) * local_68i >> 8;
}

/* @draft 0x00657D89 ff7 Object::func_00657D89 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void Object::func_00657D89(u8 arg0, int arg1, S_00657D89_10 *arg2, S_00657D89_14 *arg3)
{
    int local_68i;
    int local_64j;
    int local_60j;
    int local_5Cj;
    int local_58h;
    int local_54h;
    int local_50e;
    int local_4Ch;
    int unused_48p;
    int local_44c;
    int local_40;
    int local_3Ch;
    int unused_38n;
    S_00657D89_m34 *local_34b;
    S_00657D89_m30 *local_30c;
    s16 local_2Cf;
    s16 local_28p;
    int local_24a;
    int local_20a;
    int local_1Ca;
    int unused_18j;
    int local_14o;
    int local_10l;
    int local_Ck;
    int unused_8l;
    int local_4i;

    local_64j = arg1 << 16;
    local_60j = 0;
    local_5Cj = 0;
    memset((char *)(int)&local_58h, 0, 4);
    local_4i = *(int *)&arg0 >> 8;
    local_68i = arg0;
    local_34b = (S_00657D89_m34 *)(((S_00657D89_m6C *)this)->f0C + local_4i % 80 * 176);
    local_30c = (S_00657D89_m30 *)(((S_00657D89_m6C *)this)->f0C + (local_4i + 1) % 80 * 176);
    func_0065ED27((S_0065ED27_8 *)((int)local_34b + 24), (S_0065ED27_C *)(int)&local_64j, (S_0065ED27_10 *)(int)&local_14o);
    func_0065ED27((S_0065ED27_8 *)((int)local_30c + 24), (S_0065ED27_C *)(int)&local_64j, (S_0065ED27_10 *)(int)&local_24a);
    local_54h = local_34b->f00 + (local_14o >> 16);
    local_50e = local_34b->f04 + (local_10l >> 16);
    local_4Ch = local_34b->f08 + (local_Ck >> 16);
    local_44c = local_30c->f00 + (local_24a >> 16);
    local_40 = local_30c->f04 + (local_20a >> 16);
    local_3Ch = local_30c->f08 + (local_1Ca >> 16);
    arg2->f00 = ((local_44c - local_54h) * local_68i >> 8) + local_54h;
    arg2->f04 = ((local_40 - local_50e) * local_68i >> 8) + local_50e;
    arg2->f08 = ((local_3Ch - local_4Ch) * local_68i >> 8) + local_4Ch;
    arg3->f00 = local_34b->f10;
    arg3->f02 = local_34b->f12;
    arg3->f04 = 0;
    local_28p = local_30c->f10;
    local_2Cf = local_34b->f10;
    if (local_28p - local_2Cf > 0x800) {
        local_2Cf += 0x1000;
    }
    if (local_2Cf - local_28p > 0x800) {
        local_28p += 0x1000;
    }
    arg3->f00 += (local_28p - local_2Cf) * local_68i >> 8;
    local_28p = local_30c->f12;
    local_2Cf = local_34b->f12;
    if (local_28p - local_2Cf > 0x800) {
        local_2Cf += 0x1000;
    }
    if (local_2Cf - local_28p > 0x800) {
        local_28p += 0x1000;
    }
    arg3->f02 += (local_28p - local_2Cf) * local_68i >> 8;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x00657FE2 ff7 Object::func_00657FE2 */
void Object::func_00657FE2(void)
{
    int local_34k;
    int local_30;
    int local_2Cl;
    int unused_28a;
    s16 local_24d;
    int local_20e;
    s16 local_1Ce[2];
    s16 local_18c;
    s16 local_14a;
    u8 local_10n;
    s16 local_Cj;
    int local_8h;
    s16 local_4i;

    local_20e = 0;
    for (local_8h = 0; local_8h < 10; local_8h++) {
        ((Object *)((S_00657FE2_m38 *)this)->f08)->func_0065DCF3(local_8h, (u8 *)(int)&local_10n, (s16 *)(int)&local_Cj, (s16 *)(int)&local_24d, (s16 *)(int)&local_4i, (s16 *)(int)&local_14a);
        if (!local_10n && local_4i & 2) {
            this->func_00657D89(((S_00657FE2_m38 *)this)->f18 * 256, local_Cj, (S_00657D89_10 *)(int)&local_34k, (S_00657D89_14 *)(int)local_1Ce);
            *(int *)((char *)this + local_8h * 16 + 124) = local_34k;
            *(int *)((char *)this + local_8h * 16 + 128) = local_30;
            *(int *)((char *)this + local_8h * 16 + 132) = local_2Cl;
        }
        if (local_10n > 0) {
            if (local_8h < 6) {
                this->func_00657D89(((S_00657FE2_m38 *)this)->f18 * 256, local_Cj, (S_00657D89_10 *)(int)&local_34k, (S_00657D89_14 *)(int)local_1Ce);
                local_1Ce[0] = 0;
                local_1Ce[1] += local_14a;
                local_18c = 0;
            } else {
                this->func_00657ABB(((S_00657FE2_m38 *)this)->f18 * 256, local_Cj, (S_006523B4_m20 *)(int)&local_34k, (S_00657ABB_14 *)(int)local_1Ce);
                local_1Ce[1] += local_14a;
            }
            if (local_4i & 1) {
                local_30 = *(int *)((char *)this + local_8h * 16 + 128) - local_24d;
            } else {
                local_30 -= local_24d;
            }
            *(int *)((char *)((S_00657FE2_m38 *)this)->f0C + ((S_00657FE2_m38 *)this)->f18 * 176 + local_20e * 4 + 92) = ((Object *)D_00D7EABC)->func_00659963(local_10n, D_00D7EABC, (S_0065928D_8 *)(int)&local_34k, (P_009E5084 *)(int)local_1Ce);
            ((S_00657FE2_m38 *)this)->f0C[((S_00657FE2_m38 *)this)->f18].fAC++;
            local_20e++;
        }
    }
}

/* WHAT IT DOES: Frees the memory of a new in Object::func_00656C73 when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB4B0 ff7 by Object::func_00656C73 */

/* WHAT IT DOES: Frees the memory of a new in Object::func_00656C73 when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB4BB ff7 by Object::func_00656C73 */

/* WHAT IT DOES: Frees the memory of a new in Object::func_00656C73 when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB4C6 ff7 by Object::func_00656C73 */
