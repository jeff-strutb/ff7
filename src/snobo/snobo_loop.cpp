/* @flags /Od /Ob1 /Oi /GX */
#include "game.h"

/* The single precision forms, as the C library header gives them. The brackets round the whole
 * result are the header's too: they make the compiler keep the result in single precision. */
inline float sinf(float x) { return ((float)sin((double)x)); }
inline float cosf(float x) { return ((float)cos((double)x)); }
inline float atan2f(float y, float x) { return ((float)atan2((double)y, (double)x)); }
inline float sqrtf(float x) { return ((float)sqrt((double)x)); }

/* The parts of the snowboard game that are made at its start and thrown away at its end. */
struct C_00729520 {
    char _00[288];

    C_00729520();
    ~C_00729520();
};

struct C_00727CF0 {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    char _14[8];

    C_00727CF0()
    {
        f00 = 0;
        f04 = 0;
        f08 = 0;
        f0C = 0;
        f10 = 0;
    }
    ~C_00727CF0();
};

struct C_00726AAF {
    int f00;
    char _04[100];

    C_00726AAF(int model) { f00 = model; }
    ~C_00726AAF();
};

struct C_00722D0C {
    char _00[64];

    C_00722D0C();
    ~C_00722D0C();
};

/* A race time as the save file holds it: four bytes, also compared as one number. */
union RaceTime {
    u32 all;
    struct {
        u32 b0 : 8;
        u32 b1 : 8;
        u32 b2 : 8;
        u32 b3 : 8;
    } part;
};

/* The race times inside the game's context: the best one of each course and the five of its list. */
struct RaceTimes {
    char _00[20];
    RaceTime best[3];
    u8 f20[4];
    RaceTime list[3][5];
};

/* The saved part: the best time of each course and one byte for each. */
struct SavedTimes {
    u8 best[3][4];
    u8 f0C[3];
};

/* One corner, and one piece of the course: its corners and the three corners of each face. */
struct Corner {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
};

struct CoursePiece {
    char _00[8];
    Corner corner[42];
    char _158[252];
    u8 face[72][4];
};

struct Vec3 {
    float x;
    float y;
    float z;
};

extern u8 D_00DB2143;

/* A colour with red and blue changed over, as the screen wants it. */
inline u32 SwapColour(u32 c)
{
    return (c & 0xff0000) >> 16 | 0xff000000 | c & 0xff00 | (c & 0xff) << 16;
}

/* @draft 0x00719020 ff7 func_00719020 */
void func_00719020(S_0040AA70_m8 *arg0)
{
    int local_4i;

    local_4i = func_00404D80();
    if (!local_4i) {
        func_0066014A(0, 0, 320, 240, arg0);
    } else if (local_4i == 1) {
        func_0066014A(160, 120, 320, 240, arg0);
    } else {
        func_0066014A(0, 0, 640, 480, arg0);
    }
}

/* @draft 0x00719091 ff7 func_00719091 */
int func_00719091(S_0040AA70_m8 *arg0)
{
    int local_80d[16];
    int local_40m[16];

    func_0066BF60((S_005EF440_m4 *)(int)local_80d);
    func_0067C291((int)local_80d, arg0);
    func_0066BF60((S_005EF440_m4 *)(int)local_40m);
    func_0067C30C((int)local_40m, arg0);
    func_00719020(arg0);
    func_0067C37E(0x4260999a, 0x42800000, 0x46800000, 0, 0, (float)(int)arg0->f850, (float)(int)arg0->f854, arg0);
    return 1;
}

/* @draft 0x00719120 ff7 func_00719120 */
void func_00719120(void)
{
    D_00917950->f184 = 0x45800000;
    D_00917950->f1E0 = 0x45400000;
    if (!D_00DC9C44) {
        D_00917950->f23C = (P_00917950_23C *)D_0092B940;
        D_00917950->f240 = (u8 *)D_00938188;
        D_00917950->f244 = (int)"WX";
        D_00917950->f248 = (int)D_00938DF8;
        D_00917950->f24C = (int)D_0093ABC8;
        D_00917950->f250 = (int)D_0093B0C0;
        D_00917950->f254 = (int)D_0093B340;
        D_00917950->f258 = (P_00917950_258 *)D_0093B5C0;
        D_00917950->f25C = (int)D_0093B660;
        D_00917950->f260 = (s16 *)D_00917968;
        D_00917950->f264 = 0;
    } else {
        D_00917950->f23C = (P_00917950_23C *)D_00917BC0;
        D_00917950->f240 = (u8 *)D_00928230;
        D_00917950->f244 = (int)D_00928490;
        D_00917950->f248 = (int)D_00928DF8;
        D_00917950->f24C = (int)D_0092AA28;
        D_00917950->f250 = (int)D_0092AEE0;
        D_00917950->f254 = (int)D_0092B140;
        D_00917950->f258 = (P_00917950_258 *)D_0092B3A0;
        D_00917950->f25C = (int)D_0092B480;
        D_00917950->f260 = (s16 *)D_00917958;
        D_00917950->f264 = (s16 *)D_00917978;
    }
}

/* WHAT IT DOES: Starts the snowboard game.
 * HOW: Opens the archive snowboard-us.lgp, loads for_ev.tmd when D_00DC9C44 is 1 and for_gs.tmd otherwise,
 *      makes the rider and the other parts of the game, and names the first function of the main loop. If a
 *      constructor throws, the memory it was to fill is freed by code the compiler adds.
 * Entry: arg0 = the game
 * Exit: returns 1, or 0 when a file or a part is missing */
/* @draft 0x007192AF ff7 func_007192AF */
int func_007192AF(int arg0)
{
    func_0068E7FC((s8 *)func_00407802(), (u8 *)D_00DC98D0);
    if (!func_00674C31("snowboard-us.lgp", 10)) {
        return 0;
    }
    func_00719120();
    D_00917950->f274 = (int)new C_00729520;
    if (!func_00719091((S_0040AA70_m8 *)arg0)) {
        return 0;
    }
    D_00917950->f00 = (int)new C_00727CF0;
    if (D_00DC9C44 == 1) {
        if (!((Object *)D_00917950->f00)->func_00727C60((S_00428FFC_mC *)"for_ev.tmd", 0)) {
            return 0;
        }
        D_00917950->f08 = 0;
    } else {
        if (!((Object *)D_00917950->f00)->func_00727C60((S_00428FFC_mC *)"for_gs.tmd", 0)) {
            return 0;
        }
        switch (D_00DB2143) {
        case 2:
            D_00917950->f08 = 1;
            break;
        case 8:
            D_00917950->f08 = 2;
            break;
        default:
            D_00917950->f08 = 0;
        }
    }
    D_00DC98CC = 1;
    D_00917950->f04 = (S_00720E1D_m8 *)new C_00726AAF(D_00917950->f00);
    ((Object *)D_00917950->f04)->func_0072669B(D_00917950->f08);
    D_00DC92BC = (int)new C_00722D0C;
    if (!D_00DC92BC) {
        return 0;
    }
    if (!((Object *)D_00DC92BC)->func_00722D1A()) {
        return 0;
    }
    func_0065E735(24, 240, 640, 240, 0, 0);
    func_0071B538();
    if (D_00DC9C44 == 1) {
        D_00917950->f278->f00 = 186;
        D_00917950->f278->f04 = 64;
        func_00736F40(D_00917950->f278->f00, D_00917950->f278->f04, 0, 0, 0, 0, 0, 0, 0);
        D_00917950->f278->f00 = 184;
        D_00917950->f278->f04 = 127;
        func_00736F40(D_00917950->f278->f00, D_00917950->f278->f04, 0, 0, 0, 0, 0, 0, 0);
        D_00917950->f278->f00 = 188;
        D_00917950->f278->f04 = 0;
        func_00736F40(D_00917950->f278->f00, D_00917950->f278->f04, 0, 0, 0, 0, 0, 0, 0);
        D_00917950->f278->f00 = 16;
        D_00917950->f278->f04 = 65;
        func_00736F40(D_00917950->f278->f00, D_00917950->f278->f04, 0, 0, 0, 0, 0, 0, 0);
        D_00917950->f278->f00 = 192;
        D_00917950->f278->f04 = 127;
        func_00736F40(D_00917950->f278->f00, D_00917950->f278->f04, 0, 0, 0, 0, 0, 0, 0);
    }
    if (!D_00DC9C44) {
        func_0071B5BC();
        D_00DC9294 = 1;
        D_00DC92D4 = (int)func_00719BF0;
    } else {
        func_0071C1D5(0, 0, 16);
        func_0072066D();
        D_00DC9294 = 1;
        D_00917950->fF0 = 0;
        D_00917950->fF2 = 0;
        D_00DC9230 = 0;
        D_00DC92D4 = (int)func_00719C39;
    }
    return 1;
}

/* WHAT IT DOES: Ends the snowboard game.
 * HOW: Runs the closing functions, frees the parts of the game and the models and closes the archive.
 * Entry: nothing
 * Exit: nothing */
/* @implements 0x007197AA ff7 func_007197AA */
void func_007197AA(void)
{
    if (!D_00DC9C44) {
        func_0071B6FC();
        func_0071BB31();
        func_00738FEB();
    }
    if (D_00DC9C44 == 1) {
        D_00917950->f278->f00 = 192;
        D_00917950->f278->f04 = 0;
        func_00736F40(D_00917950->f278->f00, D_00917950->f278->f04, 0, 0, 0, 0, 0, 0, 0);
        func_00719E7B();
    }
    func_0071B585();
    func_0065E7F7();
    delete (C_00722D0C *)D_00DC92BC;
    delete (C_00727CF0 *)D_00917950->f00;
    delete (C_00726AAF *)D_00917950->f04;
    delete (C_00729520 *)D_00917950->f274;
    func_0067563D(10);
    func_0068E7FC((s8 *)D_00DC98D0, 0);
}

/* @draft 0x0071996E ff7 func_0071996E */
void func_0071996E(S_0071996E_8 *arg0)
{
    float local_4i;

    local_4i = 0.00024414062f;
    arg0->f00 = D_00917950->f16C * local_4i - (float)D_00917950->f84;
    arg0->f04 = D_00917950->f170 * local_4i - (float)D_00917950->f88;
    arg0->f08 = D_00917950->f174 * local_4i - (float)D_00917950->f8C;
}

/* @draft 0x007199DC ff7 func_007199DC */
int func_007199DC(S_0040AA70_m8 *arg0)
{
    if (D_00DC9294) {
        func_00719B20(arg0);
        func_00722C50();
        ((Object *)D_00DC92BC)->func_00723CB0();
        while (D_00917950->f26C + 1.0f < D_00917950->f268) {
            D_00917950->f270 = 0;
            ((int (*)())D_00DC92D4)();
            D_00917950->f26C += 1.0f;
        }
        D_00917950->f270 = 1;
        ((int (*)())D_00DC92D4)();
        D_00917950->f26C += 1.0f;
        func_0072B3E0(0, 0, 0);
        ((Object *)D_00DC92BC)->func_00723280();
        if (D_00DC92D4 == (int)func_0071A426) {
            func_0071AF7F();
            ((Object *)D_00DC92BC)->func_0072380E();
        } else if (D_00DC92D4 == (int)func_00719E98 || (D_00DC92D4 == (int)func_00719F9E || D_00DC92D4 == (int)func_0071A120)) {
            ((Object *)D_00DC92BC)->func_0072380E();
        }
        D_00917950->f0C++;
    }
    return !D_00DC9294;
}

/* @draft 0x00719B20 ff7 func_00719B20 */
void func_00719B20(S_0040AA70_m8 *arg0)
{
    float local_1Cl;
    double local_18d;
    int local_10c[2];
    int local_8f;
    int local_4i;

    if (D_00917A28) {
        func_0065FE40((int)&D_00DC9220);
        D_00917950->f268 = 0.0f;
        D_00917950->f26C = 0.0f;
        D_00917A28 = 0;
    } else {
        func_0065FE40((int)&local_8f);
        func_0065FE70((int)&local_8f, (int)&D_00DC9220, (int)local_10c);
        local_18d = func_0065FEFD((S_0065FEFD_8 *)(int)local_10c) / arg0->f30;
        local_1Cl = local_18d * 60.0;
        if (local_1Cl >= 32.0f) {
            local_1Cl = 32.0f;
        }
        D_00917950->f268 += local_1Cl;
        D_00DC9220 = local_8f;
        D_00DC9224 = local_4i;
    }
}

/* @draft 0x00719BF0 ff7 func_00719BF0 */
void func_00719BF0(void)
{
    func_0071FF38();
    func_0071B6FC();
    func_0071C1D5(0, 0, 16);
    if (!D_00DC9C44) {
        func_007390F7(0);
    }
    func_0072014B();
    func_0071FAFA(0);
    D_00DC92D4 = (int)func_00719C39;
}

/* @draft 0x00719C39 ff7 func_00719C39 */
void func_00719C39(void)
{
    func_0071FAFA(*(u8 *)&D_00DC9230 << 16 | *(u8 *)&D_00DC9230 * 256 | *(u8 *)&D_00DC9230);
    D_00DC9230 += 4;
    if (D_00DC9230 >= 256) {
        D_00DC9230 = 0;
        D_00DC92D4 = (int)func_00719C95;
    }
}

/* @draft 0x00719C95 ff7 func_00719C95 */
void func_00719C95(void)
{
    int local_10e;
    int local_Cl[3];

    if (D_00917950->f144 & 0x800) {
        func_0072069C(0);
        D_00DC9230 = 255;
        if (!D_00DC9C44) {
            func_007390F7(127);
        }
    }
    D_00DC9230++;
    local_10e = D_00DC9230;
    if (local_10e < 128) {
        func_0071FAD2(256 - local_10e * 2);
        if (!D_00DC9C44) {
            func_007390F7(local_10e);
        }
    }
    if (local_10e < 256) {
        *(s16 *)&D_00917988 = (local_10e * 96 >> 8) - 32;
        D_0091798A = 0x1000 - (local_10e * 0x800 >> 8);
        *(s16 *)&D_0091798C = 0;
        *(s16 *)&D_00917990 = 0;
        D_00917992 = (local_10e * 64 >> 8) + 64;
        D_00917994 = (local_10e * 224 >> 8) + 96;
    } else {
        D_00917988 = D_00917998;
        D_0091798C = D_0091799C;
        D_00917990 = D_009179A0;
        *(int *)&D_00917994 = D_009179A4;
    }
    func_0071D7FB((S_00660BA1_C *)((int)D_00917950 + 364), (S_00660BA1_C *)((int)D_00917950 + 364));
    func_0071B9DF();
    func_0071EACF((int)func_00660AC0(0));
    func_0071C720(1, 2);
    func_0071996E((S_0071996E_8 *)(int)local_Cl);
    func_007206AB((S_007206AB_8 *)(int)local_Cl, func_00660AC0(0), 1, 1);
    if ((D_00917950->f154 & 0xff) != 16 && D_00DC9230 > 255) {
        D_00DC92D4 = (int)func_0071A426;
        if (!D_00DC9C44) {
            D_00DC9230 = 0;
        } else {
            D_00917950->f68 = 1;
        }
    }
}

