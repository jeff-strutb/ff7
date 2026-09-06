/* FF7 PC (1998, ff7.exe 1.00) -- byte-exact decompilation. Names are ours; original addresses in comments. */
#ifndef FF7_TYPES_H
#define FF7_TYPES_H

typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32;

#pragma pack(push, 1)
struct Pos3 {                 /* 0x34 B; instance at actor+0x140, array at actor+0x174 */
    u8 _00[0x1e];
    s16 f1e;                  /* 0xbd2986 */
    s16 rot;                  /* 0xbd2988 */
    s16 f22;                  /* 0xbd298a */
    u8 _24[2];
    s16 x;                    /* 0xbd298e */
    s16 y;                    /* 0xbd2990 */
    s16 z;                    /* 0xbd2992 */
    u8 _2c[8];
};
struct ModelHdr { int f0; int f4; };
struct BattleActor {          /* stride 0x1aec; base 0xbd2828 (inferred) */
    u8 _000[2];
    s16 animId;               /* 0xbd282a */
    u8 _004[2];
    s16 scale;                /* 0xbd282e */
    u8 _008[6];
    u16 f0e;                  /* 0xbd2836 */
    u8 _010[2];
    s16 f12;                  /* 0xbd283a */
    u8 _014[4];
    s16 dir;                  /* 0xbd2840 */
    s16 f1a[4];               /* 0xbd2842 */
    u8 f22;                   /* 0xbd284a */
    u8 f23;                   /* 0xbd284b */
    u8 _024;
    u8 flags25;               /* 0xbd284d */
    u8 f26;                   /* 0xbd284e */
    u8 _027[4];
    s8 f2b[16];               /* 0xbd2853 */
    u8 f3b;                   /* 0xbd2863 */
    u8 pc;                    /* 0xbd2864 */
    u8 wait;                  /* 0xbd2865 */
    u8 flags3e;               /* 0xbd2866 */
    u8 _03f[0x35];
    u32 f74;                  /* 0xbd289c */
    u8 _078[0xc8];
    Pos3 pos;                 /* 0xbd2968 */
    Pos3 sub[50];             /* 0xbd299c */
    u32 fb9c;                 /* 0xbd33c4 */
    u32 fba0;                 /* 0xbd33c8 */
    u32 fba4;                 /* 0xbd33cc */
    ModelHdr *pba8;           /* 0xbd33d0 */
    u8 _bac[0xf18];
    u32 f1ac4;                /* 0xbd42ec */
    u8 _1ac8[0x1c];
    int f1ae4;                /* 0xbd430c */
    u32 f1ae8;                /* 0xbd4310 */
};
struct BattleUnit {           /* stride 0x74; base 0xbe3a70 */
    u32 flags;                /* 0xbe3a70 */
    u8 _04[8];
    u16 st0c;                 /* 0xbe3a7c */
    u8 _0e[0x1a];
    s16 f28;                  /* 0xbe3a98 */
    u8 _2a[2];
    s16 f2c;                  /* 0xbe3a9c */
    u8 _2e[5];
    s8 f33;                   /* 0xbe3aa3 */
    u8 f34;                   /* 0xbe3aa4 */
    u8 _35;
    u8 f36;                   /* 0xbe3aa6 */
    u8 _37;
    s16 f38;                  /* 0xbe3aa8 */
    s16 f3a;                  /* 0xbe3aaa */
    s16 f3c;                  /* 0xbe3aac */
    u8 _3e[0x36];
};
struct Ent16 { s8 f0; s8 f1; u8 _2[6]; u32 f8; u8 _c[4]; };                       /* 0x999ea4 */
/* eff arrays: true base is 4 (effA/effB) or 2 (effC) bytes before the historical base; f0 kept at
   its original address so existing g_eff*[i].f0.. accesses are byte-identical. Leading fields fm4/fm2. */
struct Eff20a { s16 fm4; s16 fm2; s16 f0; s16 f2; s16 f4; s16 f6; s16 f8; s16 fa; u8 _c[0x10]; }; /* base 0xbe4520; f0 @+4 = 0xbe4524 */
struct Eff20b { s16 fm4; s16 fm2; s16 f0; s16 f2; s16 f4; s16 f6; u8 _8[2]; s16 fa; u8 _c[9]; s8 f15; u8 _16[6]; }; /* base 0xbecdc8; f0 @+4 = 0xbecdcc */
struct Eff20c { s16 fm2; s16 f0; s16 f2; s16 f4; s16 f6; u8 _8[6]; u32 fe; u8 _12[4]; u8 f16; u8 _17[7]; }; /* base 0xbeda50; f0 @+2 = 0xbeda52 */
struct Slot12 { s16 f0; u8 _2[0xa]; };                                             /* 0xbe3704, index idx-4 */
struct Tab12 { s16 f0; s16 f2; u8 _4[4]; s16 f8; s8 fa; u8 _b; };                 /* 0xbe40f0 */
struct Pos6 { s16 x, y, z; };                                                      /* 0xbee750 */
struct Rec40 { u32 f0; u8 _4[0x2a]; s16 f2e; s16 f30; s16 f32; u8 _34[0xc]; };     /* 0xbd24d8 */
struct Rec12 { s16 f0; u8 _2[0xa]; };                                              /* 0x99c428 */
struct UnitData { u8 _00[0x24]; u32 f24[17]; int f68[74]; };
struct Model { u8 _0[0x411]; u8 f411; };
struct Surface { u8 _0[0x8c]; int f8c; };
struct Device { u8 _0[0x54]; int (*f54)(u32, int, u32, int, Surface *); };
struct SResGroup { u8 _0[0x10]; int f10, f14, f18, f1c, f20, f24, f28, f2c, f30, f34, f38, f3c, f40, f44, f48; }; /* 0x428590 caller */
struct S99f688 { int f0; u8 _4[0xc]; int f10; int f14; int f18; int f1c; int f20; int f24; };  /* *0x99f688 */
struct ScriptCtx {            /* *0x8f42ac */
    s8 active;                /* +0 */
    u8 op;                    /* +1 */
    u8 _2[2];
    u8 *script;               /* +4 */
    s16 f8;                   /* +8 */
    s16 fa;                   /* +0xa */
    s16 fc;                   /* +0xc */
    s16 fe;                   /* +0xe */
    s16 f10;                  /* +0x10 */
    s16 f12;                  /* +0x12 */
    s8 f14;                   /* +0x14 */
    s8 f15;                   /* +0x15 */
    s16 pos[3];               /* +0x16 */
};

#pragma pack(pop)

#endif