/* @draft 0x00719E7B ff7 func_00719E7B */
void func_00719E7B(void)
{
    D_00DB2092 = D_00917A40[D_00917950->fE8];
}

/* @draft 0x00719E98 ff7 func_00719E98 */
void func_00719E98(void)
{
    D_00917950->f144 = 0;
    D_00917950->f140 = 0;
    func_0071EE16();
    ((Object *)D_00DC92BC)->func_0072542C(func_00660AC0(0), D_00DC9230);
    if (D_00DC9230++ >= 80) {
        D_00917950->f154 = D_00917950->f78 >= 100 ? 27 : D_00917950->f78 >= 70 ? 30 : D_00917950->f78 >= 50 ? 0 : D_00917950->f78 >= 30 ? 29 : 31;
        D_00DC9238 = 0;
        D_00DC9244 = func_00720293();
        D_00DC92D4 = (int)func_0071A120;
    }
}

/* @draft 0x00719F9E ff7 func_00719F9E */
void func_00719F9E(void)
{
    if (D_00DC9234 && !D_00DC9230) {
        func_0071FD41(4, 441, 127);
    }
    D_00917950->f144 = 0;
    D_00917950->f140 = 0;
    func_0071EE16();
    ((Object *)D_00DC92BC)->func_00725840(D_00917950->f7E - 1, D_00DC9240, D_00DC9230);
    D_00DC9230++;
    if (D_00DC9230 > 36) {
        D_00917950->f154 = D_00DC9234 ? 30 : D_00917950->f74 >= 30 ? 0 : D_00917950->f74 >= 15 ? 29 : 31;
        D_00917950->f278->f00 = 167;
        D_00917950->f278->f04 = 300;
        D_00917950->f278->f08 = 0;
        func_00736F40(D_00917950->f278->f00, D_00917950->f278->f04, D_00917950->f278->f08, 0, 0, 0, 0, 0, 0);
        D_00DC9238 = 0;
        D_00DC9244 = func_00720293();
        D_00DC92D4 = (int)func_0071A120;
    }
}

/* @draft 0x0071A120 ff7 func_0071A120 */
void func_0071A120(void)
{
    if (D_00DC9238) {
        if (D_00917950->f144 & 0x1000) {
            D_00DC9238 = 0;
        }
    } else if (D_00917950->f144 & 0x4000) {
        D_00DC9238 = 1;
    }
    D_00DC9248 = D_00917950->f140;
    D_00DC924C = D_00917950->f144;
    D_00917950->f144 = 0;
    D_00917950->f140 = 0;
    func_0071EE16();
    D_00917950->f140 = D_00DC9248;
    D_00917950->f144 = D_00DC924C;
    ((Object *)D_00DC92BC)->func_00723A24(D_00DC9238);
    ((Object *)D_00DC92BC)->func_00725193(D_00DC9244);
    if (D_00917950->f80) {
        ((Object *)D_00DC92BC)->func_00725840(D_00917950->f7E - 1, D_00DC9240, D_00DC9230);
    } else {
        ((Object *)D_00DC92BC)->func_0072542C(func_00660AC0(0), D_00DC9230);
    }
    if (D_00917950->f144 & 0x860) {
        D_00DC9230 = 0;
        D_00DC92D4 = D_00DC9238 ? (int)func_0071A3A5 : (int)func_0071A296;
    }
}

/* @draft 0x0071A296 ff7 func_0071A296 */
void func_0071A296(void)
{
    if (!D_00DC9230) {
        func_007200CF();
    } else {
        func_0073ACD3();
    }
    D_00DC9230 += 8;
    if (D_00DC9230 < 256) {
        func_0071FAD2(D_00DC9230);
        D_00917950->f144 = 0;
        D_00917950->f140 = 0;
        D_00917950->f6E = 0;
        func_0071ED63();
    } else if (!D_00DC9C44) {
        if (D_00DC92B0 && (D_00917950->f80 && (D_009179AA < 0x2220 && D_00917950->f10 < D_009179B4[D_00917950->f7E].f00))) {
            func_0071BB97();
        }
        func_0071FAFA(0xffffff);
        D_00DC92D4 = (int)func_0071A376;
    }
}

/* @draft 0x0071A376 ff7 func_0071A376 */
void func_0071A376(void)
{
    func_0072014B();
    func_0071C1D5(0, 0, 16);
    func_0071FAFA(0xffffff);
    D_00DC92D4 = (int)func_00719C95;
}

/* @draft 0x0071A3A5 ff7 func_0071A3A5 */
void func_0071A3A5(void)
{
    if (!D_00DC9230) {
        func_007200CF();
    }
    D_00DC9230 += 8;
    if (D_00DC9230 < 256) {
        func_0071FAE6(D_00DC9230);
        D_00917950->f144 = 0;
        D_00917950->f140 = 0;
        D_00917950->f6E = 0;
        func_0071ED63();
    } else {
        func_0071FAFA(0);
        D_00DC9294 = 0;
    }
}

/* @draft 0x0071A426 ff7 func_0071A426 */
void func_0071A426(void)
{
    int local_Cl[3];

    func_0071B8ED();
    D_00917950->f6E = !D_00917950->f6C;
    if (D_00917950->f6E) {
        func_0071EF63();
    }
    func_0071996E((S_0071996E_8 *)(int)local_Cl);
    func_0071C720(1, D_00917950->f13C->f10[D_00917950->fEA] + 1);
    if (D_00917950->f6E) {
        func_0071BA3F();
    }
    func_007206AB((S_007206AB_8 *)(int)local_Cl, func_00660AC0(0), D_00917950->f6E, 1);
    if (D_00917950->f6E) {
        if (D_00917950->f70-- < 0 && D_00917950->f15A < 4) {
            D_00917950->f70 = 8;
        }
        if (!(D_00917950->f80 & D_00DC98CC)) {
            ((Object *)D_00917950->f00)->func_007290CB((S_007290CB_8 *)((int)D_00917950 + 328), D_00917950->f6E);
        }
    }
    if (!D_00DC9C44) {
        if (D_00917950->f80) {
            func_00720260();
            func_0071BC21();
            func_0071BE0C();
        }
        if (D_00917950->f13C->f0C[D_00917950->fEA] & 0x80) {
            D_00917950->f68 = 0;
            D_00DC9230 = 0;
            D_00DC9234 = D_00917950->f80 && (*(int *)((char *)D_00917950 + D_00917950->f7E * 4 + 16) && *(int *)((char *)D_00917950 + D_00917950->f7E * 4 + 16) > D_00917950->f10);
            func_0071FC31();
            D_00DC923C = 16;
            D_00DC92B0 = 1;
            D_00DC92D4 = (int)func_0071ADCF;
            if (!D_00DC9C44) {
                D_00917950->f278->f00 = 160;
                D_00917950->f278->f04 = 0;
                func_00736F40(D_00917950->f278->f00, D_00917950->f278->f04, 0, 0, 0, 0, 0, 0, 0);
                func_00738FEB();
                func_00738215(46, 0, 127);
            }
        }
    } else if (D_00917950->f13C->f0C[D_00917950->fEA] & 0x80) {
        func_0071A708((S_0071A708_8 *)func_00660AC0(0));
        D_00DC92D4 = (int)func_0071A855;
    }
}

/* @draft 0x0071A708 ff7 func_0071A708 */
void func_0071A708(S_0071A708_8 *arg0)
{
    s16 local_14i;
    int local_10d;
    S_0071A708_mC *local_Cf;
    s16 local_8f;
    S_0071A708_m4 *local_4i;

    local_14i = D_00917950->f264[D_00917950->fE8];
    func_0065F03D(D_00917950->fF2, (S_0065EE1B_8 *)((int)arg0 + 64));
    local_8f = D_00917A30[(D_00917950->fEE >> 1) % 6];
    local_10d = (int)D_00917950->f23C + D_00917950->f240[local_14i] * 884;
    local_Cf = (S_0071A708_mC *)(local_10d + local_8f * 8 + 8);
    arg0->f10 = local_Cf->f00;
    arg0->f12 = local_Cf->f02;
    arg0->f14 = local_Cf->f04 - 128;
    func_0065EA66((S_0065EA66_8 *)((int)arg0 + 64), (S_0065EA66_C *)((int)arg0 + 16), (int)arg0 + 32);
    local_4i = (S_0071A708_m4 *)(D_00917950->f248 + local_14i * 12);
    D_00917950->f84 = arg0->f20 + local_4i->f00;
    D_00917950->f88 = arg0->f24 + local_4i->f04;
    D_00917950->f8C = arg0->f28 + local_4i->f08;
}

/* WHAT IT DOES: Runs one step of the race with no key pressed.
 * HOW: Nothing more happens before the last piece. There, past face 60, states 1, 17 and 18 turn into state
 *      3, and when D_00DC92B4 is set the main loop goes on to func_0071A924.
 * Entry: nothing
 * Exit: nothing */
/* @implements 0x0071A855 ff7 func_0071A855 */
void func_0071A855(void)
{
    D_00917950->f144 = 0;
    D_00917950->f140 = 0;
    func_0071AA69(1, 1);
    if (D_00917950->fEC != D_00917950->f264[D_00917950->fE8]) {
        return;
    }
    if (D_00917950->fEE >= 60) {
        switch ((s8)D_00917950->f154) {
        case 1:
        case 17:
        case 18:
            D_00917950->f154 = 3;
        }
    }
    if (D_00DC92B4) {
        D_00DC9234 = 0;
        D_00DC9230 = D_00DC9234;
        D_00DC92D4 = (int)func_0071A924;
    }
}

/* @draft 0x0071A924 ff7 func_0071A924 */
void func_0071A924(void)
{
    D_00917950->f17C -= 3072.0f;
    if (*(s8 *)((char *)D_00917950 + 340) >= 3 && *(s8 *)((char *)D_00917950 + 340) <= 6) {
        D_00917950->f140 |= 0x40;
        D_00917950->f144 = 0;
    } else {
        D_00917950->f144 = 0;
        D_00917950->f140 = 0;
    }
    func_0071AA69(1, 1);
    D_00DC9230++;
    if (D_00DC9230 > 60) {
        D_00DC9234 += 2;
        func_0071FAD2(D_00DC9234);
        if (D_00DC9234 >= 252) {
            D_00DC92D4 = (int)func_0071AA0B;
        }
    }
}

/* @draft 0x0071AA0B ff7 func_0071AA0B */
void func_0071AA0B(void)
{
    u8 local_4i;

    D_00DC9234 -= 4;
    *(int *)&local_4i = D_00DC9234;
    func_0071FAFA(local_4i << 16 | local_4i * 256 | local_4i);
    if (D_00DC9234 <= 0) {
        D_00DC9294 = 0;
    }
}

/* WHAT IT DOES: Moves and draws everything on the slope for one step.
 * HOW: Moves the rider, finds the piece and the face he is on and the height of the ground there, then
 *      draws the slope, the actors and the rider.
 * Entry: arg0 = 1 to move the rider; arg1 = 1 to draw the slope
 * Exit: f160 of the game holds the height of the ground */
/* @implements 0x0071AA69 ff7 func_0071AA69 */
void func_0071AA69(int arg0, int arg1)
{
    int local_28k;
    int local_24i;
    s16 local_20g[2];
    int local_1Ch;
    int local_18c[2];
    int local_10a[2];
    S_0071AA69_m8 *local_8g;
    S_0071AA69_m4 *local_4i;

    func_0071B8ED();
    D_00917950->f6E = 1;
    if (arg0) {
        func_0071E913(D_00917950->fEA, D_00917950->fEE, (S_0071E913_10 *)((int)D_00917950 + 444), (S_0071E913_14 *)func_00660AC0(0));
        func_007223FD((S_007223FD_8 *)((int)D_00917950 + 328), (int)func_00660AC0(0));
    }
    if (!D_00DC92B4) {
        func_0071D7FB((S_00660BA1_C *)((int)D_00917950 + 364), (S_00660BA1_C *)((int)D_00917950 + 148));
        D_00917950->fEC = D_00917950->fEA + D_00917950->f260[D_00917950->fE8];
    }
    local_8g = (S_0071AA69_m8 *)((int)D_00917950->f23C + D_00917950->f13C->f08[D_00917950->fEA] * 884);
    func_0071ECA8((int)func_00660AC0(0));
    local_4i = (S_0071AA69_m4 *)(D_00917950->fEA > 0 ? (int)D_00917950->f23C + D_00917950->f13C->f08[D_00917950->fEA - 1] * 884 + 344 : (int)local_8g + 8);
    for (local_24i = 0; local_24i < 3; local_24i++) {
        local_28k = ((CoursePiece *)local_8g)->face[D_00917950->fEE][local_24i];
        *(Block8 *)((char *)local_20g + local_24i * 8) = ((Block8 *)local_8g)[local_28k + 1];
        if (local_28k < 7) {
            *(s16 *)((char *)local_20g + local_24i * 8 + 2) = local_4i[local_28k].f02 - local_4i->f02;
        }
    }
    if (D_00DC92B4) {
        D_00917950->f160 = 2.1474836e+09f;
    } else {
        D_00917950->f160 = (float)(D_00917950->f13C->f1C[D_00917950->fEA].f04 + func_0071E78E((S_0071E78E_8 *)((int)D_00917950 + 246), (S_0071E78E_C *)(int)local_20g, (S_0071E78E_10 *)(int)local_18c, (S_0071E78E_14 *)(int)local_10a)) * 4096.0f;
    }
    if (arg0) {
        func_00722746((S_00722746_8 *)((int)D_00917950 + 328));
    }
    if (D_00917950->f15A > 8) {
        D_00917950->f1AC = 0.0f;
        D_00917950->f1A4 = 0.0f;
    } else {
        func_0071E8B6((S_0071E8B6_8 *)((int)D_00917950 + 444), (S_0071E8B6_C *)((int)D_00917950 + 420));
    }
    func_0071996E((S_0071996E_8 *)D_00DC9288);
    if (arg1) {
        func_0071C720(2 - (D_00917950->f264[D_00917950->fE8] - D_00917950->fEC) + 5, 8);
    }
    func_0071BA3F();
    func_007206AB((S_007206AB_8 *)D_00DC9288, func_00660AC0(0), D_00917950->f6E, 0);
    func_00720167();
}

/* @draft 0x0071ADCF ff7 func_0071ADCF */
void func_0071ADCF(void)
{
    switch ((u32)*(s8 *)((char *)D_00917950 + 340)) {
    case 1:
    case 2:
    case 17:
    case 18:
    case 22:
        D_00917950->f154 = 28;
        break;
    case 19:
    case 20:
    case 21:
    case 25:
        D_00917950->f154 = 0;
    }
    if (D_00DC9234) {
        ((Object *)D_00DC92BC)->func_00724CF1();
    }
    D_00917950->f144 = 0;
    D_00917950->f140 = 0;
    func_0071ED63();
    D_00DC9230++;
    if (!(D_00917950->f154 & 0xff)) {
        D_00DC9C40 = 0;
        func_0071FB0E();
        D_00DC92D4 = (int)func_0071AECF;
    }
}

/* @draft 0x0071AECF ff7 func_0071AECF */
void func_0071AECF(void)
{
    if (D_00DC9234) {
        ((Object *)D_00DC92BC)->func_00724CF1();
    }
    D_00917950->f144 = 0;
    D_00917950->f140 = 0;
    func_0071EE16();
    if (D_00DC9230++ > 240) {
        D_00DC9230 = 0;
        if (D_00917950->f80) {
            D_00DC9240 = func_0071B825();
        } else {
            func_0071B7A3();
        }
        D_00DC92D4 = D_00917950->f80 ? (int)func_00719F9E : (int)func_00719E98;
    }
}

/* @draft 0x0071AF7F ff7 func_0071AF7F */
void func_0071AF7F(void)
{
    if (D_00DC9C44 == 1) {
        if (D_00917950->f144 & 0x800) {
            D_00917950->f6C ^= 1;
        }
        if (D_00917950->f6C) {
            D_00917950->f278->f00 = 153;
            func_00736F40(D_00917950->f278->f00, 0, 0, 0, 0, 0, 0, 0, 0);
        } else {
            D_00917950->f278->f00 = 152;
            func_00736F40(D_00917950->f278->f00, 0, 0, 0, 0, 0, 0, 0, 0);
        }
    } else if (!D_00917950->f6C) {
        if (D_00917950->f144 & 0x800) {
            D_00917950->f6C = 1;
            func_00738F3B();
            if (D_00917950->f80) {
                D_00DC9274 = 1;
                D_00DC9228 = 1;
            } else {
                D_00DC9274 = 0;
                D_00DC9228 = 0;
            }
            D_00917950->f278->f00 = 153;
            func_00736F40(D_00917950->f278->f00, 0, 0, 0, 0, 0, 0, 0, 0);
        }
    } else {
        if (D_00917950->f144 & 0x1000) {
            D_00DC9228--;
        }
        if (D_00917950->f144 & 0x4000) {
            D_00DC9228++;
        }
        switch (D_00DC9274) {
        case 0:
            if (D_00DC9228 < 0) {
                D_00DC9228 = 0;
            } else if (D_00DC9228 > 2) {
                D_00DC9228 = 2;
            }
            ((Object *)D_00DC92BC)->func_00723998(D_00DC9228);
            break;
        case 1:
            if (D_00DC9228 < 0) {
                D_00DC9228 = 0;
            } else if (D_00DC9228 > 3) {
                D_00DC9228 = 3;
            }
            ((Object *)D_00DC92BC)->func_007239B4(D_00DC9228);
            break;
        case 2:
            if (D_00DC9228 < 0) {
                D_00DC9228 = 0;
            } else if (D_00DC9228 > 1) {
                D_00DC9228 = 1;
            }
            ((Object *)D_00DC92BC)->func_007239D0(D_00DC9228);
            break;
        case 3:
            if (D_00DC9228 <= 0) {
                D_00DC9228 = 0;
                D_009179E8 = 0;
            } else if (D_00DC9228 == 1) {
                D_009179E8 = 1;
            } else if (D_00DC9228 == 2) {
                D_009179E8 = 2;
            } else if (D_00DC9228 >= 3) {
                D_00DC9228 = 3;
                D_009179E8 = 3;
            }
            ((Object *)D_00DC92BC)->func_007239EC(D_00DC9228);
            break;
        case 4:
            if (D_00DC9228 <= 0) {
                D_00DC9228 = 0;
                D_00DC98CC = 0;
            } else if (D_00DC9228 >= 1) {
                D_00DC9228 = 1;
                D_00DC98CC = 1;
            }
            ((Object *)D_00DC92BC)->func_00723A08(D_00DC9228);
        }
        if (D_00917950->f144 & 0x860) {
            switch (D_00DC9274) {
            case 1:
                if (!D_00DC9228) {
                    D_00DC9274 = 2;
                    break;
                }
                D_00DC9228--;
            case 0:
                switch (D_00DC9228) {
                case 0:
                    D_00917950->f6C = 0;
                    break;
                case 1:
                    D_00DC92D4 = (int)func_0071A296;
                    func_00738FEB();
                    D_00917950->f6C = 0;
                    break;
                case 2:
                    D_00DC92D4 = (int)func_0071A3A5;
                    func_00738FEB();
                    D_00917950->f6C = 0;
                }
                break;
            case 2:
                switch (D_00DC9228) {
                case 0:
                    D_00DC9274 = 3;
                    D_00DC9228 = D_009179E8;
                    break;
                case 1:
                    D_00DC9274 = 4;
                    D_00DC9228 = D_00DC98CC;
                }
                break;
            case 3:
                switch (D_00DC9228) {
                case 0:
                    D_009179E8 = 0;
                    break;
                case 1:
                    D_009179E8 = 1;
                    break;
                case 2:
                    D_009179E8 = 2;
                    break;
                case 3:
                    D_009179E8 = 3;
                }
                D_00917950->f6C = 0;
                break;
            case 4:
                switch (D_00DC9228) {
                case 0:
                    D_00DC98CC = 0;
                    break;
                case 1:
                    D_00DC98CC = 1;
                }
                D_00917950->f6C = 0;
            }
        }
        if (!D_00917950->f6C && (D_00DC92D4 != (int)func_0071A296 && D_00DC92D4 != (int)func_0071A3A5)) {
            D_00917950->f278->f00 = 152;
            func_00736F40(D_00917950->f278->f00, 0, 0, 0, 0, 0, 0, 0, 0);
            if (!D_00DC9C44) {
                func_00738F93();
            }
        }
    }
}

/* @draft 0x0071B538 ff7 func_0071B538 */
void func_0071B538(void)
{
    int local_4i;

    for (local_4i = 13; local_4i >= 0; local_4i--) {
        func_0073BEB3(D_009179F0[local_4i], 0);
    }
    D_00917950->f278 = (P_00917950_278 *)((int)D_00917950 + 636);
}

/* @draft 0x0071B585 ff7 func_0071B585 */
void func_0071B585(void)
{
    int local_4i;

    for (local_4i = 13; local_4i >= 0; local_4i--) {
        func_0073BF7B(D_009179F0[local_4i], 15);
    }
}

/* WHAT IT DOES: Reads the best times out of the save data.
 * HOW: Each of the three courses has a time of four bytes and one byte more at D_00DB2134. The time also
 *      becomes the first of the list of five; the other four are cleared.
 * Entry: nothing
 * Exit: the times in the game are set */
/* @implements 0x0071B5BC ff7 func_0071B5BC */
void func_0071B5BC(void)
{
    int local_10i;
    int local_Cd;
    RaceTime local_8e;
    SavedTimes *local_4i;

    local_4i = (SavedTimes *)D_00DB2134;
    for (local_Cd = 0; local_Cd < 3; local_Cd++) {
        local_8e.part.b0 = local_4i->best[local_Cd][0];
        local_8e.part.b1 = local_4i->best[local_Cd][1];
        local_8e.part.b2 = local_4i->best[local_Cd][2];
        local_8e.part.b3 = local_4i->best[local_Cd][3];
        ((RaceTimes *)D_00917950)->best[local_Cd] = local_8e;
        ((RaceTimes *)D_00917950)->f20[local_Cd] = local_4i->f0C[local_Cd];
    }
    for (local_Cd = 0; local_Cd < 3; local_Cd++) {
        ((RaceTimes *)D_00917950)->list[local_Cd][0] = ((RaceTimes *)D_00917950)->best[local_Cd];
        for (local_10i = 1; local_10i < 5; local_10i++) {
            ((RaceTimes *)D_00917950)->list[local_Cd][local_10i].all = 0;
        }
    }
}

/* @draft 0x0071B6FC ff7 func_0071B6FC */
void func_0071B6FC(void)
{
    int local_Cb;
    u32 local_8;
    S_0071B6FC_m4 *local_4i;

    local_4i = (S_0071B6FC_m4 *)D_00DB2134;
    for (local_Cb = 0; local_Cb < 3; local_Cb++) {
        local_8 = *(int *)((char *)D_00917950 + local_Cb * 4 + 20);
        *(u8 *)((char *)local_4i + local_Cb * 4) = local_8 & 0xff;
        *(u8 *)((char *)local_4i + local_Cb * 4 + 1) = local_8 >> 8 & 0xff;
        *(u8 *)((char *)local_4i + local_Cb * 4 + 2) = local_8 >> 16 & 0xff;
        *(u8 *)((char *)local_4i + local_Cb * 4 + 3) = local_8 >> 24 & 0xff;
        *(u8 *)((char *)local_4i + local_Cb + 12) = *(u8 *)((char *)D_00917950 + local_Cb + 32);
    }
}

/* @draft 0x0071B7A3 ff7 func_0071B7A3 */
void func_0071B7A3(void)
{
    int local_4i;

    local_4i = D_00917950->f7E - 1;
    if (!*(int *)((char *)D_00917950 + local_4i * 4 + 20) || *(int *)((char *)D_00917950 + local_4i * 4 + 20) > D_00917950->f10) {
        *(int *)((char *)D_00917950 + local_4i * 4 + 20) = D_00917950->f10;
    }
    if (*(u8 *)((char *)D_00917950 + local_4i + 32) < D_00917950->f78) {
        *(u8 *)((char *)D_00917950 + local_4i + 32) = D_00917950->f78;
    }
}

/* WHAT IT DOES: Puts the time of this race into the list of its course.
 * HOW: Finds the first entry that is empty or slower, moves the ones after it down and writes the time
 *      there. A new first entry is also the best time.
 * Entry: nothing
 * Exit: returns the place in the list, 5 when the time is not in it */
/* @implements 0x0071B825 ff7 func_0071B825 */
int func_0071B825(void)
{
    int local_14i;
    int local_10d;
    RaceTime *local_Cf;
    RaceTime local_8f;
    RaceTime local_4i;

    local_Cf = ((RaceTimes *)D_00917950)->list[D_00917950->f7E - 1];
    local_4i = *(RaceTime *)&D_00917950->f10;
    for (local_14i = 0; local_14i < 5; local_14i++) {
        local_8f = local_Cf[local_14i];
        if (!local_8f.all || local_4i.all < local_8f.all) {
            break;
        }
    }
    if (local_14i < 5) {
        for (local_10d = 3; local_10d >= local_14i; local_10d--) {
            local_Cf[local_10d + 1] = local_Cf[local_10d];
        }
        local_Cf[local_14i] = local_4i;
        if (!local_14i) {
            ((RaceTimes *)D_00917950)->best[D_00917950->f7E - 1] = local_4i;
        }
    }
    return local_14i;
}

/* @draft 0x0071B8ED ff7 func_0071B8ED */
void func_0071B8ED(void)
{
    *(Block12 *)((char *)D_00917950 + 148) = *(Block12 *)((char *)D_00917950 + 364);
    D_00917950->fA0 = D_00917950->fEA;
    D_00917950->fA2 = D_00917950->fEC;
    D_00917950->fA4 = D_00917950->fEE;
}

/* @draft 0x0071B966 ff7 func_0071B966 */
void func_0071B966(void)
{
    *(Block12 *)((char *)D_00917950 + 364) = *(Block12 *)((char *)D_00917950 + 148);
    D_00917950->fEA = D_00917950->fA0;
    D_00917950->fEC = D_00917950->fA2;
    D_00917950->fEE = D_00917950->fA4;
}

/* @draft 0x0071B9DF ff7 func_0071B9DF */
void func_0071B9DF(void)
{
    S_0071B9DF_m4 *local_4i;

    local_4i = (S_0071B9DF_m4 *)((int)D_00917950->f13C->f1C + D_00917950->fEA * 12);
    D_00917950->f84 = local_4i->f00;
    D_00917950->f88 = local_4i->f04;
    D_00917950->f8C = local_4i->f08;
}

/* @draft 0x0071BA3F ff7 func_0071BA3F */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0071BA3F(void)
{
    int local_8a;
    int local_4i;

    local_8a = (int)((D_00917950->f1AC - D_00917950->f1B8) * 651.8986f);
    if (local_8a) {
        local_4i = abs(local_8a) >> 3;
        if (!local_4i) {
            local_4i = 1;
        }
        if (local_8a < 0) {
            local_4i = -local_4i;
        }
        D_00917950->f1B8 = (float)local_4i * 0.0015339808f + D_00917950->f1B8;
    }
    local_8a = (int)((D_00917950->f1A4 - D_00917950->f1B0) * 651.8986f);
    if (local_8a) {
        local_4i = abs(local_8a) >> 2;
        if (!local_4i) {
            local_4i = 1;
        }
        if (local_8a < 0) {
            local_4i = -local_4i;
        }
        D_00917950->f1B0 = (float)local_4i * 0.0015339808f + D_00917950->f1B0;
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0071BB31 ff7 func_0071BB31 */
void func_0071BB31(void)
{
    S_005F42BB_m4 *local_10i;
    S_005F42BB_m4 *local_Cd;
    S_005F42BB_m4 *local_8e;
    int *local_4i;

    local_4i = D_009179B0;
    func_0065E70A((int)local_4i);
    local_8e = (S_005F42BB_m4 *)D_009179B4[0].f0C;
    func_0065E70A((int)local_8e);
    local_Cd = D_009179D0;
    func_0065E70A((int)local_Cd);
    local_10i = D_009179E0;
    func_0065E70A((int)local_10i);
    D_009179B0 = 0;
}

/* @draft 0x0071BB97 ff7 func_0071BB97 */
void func_0071BB97(void)
{
    S_0071BB97_m10 *local_10i;
    int local_Cd;
    int *local_8e;
    int *local_4i;

    local_10i = (S_0071BB97_m10 *)(D_00917950->f7E * 16 + (int)D_009179A8);
    local_10i->f00 = 1;
    local_10i->f04 = D_009179AA;
    local_10i->f0C = D_00917950->f10;
    local_4i = D_009179B0;
    local_8e = local_10i->f08;
    local_Cd = 0x8000;
    while (local_Cd--) {
        *local_8e = *local_4i;
        local_8e++;
        local_4i++;
    }
}

/* @draft 0x0071BC21 ff7 func_0071BC21 */
void func_0071BC21(void)
{
    int local_8a;
    S_0071BC21_m4 *local_4i;

    if (!D_00917950->f7E) {
        return;
    }
    if (!D_00917950->f6E) {
        return;
    }
    local_8a = D_009179AA;
    if (local_8a >= 0x2220) {
        return;
    }
    local_4i = (S_0071BC21_m4 *)((int)D_009179B0 + local_8a * 15);
    D_009179AA = local_8a + 1;
    local_8a = (int)D_00917950->f16C;
    local_4i->f00 = local_8a >> 24 & 0xff;
    local_4i->f01 = local_8a >> 16 & 0xff;
    local_4i->f02 = local_8a >> 8 & 0xff;
    local_8a = (int)D_00917950->f170;
    local_4i->f03 = local_8a >> 24 & 0xff;
    local_4i->f04 = local_8a >> 16 & 0xff;
    local_4i->f05 = local_8a >> 8 & 0xff;
    local_8a = (int)D_00917950->f174;
    local_4i->f06 = local_8a >> 24 & 0xff;
    local_4i->f07 = local_8a >> 16 & 0xff;
    local_4i->f08 = local_8a >> 8 & 0xff;
    local_8a = (int)(D_00917950->f1B0 * 651.8986f);
    local_4i->f09 = local_8a >> 8 & 0xff;
    local_4i->f0A = local_8a & 0xff;
    local_8a = (int)(D_00917950->f1D0 * 651.8986f);
    local_4i->f0B = local_8a >> 8 & 0xff;
    local_4i->f0C = local_8a & 0xff;
    local_8a = (int)(D_00917950->f1B8 * 651.8986f);
    local_4i->f0D = local_8a >> 8 & 0xff;
    local_4i->f0E = local_8a & 0xff;
}

/* @draft 0x0071BE0C ff7 func_0071BE0C */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0071BE0C(void)
{
    S_0071BE0C_m64 *local_64j;
    S_0071BE0C_m60 *local_60h;
    S_0071BE0C_m5C *local_5Ch;
    S_0071BE0C_m58 *local_58c;
    int local_54d;
    int local_50b[16];
    S_0071BE0C_m10 *local_10a;
    int local_Ci;
    S_0071BE0C_m8 *local_8h;
    S_0071BE0C_m4 *local_4i;

    if (!D_00917950->f7E) {
        return;
    }
    local_10a = (S_0071BE0C_m10 *)(D_00917950->f7E * 16 + (int)D_009179A8);
    if (!local_10a->f00) {
        return;
    }
    local_4i = (S_0071BE0C_m4 *)func_00660AC0(0);
    local_Ci = local_10a->f02;
    if (D_00917950->f6E && local_Ci + 1 < local_10a->f04) {
        local_Ci++;
        local_10a->f02 = local_Ci;
    }
    if (local_Ci < 0) {
        return;
    }
    if (!D_009179E8) {
        return;
    }
    if (D_00917950->f270) {
        local_8h = (S_0071BE0C_m8 *)(local_10a->f08 + local_Ci * 15);
        local_4i->f10 = local_8h->f09 * 256 | local_8h->f0A;
        local_4i->f12 = 0;
        local_4i->f14 = local_8h->f0D * 256 | local_8h->f0E;
        func_0065F1CC((S_0065F1CC_8 *)((int)local_4i + 16), (s16 *)((int)local_4i + 64));
        func_0065F03D(-(s16)(local_8h->f0B * 256 | local_8h->f0C), (S_0065EE1B_8 *)((int)local_4i + 94));
        func_0065E8DC((s16 *)((int)local_4i + 64), (s16 *)((int)local_4i + 94), (int)local_4i + 64);
        local_Ci = local_8h->f00 << 24 | local_8h->f01 << 16 | local_8h->f02 * 256;
        local_4i->f52 = (local_Ci >> 12) - D_00917950->f84;
        local_Ci = local_8h->f03 << 24 | local_8h->f04 << 16 | local_8h->f05 * 256;
        local_4i->f56 = (local_Ci >> 12) - D_00917950->f88;
        local_Ci = local_8h->f06 << 24 | local_8h->f07 << 16 | local_8h->f08 * 256;
        local_4i->f5A = (local_Ci >> 12) - D_00917950->f8C;
        func_00660CBB((S_005D2B8F_C *)((int)local_4i + 64), (S_00660CBB_C *)(int)local_50b);
        local_54d = 3;
        if (D_009179E8 < 3) {
            local_Ci = D_009179E8 * 2 + (-2);
            local_58c = (S_0071BE0C_m58 *)(D_00DCC2F0 * 76 + (int)D_00DC9CF0);
            D_00DCC2F0++;
            memcpy((char *)local_58c, (char *)(int)local_50b, 64);
            local_58c->f40 = 0;
            local_58c->f42 = D_00917A48[local_Ci];
            local_58c->f44 = local_54d;
            local_58c->f48 = 0;
            local_5Ch = (S_0071BE0C_m5C *)(D_00DCC2F0 * 76 + (int)D_00DC9CF0);
            D_00DCC2F0++;
            local_5Ch->f40 = 2;
            local_5Ch->f42 = D_00917A4A[local_Ci];
            local_5Ch->f44 = local_54d;
            local_5Ch->f48 = 0;
        } else {
            local_60h = (S_0071BE0C_m60 *)(D_00DCC2F0 * 76 + (int)D_00DC9CF0);
            D_00DCC2F0++;
            memcpy((char *)local_60h, (char *)(int)local_50b, 64);
            local_60h->f40 = 0;
            local_60h->f42 = 280;
            local_60h->f44 = local_54d;
            local_60h->f48 = 0;
            local_64j = (S_0071BE0C_m64 *)(D_00DCC2F0 * 76 + (int)D_00DC9CF0);
            D_00DCC2F0++;
            local_64j->f40 = 2;
            local_64j->f42 = D_00917A50[D_00917950->f0C >> 1 & 3];
            local_64j->f44 = local_54d;
            local_64j->f48 = 0;
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0071C1D5 ff7 func_0071C1D5 */
void func_0071C1D5(int arg0, int arg1, s16 arg2)
{
    S_0071DADE_C *local_2Cl;
    s16 local_28e[2];
    s16 local_24a;
    int local_20m[8];

    D_00917950->f80 = 0;
    D_00917950->f10 = 0;
    D_00917950->f68 = 0;
    D_00917950->f6A = 0;
    D_00917950->f6C = 0;
    D_00917950->f70 = 0;
    D_00917950->f7A = 0;
    D_00917950->f7C = 0;
    D_00917950->f82 = 0;
    D_00917950->f64 = 0;
    if (D_00DC9C44 == 1) {
        D_00DC92B8 = 0;
        D_00DC92B4 = 0;
    }
    D_00917950->f7E = 0;
    D_00917950->fE8 = arg0;
    D_00917950->f13C = (P_00917950_13C *)((int)D_00917950->f258 + arg0 * 32);
    D_00917950->fEA = arg1;
    local_2Cl = (S_0071DADE_C *)((int)D_00917950->f23C + D_00917950->f13C->f08[arg1] * 884);
    D_00917988 = D_00917998;
    D_0091798C = D_0091799C;
    D_00917990 = D_009179A0;
    *(int *)&D_00917994 = D_009179A4;
    D_00DC9250 = 0.0f;
    D_00DC9254 = 3.1415927f;
    D_00DC9258 = 0.0f;
    func_0065F03D(-D_00917950->f13C->f18[arg1], (S_0065EE1B_8 *)(int)local_20m);
    local_28e[0] = local_2Cl->f0E + local_2Cl->f1E >> 1;
    local_28e[1] = local_2Cl->f22 + local_2Cl->f172 >> 1;
    local_24a = local_2Cl->f26 + local_2Cl->f36 >> 1;
    func_0065EB5B((S_0065EB5B_8 *)(int)local_20m, (S_0065EB5B_C *)(int)local_28e, (int)local_28e);
    D_00917950->f84 = D_00917950->f13C->f1C[arg1].f00;
    D_00917950->f88 = D_00917950->f13C->f1C[arg1].f04;
    D_00917950->f8C = D_00917950->f13C->f1C[arg1].f08;
    D_00917950->f16C = (float)(D_00917950->f84 + local_28e[0] << 12);
    D_00917950->f170 = (float)(D_00917950->f88 + local_28e[1] << 12);
    D_00917950->f174 = (float)(D_00917950->f8C + local_24a << 12);
    D_00917950->f178 = 0.0f;
    D_00917950->f17C = 0.0f;
    D_00917950->f180 = 0.0f;
    D_00917950->f1CC = 0;
    D_00917950->f1D0 = (float)D_00917950->f13C->f18[arg1] * 0.0015339808f;
    D_00917950->f1D4 = 0;
    D_00917950->f1B0 = 0.0f;
    D_00917950->f1A4 = 0.0f;
    D_00917950->f1B4 = 0;
    D_00917950->f1A8 = 0;
    D_00917950->f1B8 = 0.0f;
    D_00917950->f1AC = 0.0f;
    D_00917950->f154 = arg2;
    D_00917950->f15C = 0;
    local_28e[0] = (int)D_00917950->f16C >> 12;
    local_28e[1] = (int)D_00917950->f170 >> 12;
    local_24a = (int)D_00917950->f174 >> 12;
    D_00917950->fEE = func_0071DADE((S_0071DADE_8 *)(int)local_28e, local_2Cl, (S_0071D855_m4 *)func_00660AC0(0));
    func_0072066D();
    func_0072B530();
    func_0072B598();
    if (!D_00DC9C44) {
        func_0071C69D();
    }
    D_00917950->fF0 = 0;
    D_00917950->fF2 = 0;
    if (!D_00DC9C44) {
        D_00917950->f258->f42 = D_00917950->f20 < 70;
        D_00917950->f258->f82 = D_00917950->f21 < 70;
    }
    D_00DC92B0 = 0;
    D_00DC9230 = 0;
}

/* @draft 0x0071C69D ff7 func_0071C69D */
void func_0071C69D(void)
{
    D_009179AA = 0;
    D_009179AC = 0;
    D_009179B4[0].f06 = 0xffff;
    D_009179CA = 0xffff;
    D_009179DA = 0xffff;
    if (!D_009179B0) {
        D_009179B0 = (int *)func_0065E6F0(0x20000);
        D_009179B4[0].f0C = (int)func_0065E6F0(0x20000);
        D_009179D0 = func_0065E6F0(0x20000);
        D_009179E0 = func_0065E6F0(0x20000);
    }
}

/* WHAT IT DOES: Draws the pieces of the slope from the rider on.
 * HOW: Starts arg0 pieces behind him and draws up to arg1. A piece of kind 3 parts the way in two: the
 *      first way is drawn to its end and then the second.
 * Entry: arg0 = how many pieces behind the rider; arg1 = how many to draw
 * Exit: nothing */
/* @implements 0x0071C720 ff7 func_0071C720 */
void func_0071C720(s16 arg0, s16 arg1)
{
    s16 local_10i;
    s16 local_Cd;
    s16 local_8e;
    S_0071C720_m4 *local_4i;

    local_4i = (S_0071C720_m4 *)func_00660AC0(0);
    local_4i->f28 = 0;
    local_4i->f00 = D_00917950->f80 & D_00DC98CC;
    local_4i->f2E = arg1;
    local_4i->f32 = D_00917950->fE8;
    local_4i->f34 = D_00917950->fEA;
    local_4i->f18 = D_00917950->f84;
    local_4i->f1C = D_00917950->f88;
    local_4i->f20 = D_00917950->f8C;
    local_4i->f36 = 0;
    local_8e = D_00917950->fEA - arg0;
    local_10i = D_00917950->fE8;
    if (local_8e < 0) {
        local_Cd = D_00917950->f13C->f03;
        if (local_Cd == 255) {
            local_8e = 0;
        } else {
            local_8e = *(s16 *)((char *)D_00917950->f258 + local_Cd * 32) + local_8e;
            if (local_8e < 0) {
                local_8e = 0;
            }
            local_10i = local_Cd;
        }
    }
    local_4i->f26 = local_10i;
    local_4i->f24 = local_8e;
    local_4i->f38 = (S_0071C720_m4_38 *)((int)D_00917950->f258 + local_10i * 32);
    local_4i->f40 = (S_0071CB4C_8_40 *)((int)local_4i->f38->f1C + local_4i->f24 * 12);
    func_0071CB4C(local_4i);
    if (!D_00917950->f270) {
        goto L_0071CB2C;
    }
    func_0071CE07(local_4i);
    func_0071D1CC(local_4i);
    func_0071D425(local_4i);
    for (;;) {
        local_4i->f03 = 0;
        while (local_4i->f2E-- > 0) {
            if (local_4i->f3C->f00 == 3) {
                local_4i->f26 = local_4i->f38->f04;
                local_4i->f28 = local_4i->f38->f05;
                local_4i->f38 = (S_0071C720_m4_38 *)((int)D_00917950->f258 + local_4i->f26 * 32);
                local_4i->f24 = 0;
                local_4i->f40 = local_4i->f38->f1C;
                local_4i->f2E--;
                local_4i->f30 = local_4i->f2E;
                local_4i->f02 = 1;
            } else {
                local_4i->f24++;
                if (local_4i->f24 >= local_4i->f38->f00) {
                    break;
                }
                local_4i->f40++;
                local_4i->f02 = 0;
            }
            func_0071CB4C(local_4i);
            if (local_4i->f02) {
                func_0071CCDC(local_4i, (int)local_4i + 0x41c, (int *)((int)local_4i + 0x5b0));
            } else {
                func_0071CCDC(local_4i, (int)local_4i + 908, (int *)((int)local_4i + 0x594));
            }
            func_0071D1CC(local_4i);
            func_0071D425(local_4i);
        }
        if (local_4i->f28) {
            local_4i->f26 = local_4i->f28;
            local_4i->f28 = 0;
            local_4i->f38 = (S_0071C720_m4_38 *)((int)D_00917950->f258 + local_4i->f26 * 32);
            local_4i->f24 = 0;
            local_4i->f40 = local_4i->f38->f1C;
            local_4i->f2E = local_4i->f30;
            func_0071CB4C(local_4i);
            if (!func_0071CCDC(local_4i, (int)local_4i + 0x47c, (int *)((int)local_4i + 0x5c8))) {
                func_0071D1CC(local_4i);
                func_0071D425(local_4i);
                continue;
            }
        }
        break;
    }
    ((Object *)D_00917950->f274)->func_0072B352();
    func_0071D49D(local_4i);
L_0071CB2C:
    func_0071D796(local_4i);
    func_0072B586(local_4i);
}

/* WHAT IT DOES: Sets the matrix for one piece of the slope.
 * HOW: The turn comes from the angle of the piece (4096 steps to a turn), the place from the piece less f18
 *      to f20.
 * Entry: arg0 = the work area
 * Exit: the matrix is handed to the drawer and f3C points at the shape of the piece */
/* @implements 0x0071CB4C ff7 func_0071CB4C */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0071CB4C(S_0071C720_m4 *arg0)
{
    S_0071CB4C_m10 *local_10i;
    float local_Cd;
    float local_8e;
    float local_4i;

    local_4i = -((float)arg0->f38->f18[arg0->f24] * 0.0015339808f);
    local_10i = (S_0071CB4C_m10 *)((int)arg0 + 108);
    local_Cd = sinf(local_4i);
    local_8e = cosf(local_4i);
    local_10i->f00 = *(int *)&local_8e;
    local_10i->f04 = 0;
    local_10i->f08 = *(int *)&local_Cd;
    local_10i->f0C = 0;
    local_10i->f10 = 0;
    local_10i->f14 = 0x3f800000;
    local_10i->f18 = 0;
    local_10i->f1C = 0;
    local_10i->f20 = -local_Cd;
    local_10i->f24 = 0;
    local_10i->f28 = *(int *)&local_8e;
    local_10i->f2C = 0;
    local_10i->f30 = 0;
    local_10i->f34 = 0;
    local_10i->f38 = 0;
    local_10i->f3C = 0x3f800000;
    arg0->f9C = (float)(arg0->f40->f00 - arg0->f18);
    arg0->fA0 = (float)(arg0->f40->f04 - arg0->f1C);
    arg0->fA4 = (float)(arg0->f40->f08 - arg0->f20);
    ((Object *)D_00917950->f274)->func_00729639((int)arg0 + 108);
    arg0->f3C = (S_0071CCDC_8_3C *)((int)D_00917950->f23C + arg0->f38->f08[arg0->f24] * 884);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0071CCDC ff7 func_0071CCDC */
int func_0071CCDC(S_0071C720_m4 *arg0, int arg1, int *arg2)
{
    S_0071CCDC_m14 *local_14i;
    int local_10d;
    float local_Cf;
    float local_8f;
    float local_4i;

    for (local_10d = 0; local_10d < 7; local_10d++) {
        *(Block16 *)((char *)arg0 + local_10d * 16 + 236) = *(Block16 *)((char *)arg1 + local_10d * 16);
        *(int *)((char *)arg0 + local_10d * 4 + 0x4ec) = arg2[local_10d];
    }
    for (local_10d = 7; local_10d < 49; local_10d++) {
        local_14i = (S_0071CCDC_m14 *)((int)arg0->f3C + local_10d * 8 + 8);
        local_Cf = (float)local_14i->f00;
        local_8f = (float)local_14i->f02;
        local_4i = (float)local_14i->f04;
        ((Object *)D_00917950->f274)->func_00729724((int)&local_Cf, (int)arg0 + local_10d * 16 + 236);
        *(int *)((char *)arg0 + local_10d * 4 + 0x4ec) = *(int *)((char *)arg0->f3C + local_10d * 4 + 400);
    }
    if (arg0->f3C->f00 == 3) {
        func_0071CFDE(arg0);
    }
    return 0;
}

/* @draft 0x0071CE07 ff7 func_0071CE07 */
void func_0071CE07(S_0071C720_m4 *arg0)
{
    S_0071CE07_m28 *local_28k;
    S_0071CE07_m24 *local_24i;
    int *local_20f;
    int *local_1Cg;
    int local_18e;
    int local_14c;
    float local_10a;
    float local_Ci;
    float local_8h;
    int local_4i;

    for (local_4i = 0; local_4i < 49; local_4i++) {
        local_28k = (S_0071CE07_m28 *)((int)arg0->f3C + local_4i * 8 + 8);
        local_10a = (float)local_28k->f00;
        local_Ci = (float)local_28k->f02;
        local_8h = (float)local_28k->f04;
        ((Object *)D_00917950->f274)->func_00729724((int)&local_10a, (int)arg0 + local_4i * 16 + 236);
    }
    local_18e = arg0->f24 - 1;
    if (local_18e < 0) {
        local_14c = arg0->f38->f03;
        if (local_14c == 255) {
            local_20f = (int *)((int)arg0->f3C + 400);
        } else {
            local_24i = (S_0071CE07_m24 *)((int)D_00917950->f258 + local_14c * 32);
            local_18e = local_24i->f00 - 1;
            local_20f = (int *)((int)D_00917950->f23C + local_24i->f08[local_18e] * 884 + 568);
        }
    } else {
        local_20f = (int *)((int)D_00917950->f23C + arg0->f38->f08[local_18e] * 884 + 568);
    }
    local_1Cg = (int *)((int)arg0 + 0x4ec);
    for (local_4i = 0; local_4i < 7; local_4i++) {
        *local_1Cg = *local_20f;
        local_1Cg++;
        local_20f++;
    }
    for (local_20f = (int *)((int)arg0->f3C + 428); local_4i < 49; local_4i++) {
        *local_1Cg = *local_20f;
        local_1Cg++;
        local_20f++;
    }
    if (arg0->f3C->f00 == 3) {
        func_0071CFDE(arg0);
    }
}

/* @draft 0x0071CFDE ff7 func_0071CFDE */
void func_0071CFDE(S_0071C720_m4 *arg0)
{
    S_0071CFDE_m20 *local_20h;
    S_0071CFDE_m1C *local_1Ci;
    S_0071CFDE_m18 *local_18d;
    u8 local_14c[4];
    u8 local_10a[8];
    int local_8g;
    int local_4i;

    local_4i = 0;
    for (local_8g = 42; local_8g < 48; local_4i += 2, local_8g++) {
        *(Block16 *)((char *)arg0 + local_4i * 16 + 0x41c) = *(Block16 *)((char *)arg0 + local_8g * 16 + 236);
        local_20h = (S_0071CFDE_m20 *)((int)arg0 + (local_4i + 1) * 16 + 0x41c);
        local_1Ci = (S_0071CFDE_m1C *)((int)arg0 + (local_8g + 1) * 16 + 236);
        local_18d = (S_0071CFDE_m18 *)((int)arg0 + local_8g * 16 + 236);
        local_20h->f00 = (local_18d->f00 + local_1Ci->f00) * 0.5f;
        local_20h->f04 = (local_18d->f04 + local_1Ci->f04) * 0.5f;
        local_20h->f08 = (local_18d->f08 + local_1Ci->f08) * 0.5f;
        local_20h->f0C = (local_18d->f0C + local_1Ci->f0C) * 0.5f;
        *(int *)((char *)local_10a + 4) = *(int *)((char *)arg0 + local_8g * 4 + 0x4ec);
        *(int *)local_10a = *(int *)((char *)arg0 + local_8g * 4 + 0x4f0);
        *(int *)((char *)arg0 + local_4i * 4 + 0x5b0) = *(int *)((char *)local_10a + 4);
        local_14c[0] = local_10a[4] + local_10a[0] >> 1;
        local_14c[1] = local_10a[5] + local_10a[1] >> 1;
        local_14c[2] = local_10a[6] + local_10a[2] >> 1;
        local_14c[3] = local_10a[7];
        *(int *)((char *)arg0 + local_4i * 4 + 0x5b4) = *(int *)local_14c;
    }
    *(Block16 *)((char *)arg0 + local_4i * 16 + 0x41c) = *(Block16 *)((char *)arg0 + local_8g * 16 + 236);
    *(int *)((char *)arg0 + local_4i * 4 + 0x5b0) = *(int *)((char *)arg0 + local_8g * 4 + 0x4ec);
}

/* WHAT IT DOES: Draws the faces of one piece of the slope.
 * HOW: With f00 at 0 it draws all 72 faces with the colour of each corner; otherwise it draws the 6 by 6
 *      squares in two flat colours in turn.
 * Entry: arg0 = the work area, with the corners already worked out
 * Exit: nothing */
/* @implements 0x0071D1CC ff7 func_0071D1CC */
void func_0071D1CC(S_0071C720_m4 *arg0)
{
    int local_7Cj;
    int local_78g;
    int local_74h;
    int local_70e;
    int local_6Ci;
    int local_68;
    int local_64d;
    int local_60d;
    int local_5Cd;
    u32 local_58b;
    int local_54o;
    int *local_50p;
    int local_4Cc;
    int local_48m;
    int local_44n;
    int local_40l[12];
    int local_10m;
    int local_Cl[3];

    if (!arg0->f00) {
        local_50p = (int *)((int)arg0->f3C + 596);
        for (local_10m = 0; local_10m < 72; local_10m++) {
            local_58b = *local_50p;
            local_50p++;
            local_4Cc = local_58b & 0xff;
            local_44n = local_58b >> 8 & 0xff;
            local_48m = local_58b >> 16 & 0xff;
            for (local_54o = 0; local_54o < 3; local_54o++) {
                *(Block16 *)((char *)local_40l + local_54o * 16) = *(Block16 *)((char *)arg0 + *(int *)((char *)&local_4Cc + local_54o * 4) * 16 + 236);
                local_Cl[local_54o] = SwapColour(*(int *)((char *)arg0 + *(int *)((char *)&local_4Cc + local_54o * 4) * 4 + 0x4ec));
            }
            ((Object *)D_00917950->f274)->func_0072AA4D((S_007297BB_8 *)(int)local_40l, (int *)(int)local_Cl);
        }
    } else {
        local_74h = 0;
        local_60d = D_00917A58[arg0->f26].f00;
        local_5Cd = D_00917A58[arg0->f26].f04;
        for (local_78g = 0; local_78g < 42; local_78g++) {
            local_74h++;
            if (local_74h >= 7) {
                local_74h = 0;
                continue;
            }
            local_70e = local_78g;
            local_6Ci = local_78g + 1;
            local_68 = local_78g + 7;
            local_64d = local_78g + 8;
            local_7Cj = SwapColour(*(int *)((char *)&local_60d + (local_78g & 1) * 4));
            ((Object *)D_00917950->f274)->func_0072AEEA((S_0072AEEA_8 *)((int)arg0 + local_70e * 16 + 236), (S_0072AEEA_C *)((int)arg0 + local_6Ci * 16 + 236), (S_0072AEEA_10 *)((int)arg0 + local_68 * 16 + 236), (S_0072AEEA_14 *)((int)arg0 + local_64d * 16 + 236), local_7Cj);
        }
    }
}

/* @draft 0x0071D425 ff7 func_0071D425 */
void func_0071D425(S_0071C720_m4 *arg0)
{
    S_0071D425_m4 *local_4i;

    if (arg0->f36 >= 20) {
    } else {
        local_4i = (S_0071D425_m4 *)(arg0->f36 * 76 + (int)D_00DC92D8);
        local_4i->f00 = arg0->f26;
        local_4i->f02 = arg0->f24;
        local_4i->f08 = arg0->f3C;
        *(Block64 *)((char *)local_4i + 12) = *(Block64 *)((char *)arg0 + 108);
        arg0->f36++;
    }
}

/* WHAT IT DOES: Puts the things that stand on the slope into the list of things to draw.
 * HOW: For each piece kept in D_00DC92D8 a word names up to four things, one in each byte. When the word is
 *      0, thing 231 or 175 is put at each of six corners.
 * Entry: arg0 = the work area
 * Exit: entries are added to D_00DC9CF0 */
/* @implements 0x0071D49D ff7 func_0071D49D */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0071D49D(S_0071C720_m4 *arg0)
{
    S_0071D49D_m48 *local_48i;
    S_0071D49D_m44 *local_44j;
    S_0071D49D_m40 *local_40h;
    float local_3Cl;
    float local_38e;
    float local_34g;
    float local_30d;
    float local_2Ch;
    float local_28e;
    int local_24b;
    float local_20c;
    float local_1Cc;
    float local_18a;
    S_0071D49D_m14 *local_14n;
    S_0071D49D_m10 *local_10o;
    u32 local_Ck;
    int local_8i;
    S_0071D49D_m4 *local_4i;

    if (!D_00917950->f270) {
        return;
    }
    local_8i = arg0->f36;
    for (local_4i = (S_0071D49D_m4 *)D_00DC92D8; local_8i--; *(int *)&local_4i += 76) {
        memcpy((char *)((int)arg0 + 108), (char *)((int)local_4i + 12), 64);
        local_Ck = *(int *)((char *)*(int *)((char *)D_00917950->f258 + local_4i->f00 * 32 + 20) + local_4i->f02 * 4);
        if (local_Ck) {
            local_10o = (S_0071D49D_m10 *)(D_00DCC2F0 * 76 + (int)D_00DC9CF0);
            D_00DCC2F0++;
            memcpy((char *)local_10o, (char *)((int)arg0 + 108), 64);
            local_10o->f40 = 0;
            local_10o->f42 = local_Ck & 0xff;
            local_10o->f44 = 0;
            local_10o->f48 = 0;
            for (local_Ck >>= 8; local_Ck; local_Ck >>= 8) {
                local_14n = (S_0071D49D_m14 *)(D_00DCC2F0 * 76 + (int)D_00DC9CF0);
                D_00DCC2F0++;
                local_14n->f40 = 2;
                local_14n->f42 = local_Ck & 0xff;
                local_14n->f44 = 0;
                local_14n->f48 = 0;
            }
        } else {
            local_20c = arg0->f9C;
            local_1Cc = arg0->fA0;
            local_18a = arg0->fA4;
            for (local_24b = 0; local_24b < 6; local_24b++) {
                local_40h = (S_0071D49D_m40 *)&((CoursePiece *)local_4i->f08)->corner[D_00917A90[local_24b]];
                local_30d = (float)local_40h->f00;
                local_2Ch = (float)local_40h->f02;
                local_28e = (float)local_40h->f04;
                func_0066C846((int)arg0 + 108, (int)&local_30d, (int)&local_3Cl);
                arg0->f9C = local_3Cl + local_20c;
                arg0->fA0 = local_38e + local_1Cc;
                arg0->fA4 = local_34g + local_18a;
                if (D_00DC9C44 == 1) {
                    local_44j = (S_0071D49D_m44 *)(D_00DCC2F0 * 76 + (int)D_00DC9CF0);
                    D_00DCC2F0++;
                    memcpy((char *)local_44j, (char *)((int)arg0 + 108), 64);
                    local_44j->f40 = 0;
                    local_44j->f42 = 231;
                    local_44j->f44 = 2;
                    local_44j->f48 = 0;
                } else {
                    local_48i = (S_0071D49D_m48 *)(D_00DCC2F0 * 76 + (int)D_00DC9CF0);
                    D_00DCC2F0++;
                    memcpy((char *)local_48i, (char *)((int)arg0 + 108), 64);
                    local_48i->f40 = 0;
                    local_48i->f42 = 175;
                    local_48i->f44 = 2;
                    local_48i->f48 = 0;
                }
            }
        }
    }
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0071D796 ff7 func_0071D796 */
void func_0071D796(S_0071C720_m4 *arg0)
{
    s16 local_8a;
    S_0071D796_m4 *local_4i;

    local_8a = arg0->f36;
    for (local_4i = (S_0071D796_m4 *)D_00DC92D8; local_8a--; local_4i += 19) {
        func_0072B5A3(D_00917950->f260[local_4i->f00] + local_4i->f02);
    }
}

/* @draft 0x0071D7FB ff7 func_0071D7FB */
void func_0071D7FB(S_00660BA1_C *arg0, S_00660BA1_C *arg1)
{
    int local_20e[4];
    int local_10m[4];

    func_00660C64((S_00660C64_8 *)(int)local_10m, arg0);
    func_00660C64((S_00660C64_8 *)(int)local_20e, arg1);
    func_0071D855((S_0071D855_8 *)(int)local_10m, (S_0071D855_C *)(int)local_20e);
    func_00660BA1((P_00A21A58 *)(int)local_10m, arg0);
    func_00660BA1((P_00A21A58 *)(int)local_20e, arg1);
}

/* WHAT IT DOES: Moves the rider from one point to another and finds the face he ends on.
 * HOW: Finds the row and the column of the piece from its corners. D_00917AA0 gives a number for them and
 *      D_00917AE0 the function for that number. When its answer is not 0 the old place becomes the new one and
 *      func_0071E4AC takes over, at most three times.
 * Entry: arg0 = the old place; arg1 = the new place
 * Exit: when he stayed on the slope, fF6 and fFA of the game hold his place inside the piece */
/* @implements 0x0071D855 ff7 func_0071D855 */
void func_0071D855(S_0071D855_8 *arg0, S_0071D855_C *arg1)
{
    S_0071D855_m14 *local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    S_0071D855_m4 *local_4i;

    local_4i = (S_0071D855_m4 *)func_00660AC0(0);
    local_4i->f08 = 0;
    local_4i->f00 = D_00917950->fE8;
    local_4i->f02 = D_00917950->fEA;
    local_4i->f10 = D_00917950->f13C;
    local_4i->f40 = arg0->f00 >> 12;
    local_4i->f48 = arg0->f08 >> 12;
    local_4i->f50 = arg1->f00 >> 12;
    local_4i->f58 = arg1->f08 >> 12;
    func_0071DA30(local_4i, local_4i->f02);
    local_8f = local_4i->f32;
    local_14i = (S_0071D855_m14 *)((int)local_4i->f3C + 8);
    for (local_Cf = 0; local_Cf < 3; local_Cf++) {
        if (local_8f < *(s16 *)((char *)local_14i + local_Cf * 8 + 6)) {
            break;
        }
    }
    local_8f = local_4i->f36;
    for (local_10d = 0; local_10d < 3; local_10d++) {
        if (local_8f > *(s16 *)((char *)local_14i + local_10d * 8 + 30)) {
            break;
        }
    }
    local_8f = ((u8 *)D_00917AA0)[local_10d * 4 + local_Cf + local_4i->f3C->f00 * 16];
    local_4i->f06 = ((int (*)(int))D_00917AE0[local_8f])((int)local_4i);
    if (local_4i->f06 && (++local_4i->f08) < 4) {
        *(Block16 *)arg0 = *(Block16 *)arg1;
        func_0071E4AC(local_4i, (int)arg0, (int)arg1);
    } else {
        D_00917950->fF6 = local_4i->f32;
        D_00917950->fFA = local_4i->f36;
    }
}

/* @draft 0x0071DA30 ff7 func_0071DA30 */
void func_0071DA30(S_0071D855_m4 *arg0, s16 arg1)
{
    S_0071DA30_m4 *local_4i;

    arg0->f3C = (S_0071DADE_C *)((int)D_00917950->f23C + arg0->f10->f08[arg1] * 884);
    func_0065F03D(-arg0->f10->f18[arg1], (S_0065EE1B_8 *)((int)arg0 + 20));
    local_4i = (S_0071DA30_m4 *)((int)arg0->f10->f1C + arg1 * 12);
    arg0->f32 = arg0->f40 - local_4i->f00;
    arg0->f36 = arg0->f48 - local_4i->f08;
    func_0065EB5B((S_0065EB5B_8 *)((int)arg0 + 20), (S_0065EB5B_C *)((int)arg0 + 50), (int)arg0 + 50);
}

/* WHAT IT DOES: Finds the face of a piece that a point is on.
 * HOW: Goes over the 72 faces from the last to the first. A face with a corner further away than f3E is
 *      left out; then the point must be on the same side of all three edges.
 * Entry: arg0 = the point; arg1 = the piece; arg2 = the work area
 * Exit: returns the number of the face, or -1; f60 of the work area holds its corners */
/* @implements 0x0071DADE ff7 func_0071DADE */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0071DADE(S_0071DADE_8 *arg0, S_0071DADE_C *arg1, S_0071D855_m4 *arg2)
{
    int local_94h;
    int local_90h;
    int local_8Cl;
    s16 local_88i;
    s16 local_84f;
    S_0071DADE_m80 *local_80g;
    S_0071DADE_m7C *local_7Ck;
    s16 local_78g;
    S_0071DADE_m74 *local_74h;
    s16 local_70e;
    int local_6Ch;
    int local_68f;
    int local_64f;
    s16 local_60c;
    s16 local_5Cf;
    S_0071DADE_m58 *local_58c;
    S_0071DADE_m54 *local_54d;
    s16 local_50d;
    S_0071DADE_m4C *local_4Cd;
    s16 local_48a;
    int local_44b;
    int local_40c;
    int local_3Cf;
    s16 local_38;
    s16 local_34p;
    S_0071DADE_m30 *local_30a;
    S_0071DADE_m2C *local_2Cd;
    s16 local_28n;
    S_0071DADE_m24 *local_24n;
    s16 local_20n;
    int local_1C;
    S_0071DADE_m18 *local_18o;
    int local_14;
    int local_10l;
    int local_Cl;
    int local_8i;
    int local_4i;

    local_Cl = *(u16 *)arg0 << 16 | *(u16 *)((char *)arg0 + 4);
    local_4i = arg1->f3E;
    local_1C = 72;
    while (local_1C--) {
        if (abs(*(s16 *)((char *)arg1 + *(u8 *)((char *)arg1 + local_1C * 4 + 596) * 8 + 8) - arg0->f00) > local_4i) {
            continue;
        }
        if (abs(*(s16 *)((char *)arg1 + *(u8 *)((char *)arg1 + local_1C * 4 + 596) * 8 + 12) - arg0->f04) > local_4i) {
            continue;
        }
        if (abs(*(s16 *)((char *)arg1 + *(u8 *)((char *)arg1 + local_1C * 4 + 597) * 8 + 8) - arg0->f00) > local_4i) {
            continue;
        }
        if (abs(*(s16 *)((char *)arg1 + *(u8 *)((char *)arg1 + local_1C * 4 + 597) * 8 + 12) - arg0->f04) > local_4i) {
            continue;
        }
        if (abs(*(s16 *)((char *)arg1 + *(u8 *)((char *)arg1 + local_1C * 4 + 598) * 8 + 8) - arg0->f00) > local_4i) {
            continue;
        }
        if (abs(*(s16 *)((char *)arg1 + *(u8 *)((char *)arg1 + local_1C * 4 + 598) * 8 + 12) - arg0->f04) > local_4i) {
            continue;
        }
        arg2->f60 = *(int *)((char *)arg1 + local_1C * 4 + 596);
        local_18o = (S_0071DADE_m18 *)(*(u8 *)((char *)arg2 + 96) * 8 + (int)arg1 + 8);
        local_8i = local_18o->f00 << 16 | local_18o->f04;
        local_18o = (S_0071DADE_m18 *)(*(u8 *)((char *)arg2 + 98) * 8 + (int)arg1 + 8);
        local_14 = local_18o->f00 << 16 | local_18o->f04;
        local_44b = local_8i;
        local_40c = local_14;
        local_3Cf = local_Cl;
        local_24n = (S_0071DADE_m24 *)(int)&local_3Cf;
        local_2Cd = (S_0071DADE_m2C *)(int)&local_40c;
        local_30a = (S_0071DADE_m30 *)(int)&local_44b;
        local_20n = local_2Cd->f00 - local_24n->f00;
        local_34p = local_2Cd->f02 - local_24n->f02;
        local_28n = local_30a->f00 - local_24n->f00;
        local_38 = local_30a->f02 - local_24n->f02;
        arg2->f0C = local_20n * local_38 - local_28n * local_34p;
        if (arg2->f0C < 0) {
            continue;
        }
        local_18o = (S_0071DADE_m18 *)(*(u8 *)((char *)arg2 + 97) * 8 + (int)arg1 + 8);
        local_10l = local_18o->f00 << 16 | local_18o->f04;
        local_6Ch = local_10l;
        local_68f = local_8i;
        local_64f = local_Cl;
        local_4Cd = (S_0071DADE_m4C *)(int)&local_64f;
        local_54d = (S_0071DADE_m54 *)(int)&local_68f;
        local_58c = (S_0071DADE_m58 *)(int)&local_6Ch;
        local_48a = local_54d->f00 - local_4Cd->f00;
        local_5Cf = local_54d->f02 - local_4Cd->f02;
        local_50d = local_58c->f00 - local_4Cd->f00;
        local_60c = local_58c->f02 - local_4Cd->f02;
        arg2->f0C = local_48a * local_60c - local_50d * local_5Cf;
        if (arg2->f0C < 0) {
            continue;
        }
        local_94h = local_14;
        local_90h = local_10l;
        local_8Cl = local_Cl;
        local_74h = (S_0071DADE_m74 *)(int)&local_8Cl;
        local_7Ck = (S_0071DADE_m7C *)(int)&local_90h;
        local_80g = (S_0071DADE_m80 *)(int)&local_94h;
        local_70e = local_7Ck->f00 - local_74h->f00;
        local_84f = local_7Ck->f02 - local_74h->f02;
        local_78g = local_80g->f00 - local_74h->f00;
        local_88i = local_80g->f02 - local_74h->f02;
        arg2->f0C = local_70e * local_88i - local_78g * local_84f;
        if (arg2->f0C < 0) {
            continue;
        }
        break;
    }
    return local_1C;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0071DEBD ff7 func_0071DEBD */
int func_0071DEBD(S_0071D855_m4 *arg0)
{
    arg0->f04 = func_0071DADE((S_0071DADE_8 *)((int)arg0 + 50), arg0->f3C, arg0);
    if (arg0->f04 < 0) {
        return 1;
    }
    D_00917950->fEE = arg0->f04;
    D_00917950->f13A = *(u8 *)((char *)arg0 + 99);
    return 0;
}

/* @draft 0x0071DF1D ff7 func_0071DF1D */
int func_0071DF1D(S_0071D855_m4 *arg0)
{
    arg0->f02++;
    if (arg0->f02 >= arg0->f10->f00) {
        if (!D_00DC9C44) {
            return 2;
        }
        D_00DC92B4 = 1;
        return 0;
    }
    func_0071DA30(arg0, arg0->f02);
    if (arg0->f36 > 0) {
        arg0->f36 = 0;
    }
    arg0->f04 = func_0071DADE((S_0071DADE_8 *)((int)arg0 + 50), arg0->f3C, arg0);
    if (arg0->f04 < 0) {
        return 1;
    }
    D_00917950->fEA = arg0->f02;
    D_00917950->fEE = arg0->f04;
    D_00917950->f13A = *(u8 *)((char *)arg0 + 99);
    return 0;
}

/* @draft 0x0071E003 ff7 func_0071E003 */
int func_0071E003(S_0071D855_m4 *arg0)
{
    arg0->f02--;
    if (arg0->f02 < 0) {
        if (arg0->f10->f03 == 255) {
            return 1;
        }
        arg0->f00 = arg0->f10->f03;
        arg0->f10 = (P_00917950_13C *)((int)D_00917950->f258 + arg0->f00 * 32);
        arg0->f02 = arg0->f10->f00 - 1;
        func_0071DA30(arg0, arg0->f02);
        arg0->f04 = func_0071DADE((S_0071DADE_8 *)((int)arg0 + 50), arg0->f3C, arg0);
        if (arg0->f04 < 0) {
            return 1;
        }
        D_00917950->fE8 = arg0->f00;
        D_00917950->f13C = arg0->f10;
    } else {
        func_0071DA30(arg0, arg0->f02);
        arg0->f04 = func_0071DADE((S_0071DADE_8 *)((int)arg0 + 50), arg0->f3C, arg0);
        if (arg0->f04 < 0) {
            return 1;
        }
    }
    D_00917950->fEA = arg0->f02;
    D_00917950->fEE = arg0->f04;
    D_00917950->f13A = *(u8 *)((char *)arg0 + 99);
    return 0;
}

/* @draft 0x0071E17B ff7 func_0071E17B */
int func_0071E17B(S_0071D855_m4 *arg0)
{
    arg0->f04 = func_0071DADE((S_0071DADE_8 *)((int)arg0 + 50), arg0->f3C, arg0);
    if (arg0->f04 < 0) {
        return func_0071DF1D(arg0);
    }
    D_00917950->fEE = arg0->f04;
    D_00917950->f13A = *(u8 *)((char *)arg0 + 99);
    return 0;
}

/* @draft 0x0071E1E2 ff7 func_0071E1E2 */
int func_0071E1E2(S_0071D855_m4 *arg0)
{
    if (!D_00DC9C44 && *(s8 *)((char *)D_00917950->f258 + arg0->f10->f04 * 32 + 2)) {
        return 3;
    }
    arg0->f00 = arg0->f10->f04;
    return func_0071E235(arg0);
}

/* @draft 0x0071E235 ff7 func_0071E235 */
int func_0071E235(S_0071D855_m4 *arg0)
{
    arg0->f10 = (P_00917950_13C *)((int)D_00917950->f258 + arg0->f00 * 32);
    arg0->f02 = 0;
    func_0071DA30(arg0, arg0->f02);
    arg0->f04 = func_0071DADE((S_0071DADE_8 *)((int)arg0 + 50), arg0->f3C, arg0);
    if (arg0->f04 < 0) {
        return 1;
    }
    D_00917950->fE8 = arg0->f00;
    D_00917950->fEA = arg0->f02;
    D_00917950->fEE = arg0->f04;
    D_00917950->f13C = arg0->f10;
    D_00917950->f13A = *(u8 *)((char *)arg0 + 99);
    return 0;
}

/* @draft 0x0071E308 ff7 func_0071E308 */
int func_0071E308(S_0071D855_m4 *arg0)
{
    if (!D_00DC9C44 && *(s8 *)((char *)D_00917950->f258 + arg0->f10->f05 * 32 + 2)) {
        return 4;
    }
    arg0->f00 = arg0->f10->f05;
    return func_0071E235(arg0);
}

/* @draft 0x0071E35B ff7 func_0071E35B */
int func_0071E35B(S_0071D855_m4 *arg0)
{
    arg0->f04 = func_0071DADE((S_0071DADE_8 *)((int)arg0 + 50), arg0->f3C, arg0);
    if (arg0->f04 < 0) {
        if (!D_00DC9C44 && *(s8 *)((char *)D_00917950->f258 + arg0->f10->f04 * 32 + 2)) {
            return 3;
        }
        arg0->f00 = arg0->f10->f04;
        return func_0071E235(arg0);
    }
    D_00917950->fEE = arg0->f04;
    D_00917950->f13A = *(u8 *)((char *)arg0 + 99);
    return 0;
}

/* @draft 0x0071E403 ff7 func_0071E403 */
int func_0071E403(S_0071D855_m4 *arg0)
{
    arg0->f04 = func_0071DADE((S_0071DADE_8 *)((int)arg0 + 50), arg0->f3C, arg0);
    if (arg0->f04 < 0) {
        if (*(s8 *)((char *)D_00917950->f258 + arg0->f10->f05 * 32 + 2)) {
            return 4;
        }
        arg0->f00 = arg0->f10->f05;
        return func_0071E235(arg0);
    }
    D_00917950->fEE = arg0->f04;
    D_00917950->f13A = *(u8 *)((char *)arg0 + 99);
    return 0;
}

/* @draft 0x0071E4A2 ff7 func_0071E4A2 */
int func_0071E4A2(void)
{
    return 1;
}

/* @draft 0x0071E4AC ff7 func_0071E4AC */
void func_0071E4AC(S_0071D855_m4 *arg0, int arg1, int arg2)
{
    int local_4i;

    if ((D_00917950->f154 & 0xff) == 2) {
        D_00917950->f178 = 0.0f;
        D_00917950->f180 = 0.0f;
    } else if (D_00917950->f15C < 128) {
        D_00917950->f178 = 0.0f;
        D_00917950->f180 = 0.0f;
    } else {
        local_4i = func_0071E560(arg0);
        if (local_4i > 0x800) {
            local_4i = 0x1000 - local_4i;
        }
        func_00722935((S_00722935_8 *)((int)D_00917950 + 328), local_4i);
    }
}

/* WHAT IT DOES: Turns the speed away from the edge of the slope.
 * HOW: The turn is twice the angle between the edge and the way he goes. With f06 at 1 the angle of the
 *      edge comes from a corner of the piece, with 2 to 4 from fF0 of the game.
 * Entry: arg0 = the work area; f06 says which edge
 * Exit: the speed at f178 of the game is turned; the code sets no return value */
/* @implements 0x0071E560 ff7 func_0071E560 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
int func_0071E560(S_0071D855_m4 *arg0)
{
    S_0071E560_m64 *local_64j;
    float local_60h;
    float local_5Ch;
    int local_58c[16];
    float local_18e;
    int local_14c;
    int local_10a;
    int local_Ci;
    int local_8h;
    int local_4i;

    arg0->f10 = D_00917950->f13C;
    arg0->f02 = D_00917950->fEA;
    arg0->f3C = (S_0071DADE_C *)((int)D_00917950->f23C + arg0->f10->f08[arg0->f02] * 884);
    local_4i = func_00662033((int)D_00917950->f178, (int)D_00917950->f180) & 0xfff;
    switch (arg0->f06) {
    case 1:
        local_8h = ((CoursePiece *)arg0->f3C)->corner[D_00917950->fEE / 6 + 8].w + arg0->f10->f18[arg0->f02] + 0x800;
        break;
    case 2:
    case 3:
    case 4:
        local_8h = D_00917950->fF0 + 0x400;
    }
    local_8h = (0x800 - (local_4i - (local_8h & 0x7ff))) * 2 & 0xfff;
    local_18e = (float)local_8h * 0.0015339808f;
    local_64j = (S_0071E560_m64 *)(int)local_58c;
    local_60h = sinf(local_18e);
    local_5Ch = cosf(local_18e);
    local_64j->f00 = *(int *)&local_5Ch;
    local_64j->f04 = 0;
    local_64j->f08 = *(int *)&local_60h;
    local_64j->f0C = 0;
    local_64j->f10 = 0;
    local_64j->f14 = 0x3f800000;
    local_64j->f18 = 0;
    local_64j->f1C = 0;
    local_64j->f20 = -local_60h;
    local_64j->f24 = 0;
    local_64j->f28 = *(int *)&local_5Ch;
    local_64j->f2C = 0;
    local_64j->f30 = 0;
    local_64j->f34 = 0;
    local_64j->f38 = 0;
    local_64j->f3C = 0x3f800000;
    func_0066C9EE((int)local_58c, (int)D_00917950 + 376, (int)&local_14c);
    *(Block12 *)((char *)D_00917950 + 376) = *(Block12 *)&local_14c;
    return local_8h;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0071E78E ff7 func_0071E78E */
int func_0071E78E(S_0071E78E_8 *arg0, S_0071E78E_C *arg1, S_0071E78E_10 *arg2, S_0071E78E_14 *arg3)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_4i = ((arg1->f02 - arg2->f02) * (arg1->f04 - arg3->f04) - (arg1->f02 - arg3->f02) * (arg1->f04 - arg2->f04)) * (arg1->f00 - arg0->f00);
    local_8 = (arg1->f04 - arg2->f04) * (arg1->f00 - arg3->f00) - (arg1->f04 - arg3->f04) * (arg1->f00 - arg2->f00);
    local_Cb = ((arg1->f00 - arg2->f00) * (arg1->f02 - arg3->f02) - (arg1->f00 - arg3->f00) * (arg1->f02 - arg2->f02)) * (arg1->f04 - arg0->f04);
    if (local_8) {
        local_8 = (local_4i + local_Cb) / local_8;
    }
    return local_8 + arg1->f02;
}

/* WHAT IT DOES: Works out the two angles of a slope.
 * HOW: The arc tangent of z over y and of x over y.
 * Entry: arg0 = the upright of the face; arg1 = where the angles go
 * Exit: arg1 holds the angle about x, 0, and the angle about z */
/* @implements 0x0071E8B6 ff7 func_0071E8B6 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0071E8B6(S_0071E8B6_8 *arg0, S_0071E8B6_C *arg1)
{
    arg1->f00 = atan2f(-arg0->f08, *(float *)&arg0->f04);
    arg1->f04 = 0;
    arg1->f08 = atan2f(*(float *)&arg0->f00, *(float *)&arg0->f04);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0071E913 ff7 func_0071E913 */
void func_0071E913(int arg0, int arg1, S_0071E913_10 *arg2, S_0071E913_14 *arg3)
{
    int local_34k;
    int local_30;
    int local_2Cl;
    int local_28f;
    int local_24d;
    int local_20e;
    int local_1Ce;
    S_0071E913_m18 *local_18c;
    S_0071E913_m14 *local_14a;
    S_0071E913_m10 *local_10n;
    S_0071E913_mC *local_Cj;
    s16 local_8h[2];
    s16 local_4i;

    if (arg1 < 0) {
    } else {
        local_18c = (S_0071E913_m18 *)((int)D_00917950->f23C + D_00917950->f13C->f08[arg0] * 884 + arg1 * 4 + 596);
        local_1Ce = (int)D_00917950->f23C + D_00917950->f13C->f08[arg0] * 884 + 8;
        local_Cj = (S_0071E913_mC *)(local_1Ce + local_18c->f00 * 8);
        local_10n = (S_0071E913_m10 *)(local_1Ce + local_18c->f01 * 8);
        local_14a = (S_0071E913_m14 *)(local_1Ce + local_18c->f02 * 8);
        local_20e = local_10n->f00 - local_Cj->f00;
        local_28f = local_10n->f02 - local_Cj->f02;
        local_30 = local_10n->f04 - local_Cj->f04;
        local_24d = local_14a->f00 - local_10n->f00;
        local_2Cl = local_14a->f02 - local_10n->f02;
        local_34k = local_14a->f04 - local_10n->f04;
        arg3->f10 = -(local_28f * local_34k - local_30 * local_2Cl) >> 3;
        arg3->f12 = local_30 * local_24d - local_20e * local_34k >> 3;
        arg3->f14 = -(local_20e * local_2Cl - local_28f * local_24d) >> 3;
        func_0065EB5B((S_0065EB5B_8 *)((int)D_00917950 + 284), (S_0065EB5B_C *)((int)arg3 + 16), (int)local_8h);
        arg2->f00 = (float)local_8h[0];
        arg2->f04 = (float)local_8h[1];
        arg2->f08 = (float)local_4i;
    }
}

/* @draft 0x0071EACF ff7 func_0071EACF */
void func_0071EACF(int arg0)
{
    int local_Cl[3];

    D_00DC925C = D_00917950->f16C * 0.00024414062f - (float)D_00917950->f84;
    D_00DC9260 = D_00917950->f170 * 0.00024414062f - (float)D_00917950->f88;
    D_00DC9264 = D_00917950->f174 * 0.00024414062f - (float)D_00917950->f8C;
    D_00DC9250 = (float)*(s16 *)&D_00917988 * 0.0015339808f;
    D_00DC9254 = func_0071EBD2((float)(-D_00917950->fF2 + D_0091798A) * 0.0015339808f);
    D_00DC9258 = (float)*(s16 *)&D_0091798C * 0.0015339808f;
    func_00660B13((P_009E5084 *)&D_00917990, (S_00660B13_C *)(int)local_Cl);
    func_0071EC16((S_0071EC16_8 *)&D_00DC9250, (int)&D_00DC925C, (S_0071EC16_10 *)(int)local_Cl);
}

/* @draft 0x0071EBD2 ff7 func_0071EBD2 */
float func_0071EBD2(float arg0)
{
    while (arg0 > 6.2831855f) {
        arg0 -= 6.2831855f;
    }
    while (arg0 < 0.0f) {
        arg0 += 6.2831855f;
    }
    return arg0;
}

/* @draft 0x0071EC16 ff7 func_0071EC16 */
void func_0071EC16(S_0071EC16_8 *arg0, int arg1, S_0071EC16_10 *arg2)
{
    S_0067B8F1_C *local_50h;
    float local_4Cf;
    float local_48b;
    float local_44m;
    int local_40m[16];

    local_50h = func_00675C8B()->f2FC;
    *(int *)&local_4Cf = arg0->f00;
    *(int *)&local_48b = arg0->f04;
    *(int *)&local_44m = arg0->f08;
    func_0065F457((S_0065F457_8 *)(int)&local_4Cf, (S_0065F457_C *)(int)local_40m);
    func_0067B8F1((S_0067B8F1_8 *)(int)local_40m, local_50h);
    func_0066C846((int)local_50h, arg1, (int)&local_4Cf);
    local_50h->f30 = arg2->f00 - local_4Cf;
    local_50h->f34 = arg2->f04 - local_48b;
    local_50h->f38 = arg2->f08 - local_44m;
}

/* WHAT IT DOES: Sets the matrix at f2FC of the program from the vector that func_0071996E gives.
 * HOW: Turns the vector into two angles and makes a matrix of them.
 * Entry: arg0 = not used
 * Exit: the matrix is set, with the place 0, 96, 0 */
/* @implements 0x0071ECA8 ff7 func_0071ECA8 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0071ECA8(int arg0)
{
    int local_60d[16];
    S_0067B8F1_C *local_20b;
    Vec3 local_1Cf;
    float local_10n;
    Vec3 local_Cj;

    local_20b = func_00675C8B()->f2FC;
    func_0071996E((S_0071996E_8 *)&local_Cj);
    local_10n = sqrtf(local_Cj.x * local_Cj.x + local_Cj.z * local_Cj.z);
    local_1Cf.x = atan2f(local_Cj.y, local_10n);
    local_1Cf.y = -atan2f(local_Cj.x, local_Cj.z);
    local_1Cf.z = 0.0f;
    func_0065F457((S_0065F457_8 *)&local_1Cf, (S_0065F457_C *)(int)local_60d);
    func_0067B8F1((S_0067B8F1_8 *)(int)local_60d, local_20b);
    local_20b->f30 = 0.0f;
    local_20b->f34 = 96.0f;
    local_20b->f38 = 0.0f;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0071ED63 ff7 func_0071ED63 */
void func_0071ED63(void)
{
    func_0071B8ED();
    if (D_00917950->f6E) {
        func_0071EF63();
    }
    func_0071996E((S_0071996E_8 *)D_00DC9278);
    func_0071C720(1, D_00917950->f13C->f10[D_00917950->fEA] + 1);
    if (D_00917950->f6E) {
        func_0071BA3F();
    }
    func_007206AB((S_007206AB_8 *)D_00DC9278, func_00660AC0(0), D_00917950->f6E, 1);
    if (!D_00DC9C44 && D_00917950->f80) {
        func_0071BC21();
        func_0071BE0C();
    }
}

/* @draft 0x0071EE16 ff7 func_0071EE16 */
void func_0071EE16(void)
{
    if (D_00917950->f6E) {
        func_0071EF63();
    }
    func_0071996E((S_0071996E_8 *)D_00DC9268);
    func_0071EED2(func_00660AC0(0));
    func_0071C720(1, D_00917950->f13C->f10[D_00917950->fEA] + 1);
    if (D_00917950->f6E) {
        func_0071BA3F();
    }
    func_007206AB((S_007206AB_8 *)D_00DC9268, func_00660AC0(0), D_00917950->f6E, 1);
    if (!D_00DC9C44 && D_00917950->f80) {
        func_0071BE0C();
    }
}

/* @draft 0x0071EED2 ff7 func_0071EED2 */
void func_0071EED2(P_00A21A58 *arg0)
{
    s16 local_4i;

    local_4i = D_00DC9C40;
    if (local_4i < 64) {
        local_4i++;
        D_00DC9C40 = local_4i;
    }
    D_0091798A -= local_4i >> 4;
    if (D_00917992 > 48) {
        D_00917992--;
    }
    if (D_00917994 > 256) {
        D_00917994--;
    }
    func_0071EACF((int)arg0);
}

/* WHAT IT DOES: Moves the rider without drawing the slope.
 * HOW: Moves him, finds the piece and the face he is on, and works out the height of the ground and its
 *      angles.
 * Entry: nothing
 * Exit: the places and angles of the rider are set */
/* @implements 0x0071EF63 ff7 func_0071EF63 */
void func_0071EF63(void)
{
    int local_Cb;
    int local_8;
    S_0071EF63_m4 *local_4i;

    func_0071E913(D_00917950->fEA, D_00917950->fEE, (S_0071E913_10 *)((int)D_00917950 + 444), (S_0071E913_14 *)func_00660AC0(0));
    func_007223FD((S_007223FD_8 *)((int)D_00917950 + 328), (int)func_00660AC0(0));
    func_0071D7FB((S_00660BA1_C *)((int)D_00917950 + 364), (S_00660BA1_C *)((int)D_00917950 + 148));
    D_00917950->fEC = D_00917950->fEA + D_00917950->f260[D_00917950->fE8];
    local_4i = (S_0071EF63_m4 *)((int)D_00917950->f23C + D_00917950->f13C->f08[D_00917950->fEA] * 884);
    func_0071B9DF();
    func_0071F20D(0);
    D_00DC9998 = (P_00DC9998 *)(D_00917950->fEA > 0 ? (int)D_00917950->f23C + D_00917950->f13C->f08[D_00917950->fEA - 1] * 884 + 344 : (int)local_4i + 8);
    for (local_8 = 0; local_8 < 3; local_8++) {
        local_Cb = ((CoursePiece *)local_4i)->face[D_00917950->fEE][local_8];
        *(Block8 *)((char *)D_00DC9298 + local_8 * 8) = ((Block8 *)local_4i)[local_Cb + 1];
        if (local_Cb < 7) {
            D_00DC929A[local_8].f00 = D_00DC9998[local_Cb].f02 - D_00DC9998->f02;
        }
    }
    D_00917950->f160 = (float)(func_0071E78E((S_0071E78E_8 *)((int)D_00917950 + 246), (S_0071E78E_C *)D_00DC9298, (S_0071E78E_10 *)D_00DC92A0, (S_0071E78E_14 *)D_00DC92A8) + D_00917950->f13C->f1C[D_00917950->fEA].f04 << 12);
    func_00722746((S_00722746_8 *)((int)D_00917950 + 328));
    if (D_00917950->f15A > 8) {
        D_00917950->f1AC = 0.0f;
        D_00917950->f1A4 = 0.0f;
    } else {
        func_0071E8B6((S_0071E8B6_8 *)((int)D_00917950 + 444), (S_0071E8B6_C *)((int)D_00917950 + 420));
    }
}

/* @draft 0x0071F20D ff7 func_0071F20D */
void func_0071F20D(int arg0)
{
    S_0071F428_C *local_4i;

    local_4i = (S_0071F428_C *)((int)D_00917950->f23C + D_00917950->f13C->f08[D_00917950->fEA] * 884);
    D_00917950->fF0 = func_0071F33E((S_0071F33E_8 *)((int)D_00917950 + 246), local_4i) & 0xfff;
    func_0065F03D(D_00917950->fF0, (S_0065EE1B_8 *)((int)D_00917950 + 254));
    D_00917950->fF2 = D_00917950->f13C->f18[D_00917950->fEA];
    func_0065F03D(D_00917950->fF2, (S_0065EE1B_8 *)((int)D_00917950 + 284));
    func_0071F428((S_0071F428_8 *)((int)D_00917950 + 246), local_4i, (S_0071F428_10 *)func_00660AC0(0));
    if (arg0) {
        func_0071FACD((int)func_00660AC0(0), arg0);
    } else {
        func_0071F6D7((int)func_00660AC0(0));
    }
}

/* @draft 0x0071F33E ff7 func_0071F33E */
s16 func_0071F33E(S_0071F33E_8 *arg0, S_0071F428_C *arg1)
{
    s16 local_4i;

    local_4i = D_00917950->f13C->f18[D_00917950->fEA];
    if (arg1->f04 > 0) {
        D_00917950->fF4 = -(s16)func_00662033(arg0->f04, arg1->f04 + arg0->f00);
    } else if (arg1->f04 < 0) {
        D_00917950->fF4 = func_00662033(arg0->f04, -arg1->f04 + (arg1->f38 - arg0->f00));
    } else {
        D_00917950->fF4 = 0;
    }
    return D_00917950->f13C->f18[D_00917950->fEA] + D_00917950->fF4;
}

/* @draft 0x0071F428 ff7 func_0071F428 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0071F428(S_0071F428_8 *arg0, S_0071F428_C *arg1, S_0071F428_10 *arg2)
{
    S_0071F428_m1C *local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    int local_8g;
    int local_4i;

    local_14d = D_00917950->f13C->f1C[D_00917950->fEA].f04;
    local_1Ck = (S_0071F428_m1C *)((int)D_00917950->f23C + D_00917950->f13C->f08[D_00917950->fEA] * 884 + 8);
    local_10c = local_14d;
    local_18f = local_14d + local_1Ck->f32;
    local_4i = (local_10c + local_18f >> 1) - D_00917950->f88;
    local_10c = local_14d + local_1Ck->f152;
    local_18f = local_14d + local_1Ck->f182;
    local_Ch = (local_10c + local_18f >> 1) - D_00917950->f88;
    local_8g = arg1->f04;
    if (local_8g) {
        arg2->f12 = 0;
        arg2->f14 = 0;
        func_0065F03D(D_00917950->fF4, (S_0065EE1B_8 *)((int)arg2 + 64));
        if (local_8g > 0) {
            arg2->f10 = local_8g + arg1->f20;
            func_0065EB5B((S_0065EB5B_8 *)((int)arg2 + 64), (S_0065EB5B_C *)((int)arg2 + 16), (int)arg2 + 16);
            arg2->f10 -= local_8g;
        } else {
            local_8g = -local_8g + arg1->f20;
            arg2->f10 = -*(s16 *)&local_8g;
            func_0065EB5B((S_0065EB5B_8 *)((int)arg2 + 64), (S_0065EB5B_C *)((int)arg2 + 16), (int)arg2 + 16);
            arg2->f10 += local_8g + arg1->f20;
        }
        local_4i = (local_Ch - local_4i) * abs(D_00917950->fF4) / arg1->f06 + local_4i;
    } else {
        arg2->f10 = arg1->f20;
        arg2->f14 = arg0->f04;
        local_4i = (local_Ch - local_4i) * arg0->f04 / arg1->f36 + local_4i;
    }
    local_Ch = (int)(D_00917950->f170 * 0.00024414062f) - D_00917950->f88 + 64;
    D_00DC9260 = (float)(local_4i < local_Ch ? local_4i : local_Ch);
    D_00DC925C = D_00917950->f16C * 0.00024414062f - (float)D_00917950->f84;
    D_00DC9264 = D_00917950->f174 * 0.00024414062f - (float)D_00917950->f8C;
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0071F6D7 ff7 func_0071F6D7 */
void func_0071F6D7(int arg0)
{
    int local_84i[3];
    float local_78f;
    float local_74h;
    S_0071F6D7_m70 *local_70e;
    int local_6Ci;
    int local_68;
    int local_64d;
    int local_60a[16];
    int local_20c;
    S_0040AA70_m8 *local_1Cc;
    float local_18a;
    int local_14n;
    float local_10o;
    int unused_Co[2];
    int local_4i;

    local_74h = (float)D_00917950->fF0 * 0.0015339808f;
    if (D_00917950->fEA < 0) {
        return;
    }
    local_70e = (S_0071F6D7_m70 *)&D_00DC9250;
    switch (D_00917B08[D_00917950->f154 & 0xff]) {
    case 1:
        local_20c = D_00917950->f15C > 128 ? (local_20c = func_00662033(-(int)D_00917950->f178, -(int)D_00917950->f180) & 0xfff, local_20c) : D_00917950->fF0;
        break;
    case 2:
        local_20c = D_00917950->fF0;
        break;
    default:
        goto L_0071F8EE;
    }
    local_4i = local_20c - D_00917950->fF0 & 0xfff;
    if (local_4i > 0x400 && local_4i < 0xc00) {
        local_20c = local_20c + 0x800 & 0xfff;
    }
    local_4i = local_20c - D_00917950->fF0 & 0xfff;
    if (local_4i > 512 && local_4i < 0x800) {
        local_20c = D_00917950->fF0 + 512;
    } else if (local_4i > 0x800 && local_4i < 0xe00) {
        local_20c = D_00917950->fF0 - 512;
    }
    local_4i = D_00917950->f15C >> 4;
    if (local_4i < 4) {
        local_4i = 4;
    }
    local_20c = 0x800 - local_20c & 0xfff;
    local_18a = (float)local_20c * 0.0015339808f;
    local_78f = (float)local_4i * 0.0015339808f;
    local_70e->f04 = ((float (*)(int, int, int))func_0072284A)(*(int *)&local_18a, *(int *)((char *)local_70e + 4), *(int *)&local_78f);
L_0071F8EE:
    if (D_00917950->f13C->f0C[D_00917950->fEA] & 8) {
        local_20c = 32;
    } else if (D_00917950->f15A > 8) {
        local_20c = 128;
    } else {
        local_20c = D_00917950->f23C[D_00917950->f13C->f08[D_00917950->fEA]].f02 * 3;
    }
    local_20c += 64;
    local_20c -= (int)(local_70e->f00 * 651.8986f);
    if (local_20c > 4) {
        local_20c = 4;
    }
    if (local_20c < -4) {
        local_20c = -4;
    }
    local_70e->f00 = (float)local_20c * 0.0015339808f + local_70e->f00;
    local_70e->f08 = 0;
    local_6Ci = 0;
    local_68 = 0x43000000;
    local_64d = 0x43a00000;
    func_0071EC16((S_0071EC16_8 *)&D_00DC9250, (int)&D_00DC925C, (S_0071EC16_10 *)(int)&local_6Ci);
    func_0066BF60((S_005EF440_m4 *)(int)local_60a);
    func_0071996E((S_0071996E_8 *)(int)local_84i);
    ((Object *)D_00917950->f274)->func_00729639((int)local_60a);
    ((Object *)D_00917950->f274)->func_0072978C((int)local_84i, (int)&local_14n);
    local_1Cc = func_00675C8B();
    local_78f = (float)(int)local_1Cc->f854 * 0.85f;
    local_18a = local_10o - (float)(int)local_1Cc->f84C;
    if (local_18a < 0.0f) {
        local_18a = -local_18a;
    } else if (local_18a > local_78f) {
        local_18a = -(local_18a - local_78f);
    } else {
        local_18a = 0.0f;
    }
    local_1Cc->f2FC->f34 += local_18a;
}

/* @draft 0x0071FACD ff7 func_0071FACD */
void func_0071FACD(int arg0, int arg1)
{
}

/* @draft 0x0071FAD2 ff7 func_0071FAD2 */
void func_0071FAD2(int arg0)
{
    ((Object *)D_00DC92BC)->func_00723F13(arg0);
}

/* @draft 0x0071FAE6 ff7 func_0071FAE6 */
void func_0071FAE6(int arg0)
{
    ((Object *)D_00DC92BC)->func_00723F54(arg0);
}

/* @draft 0x0071FAFA ff7 func_0071FAFA */
void func_0071FAFA(int arg0)
{
    ((Object *)D_00DC92BC)->func_00723F95(arg0);
}

/* @draft 0x0071FB0E ff7 func_0071FB0E */
void func_0071FB0E(void)
{
    int local_20h;
    int local_1Cj;
    int local_18e;
    int local_14p;
    int local_10o;
    int unused_Cp[3];

    local_20h = 30 - D_00917950->f7A / 3;
    if (local_20h < 0) {
        local_20h = 0;
    }
    D_00917950->f72 = local_20h;
    ((Object *)D_00DC92BC)->func_00723645((u32 *)((int)D_00917950 + 16), (S_007235AA_C *)(int)&local_1Cj);
    local_20h = (local_10o + local_14p * 10 + local_18e * 60 + local_1Cj * 600 - D_00917B26[D_00917950->f7E]) / 2;
    local_20h = 30 - local_20h;
    if (local_20h > 30) {
        local_20h = 30;
    } else if (local_20h < 0) {
        local_20h = 0;
    }
    D_00917950->f74 = local_20h;
    D_00917950->f76 = D_00917950->f7C > 40 ? 40 : D_00917950->f7C;
    D_00917950->f78 = D_00917950->f72 + D_00917950->f74 + D_00917950->f76;
}

/* @draft 0x0071FC31 ff7 func_0071FC31 */
#pragma intrinsic(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)
void func_0071FC31(void)
{
    S_0071D855_m4 *local_4i;

    local_4i = (S_0071D855_m4 *)func_00660AC0(0);
    local_4i->f00 = D_00917950->fE8;
    local_4i->f02 = D_00917950->fEA;
    local_4i->f10 = D_00917950->f13C;
    local_4i->f40 = (int)D_00917950->f94 >> 12;
    local_4i->f48 = (int)D_00917950->f9C >> 12;
    func_0071DA30(local_4i, local_4i->f02);
    local_4i->f64 = local_4i->f36;
    local_4i->f40 = (int)D_00917950->f16C >> 12;
    local_4i->f48 = (int)D_00917950->f174 >> 12;
    func_0071DA30(local_4i, local_4i->f02);
    local_4i->f68 = local_4i->f36;
    local_4i->f6C = abs(local_4i->f64 - local_4i->f68);
}
#pragma function(abs, acos, asin, atan, atan2, cos, cosh, exp, fabs, fmod, log, log10, memcmp, memcpy, memset, pow, sin, sinh, sqrt, strcat, strcmp, strcpy, strlen, tan, tanh)

/* @draft 0x0071FD41 ff7 func_0071FD41 */
void func_0071FD41(int arg0, int arg1, int arg2)
{
    switch (arg0) {
    case 1:
        D_00917950->f278->f00 = 40;
        break;
    case 2:
        D_00917950->f278->f00 = 41;
        break;
    case 3:
        D_00917950->f278->f00 = 42;
        break;
    case 4:
        D_00917950->f278->f00 = 43;
    }
    D_00917950->f278->f04 = 64;
    D_00917950->f278->f08 = arg1;
    func_00736F40(D_00917950->f278->f00, D_00917950->f278->f04, D_00917950->f278->f08, 0, 0, 0, 0, 0, 0);
    switch (arg0) {
    case 1:
        D_00917950->f278->f00 = 160;
        break;
    case 2:
        D_00917950->f278->f00 = 161;
        break;
    case 3:
        D_00917950->f278->f00 = 162;
        break;
    case 4:
        D_00917950->f278->f00 = 163;
    }
    if (arg2) {
        D_00917950->f278->f04 = arg2;
        func_00736F40(D_00917950->f278->f00, D_00917950->f278->f04, 0, 0, 0, 0, 0, 0, 0);
    } else {
        D_00917950->f278->f04 = 127;
        func_00736F40(D_00917950->f278->f00, D_00917950->f278->f04, 0, 0, 0, 0, 0, 0, 0);
    }
}

/* @draft 0x0071FF38 ff7 func_0071FF38 */
void func_0071FF38(void)
{
    func_007390F7(127);
    D_00917950->f278->f00 = 35;
    D_00917950->f278->f04 = 64;
    D_00917950->f278->f08 = 0;
    D_00917950->f278->f0C = 0;
    D_00917950->f278->f10 = 0;
    D_00917950->f278->f14 = 0;
    func_00736F40(D_00917950->f278->f00, D_00917950->f278->f04, D_00917950->f278->f08, D_00917950->f278->f0C, D_00917950->f278->f10, D_00917950->f278->f14, 0, 0, 0);
    D_00917950->f278->f00 = 184;
    D_00917950->f278->f04 = 127;
    func_00736F40(D_00917950->f278->f00, D_00917950->f278->f04, 0, 0, 0, 0, 0, 0, 0);
    D_00917950->f278->f00 = 188;
    D_00917950->f278->f04 = 0;
    func_00736F40(D_00917950->f278->f00, D_00917950->f278->f04, 0, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x007200CF ff7 func_007200CF */
void func_007200CF(void)
{
    D_00917950->f278->f00 = 185;
    D_00917950->f278->f04 = 30;
    D_00917950->f278->f08 = 0;
    func_00736F40(D_00917950->f278->f00, D_00917950->f278->f04, D_00917950->f278->f08, 0, 0, 0, 0, 0, 0);
}

/* @draft 0x0072014B ff7 func_0072014B */
void func_0072014B(void)
{
    if (!D_00DC9C44) {
        func_00738215(44, 0, 127);
    }
}

/* @draft 0x00720167 ff7 func_00720167 */
void func_00720167(void)
{
    u8 local_4i;

    local_4i = D_00917950->f13C->f0C[D_00917950->fEA] & 4;
    if (local_4i != D_00DC92B8) {
        D_00DC92B8 = local_4i;
        if (D_00DC92B8) {
            D_00917950->f278->f04 = 30;
            D_00917950->f278->f08 = 1;
        } else {
            D_00917950->f278->f04 = 8;
            D_00917950->f278->f08 = 127;
        }
        D_00917950->f278->f00 = 193;
        func_00736F40(D_00917950->f278->f00, D_00917950->f278->f04, D_00917950->f278->f08, 0, 0, 0, 0, 0, 0);
    }
}

/* @draft 0x00720260 ff7 func_00720260 */
void func_00720260(void)
{
    if (!(D_00917950->f0C & 0xf)) {
        func_0073937D(D_00917950->f15C >> 5 & 0x3f);
    }
}

/* @draft 0x00720293 ff7 func_00720293 */
int func_00720293(void)
{
    int local_8a;
    u32 local_4i;

    if (!D_00917950->f80) {
        local_4i = D_00917950->f78;
        if (local_4i >= 100) {
            return 11;
        }
        if (local_4i >= 70) {
            return 10;
        }
        if (local_4i >= 30) {
            return 9;
        }
        return 8;
    }
    local_4i = D_00917950->f10;
    for (local_8a = 0; local_4i >= *(int *)((char *)D_00917B30 + (D_00917950->f7E - 1) * 32 + local_8a * 4); local_8a++) {
    }
    return local_8a;
}

/* WHAT IT DOES: Frees the memory of a new in func_007192AF when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB500 ff7 by func_007192AF */

/* WHAT IT DOES: Frees the memory of a new in func_007192AF when the constructor throws.
 * HOW: The compiler makes it from that new; it has no source of its own. */
/* @made 0x007AB50B ff7 by func_007192AF */
