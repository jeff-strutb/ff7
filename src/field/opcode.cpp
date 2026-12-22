#include "game.h"

#pragma pack(push, 1)
/* head of the field's script file, up to the names of its entities */
typedef struct ScriptFile {
    u8 unk00[32]; /* 0x00 */
    u8 names[1];  /* 0x20: 8 bytes for each entity, then the offsets of the extra blocks */
} ScriptFile;
#pragma pack(pop)

/* @draft 0x0060F6C0 ff7 func_0060F6C0 */
u8 func_0060F6C0(s16 arg0, s16 arg1)
{
    s16 local_Cb;
    u8 local_8;
    u8 local_4i;

    switch (arg0) {
    case 1:
        local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1) >> 4 & 0xf;
        break;
    case 2:
        local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1) & 0xf;
        break;
    case 3:
        local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) >> 4 & 0xf;
        break;
    case 4:
        local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) & 0xf;
        break;
    case 5:
        local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3) >> 4 & 0xf;
        break;
    case 6:
        local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3) & 0xf;
    }
    switch (local_8) {
    case 0:
        local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1);
        return local_4i;
        break;
    case 1:
    case 2:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1);
        local_4i = D_00DB1EC4[local_Cb];
        return local_4i;
        break;
    case 3:
    case 4:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 256;
        local_4i = D_00DB1EC4[local_Cb];
        return local_4i;
        break;
    case 11:
    case 12:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 512;
        local_4i = D_00DB1EC4[local_Cb];
        return local_4i;
        break;
    case 13:
    case 14:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 768;
        local_4i = D_00DB1EC4[local_Cb];
        return local_4i;
        break;
    case 7:
    case 15:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 0x400;
        local_4i = D_00DB1EC4[local_Cb];
        return local_4i;
        break;
    case 5:
    case 6:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1);
        local_4i = D_00CB2B80[local_Cb];
        return local_4i;
        break;
    default:
        return 0;
    }
}

/* @draft 0x0060F9ED ff7 func_0060F9ED */
void func_0060F9ED(s16 arg0, s16 arg1, u8 arg2)
{
    s16 local_8a;
    u8 local_4i;

    switch (arg0) {
    case 1:
        local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1) >> 4 & 0xf;
        break;
    case 2:
        local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1) & 0xf;
        break;
    case 3:
        local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) >> 4 & 0xf;
        break;
    case 4:
        local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) & 0xf;
        break;
    case 5:
        local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3) >> 4 & 0xf;
        break;
    case 6:
        local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3) & 0xf;
    }
    switch (local_4i) {
    case 1:
    case 2:
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1);
        D_00DB1EC4[local_8a] = arg2;
        break;
    case 3:
    case 4:
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 256;
        D_00DB1EC4[local_8a] = arg2;
        break;
    case 11:
    case 12:
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 512;
        D_00DB1EC4[local_8a] = arg2;
        break;
    case 13:
    case 14:
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 768;
        D_00DB1EC4[local_8a] = arg2;
        break;
    case 7:
    case 15:
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 0x400;
        D_00DB1EC4[local_8a] = arg2;
        break;
    case 5:
    case 6:
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1);
        D_00CB2B80[local_8a] = arg2;
    }
}

/* @draft 0x0060FCDC ff7 func_0060FCDC */
s16 func_0060FCDC(s16 arg0, s16 arg1)
{
    s16 local_Cb;
    u8 local_8;
    s16 local_4i;

    switch (arg0) {
    case 1:
        local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1) >> 4 & 0xf;
        break;
    case 2:
        local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1) & 0xf;
        break;
    case 3:
        local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) >> 4 & 0xf;
        break;
    case 4:
        local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) & 0xf;
        break;
    case 5:
        local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3) >> 4 & 0xf;
        break;
    case 6:
        local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3) & 0xf;
    }
    switch (local_8) {
    case 0:
        local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1);
        local_4i |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1 + 1) * 256;
        return local_4i;
        break;
    case 1:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1);
        local_4i = D_00DB1EC4[local_Cb];
        return local_4i;
        break;
    case 2:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1);
        local_4i = D_00DB1EC4[local_Cb];
        local_4i |= D_00DB1EC5[local_Cb] * 256;
        return local_4i;
        break;
    case 3:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 256;
        local_4i = D_00DB1EC4[local_Cb];
        return local_4i;
        break;
    case 4:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 256;
        local_4i = D_00DB1EC4[local_Cb];
        local_4i |= D_00DB1EC5[local_Cb] * 256;
        return local_4i;
        break;
    case 11:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 512;
        local_4i = D_00DB1EC4[local_Cb];
        return local_4i;
        break;
    case 12:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 512;
        local_4i = D_00DB1EC4[local_Cb];
        local_4i |= D_00DB1EC5[local_Cb] * 256;
        return local_4i;
        break;
    case 13:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 768;
        local_4i = D_00DB1EC4[local_Cb];
        return local_4i;
        break;
    case 14:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 768;
        local_4i = D_00DB1EC4[local_Cb];
        local_4i |= D_00DB1EC5[local_Cb] * 256;
        return local_4i;
        break;
    case 15:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 0x400;
        local_4i = D_00DB1EC4[local_Cb];
        return local_4i;
        break;
    case 7:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 0x400;
        local_4i = D_00DB1EC4[local_Cb];
        local_4i |= D_00DB1EC5[local_Cb] * 256;
        return local_4i;
        break;
    case 5:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1);
        local_4i = D_00CB2B80[local_Cb];
        return local_4i;
        break;
    case 6:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1);
        local_4i = D_00CB2B80[local_Cb];
        local_4i |= D_00CB2B81[local_Cb] * 256;
        return local_4i;
        break;
    default:
        return 0;
    }
}

/* @draft 0x0061028E ff7 func_0061028E */
void func_0061028E(s16 arg0, s16 arg1, int arg2)
{
    s16 local_8a;
    u8 local_4i;

    switch (arg0) {
    case 1:
        local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1) >> 4 & 0xf;
        break;
    case 2:
        local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1) & 0xf;
        break;
    case 3:
        local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) >> 4 & 0xf;
        break;
    case 4:
        local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) & 0xf;
        break;
    case 5:
        local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3) >> 4 & 0xf;
        break;
    case 6:
        local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3) & 0xf;
    }
    switch (local_4i) {
    case 1:
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1);
        D_00DB1EC4[local_8a] = arg2;
        break;
    case 2:
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1);
        D_00DB1EC4[local_8a] = arg2;
        D_00DB1EC5[local_8a] = *(s16 *)&arg2 >> 8;
        break;
    case 3:
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 256;
        D_00DB1EC4[local_8a] = arg2;
        break;
    case 4:
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 256;
        D_00DB1EC4[local_8a] = arg2;
        D_00DB1EC5[local_8a] = *(s16 *)&arg2 >> 8;
        break;
    case 11:
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 512;
        D_00DB1EC4[local_8a] = arg2;
        break;
    case 12:
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 512;
        D_00DB1EC4[local_8a] = arg2;
        D_00DB1EC5[local_8a] = *(s16 *)&arg2 >> 8;
        break;
    case 13:
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 768;
        D_00DB1EC4[local_8a] = arg2;
        break;
    case 14:
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 768;
        D_00DB1EC4[local_8a] = arg2;
        D_00DB1EC5[local_8a] = *(s16 *)&arg2 >> 8;
        break;
    case 15:
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 0x400;
        D_00DB1EC4[local_8a] = arg2;
        break;
    case 7:
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1) + 0x400;
        D_00DB1EC4[local_8a] = arg2;
        D_00DB1EC5[local_8a] = *(s16 *)&arg2 >> 8;
        break;
    case 5:
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1);
        D_00CB2B80[local_8a] = arg2;
        break;
    case 6:
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + arg1);
        D_00CB2B80[local_8a] = arg2;
        D_00CB2B81[local_8a] = *(s16 *)&arg2 >> 8;
    }
}

/* @draft 0x00610751 ff7 func_00610751 */
int func_00610751(void)
{
    return 1;
}

/* @draft 0x0061075B ff7 func_0061075B */
int func_0061075B(void)
{
    D_00CB23A8[D_00CB2014]++;
    return 1;
}

/* @draft 0x00610788 ff7 func_00610788 */
int func_00610788(void)
{
    S_0040AA70_m8 *local_4i;

    local_4i = func_00675C8B();
    switch (D_00CB1FB0[D_00CB2014]) {
    case 0:
        D_00CB1FB0[D_00CB2014] = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
        D_00CB1FB0[D_00CB2014] |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) * 256;
        if (D_00CB1FB0[D_00CB2014]) {
            return 1;
            break;
        }
        D_00CB23A8[D_00CB2014] += 3;
        return 1;
        break;
    case 1:
        D_00CB1FB0[D_00CB2014] = 0;
        D_00CB23A8[D_00CB2014] += 3;
        return 0;
        break;
    default:
        D_00CB1FB0[D_00CB2014]--;
        return 1;
    }
}

/* @draft 0x006108E3 ff7 func_006108E3 */
int func_006108E3(void)
{
    func_0060F9ED(1, 2, ((int (*)(int, int))func_0060F6C0)(2, 3));
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x00610926 ff7 func_00610926 */
int func_00610926(void)
{
    func_0061028E(1, 2, ((int (*)(int, int))func_0060FCDC)(2, 3));
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x00610969 ff7 func_00610969 */
int func_00610969(void)
{
    func_0060F9ED(1, 2, ((int (*)(int, int))func_0060F6C0)(2, 3));
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x006109AC ff7 func_006109AC */
int func_006109AC(void)
{
    s16 local_4i;

    local_4i = func_0060FCDC(2, 3);
    func_0060F9ED(1, 2, local_4i >> 8);
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x006109FD ff7 func_006109FD */
int func_006109FD(void)
{
    s16 local_4i;

    local_4i = func_0060F6C0(2, 4);
    local_4i |= func_0060F6C0(4, 5) * 256;
    ((int (*)(int, int, s16))func_0061028E)(1, 3, local_4i);
    D_00CB23A8[D_00CB2014] += 6;
    return 0;
}

/* @draft 0x00610A6E ff7 func_00610A6E */
int func_00610A6E(void)
{
    s16 local_Cb;
    u8 local_8;
    u8 local_4i;

    local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1) >> 4;
    local_Cb = func_0060FCDC(2, 3) + *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
    local_4i = func_0060F6C0(4, 5);
    switch (local_8) {
    case 15:
        local_Cb += 256;
    case 13:
        local_Cb += 256;
    case 11:
        local_Cb += 256;
    case 3:
        local_Cb += 256;
    case 1:
        if (local_Cb >= 0x500) {
            local_Cb = 0x4ff;
        }
        D_00DB1EC4[local_Cb] = local_4i;
        break;
    case 5:
        if (local_Cb >= 256) {
            local_Cb = 255;
        }
        D_00CB2B80[local_Cb] = local_4i;
    }
    D_00CB23A8[D_00CB2014] += 7;
    return 0;
}

/* @draft 0x00610BD3 ff7 func_00610BD3 */
int func_00610BD3(void)
{
    s16 local_Cb;
    u8 local_8;
    u8 local_4i;

    local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1) >> 4;
    local_Cb = func_0060FCDC(2, 3) + *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
    switch (local_8) {
    case 15:
        local_Cb += 256;
    case 13:
        local_Cb += 256;
    case 11:
        local_Cb += 256;
    case 3:
        local_Cb += 256;
    case 1:
        if (local_Cb >= 0x500) {
            local_Cb = 0x4ff;
        }
        local_4i = D_00DB1EC4[local_Cb];
        break;
    case 5:
        if (local_Cb >= 256) {
            local_Cb = 255;
        }
        local_4i = D_00CB2B80[local_Cb];
    }
    func_0060F9ED(4, 5, local_4i);
    D_00CB23A8[D_00CB2014] += 7;
    return 0;
}

/* @draft 0x00610D38 ff7 func_00610D38 */
int func_00610D38(void)
{
    s16 local_14i;
    s16 local_10d;
    s16 local_Cf;
    u8 local_8f;
    u8 local_4i;

    local_8f = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1) >> 4;
    local_10d = func_0060FCDC(2, 5) + *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
    local_14i = func_0060FCDC(3, 7) + *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
    local_4i = func_0060F6C0(4, 9);
    switch (local_8f) {
    case 15:
        local_10d += 256;
        local_14i += 256;
    case 13:
        local_10d += 256;
        local_14i += 256;
    case 11:
        local_10d += 256;
        local_14i += 256;
    case 3:
        local_10d += 256;
        local_14i += 256;
    case 1:
        if (local_10d >= 0x500) {
            local_10d = 0x4ff;
        }
        if (local_14i >= 0x500) {
            local_14i = 0x4ff;
        }
        for (local_Cf = local_10d; local_Cf <= local_14i; local_Cf++) {
            if (D_00DB1EC4[local_Cf] == local_4i) {
                ((int (*)(int, int, s16))func_0061028E)(6, 10, local_Cf);
                D_00CB23A8[D_00CB2014] += 11;
                return 0;
            }
        }
        break;
    case 5:
        if (local_10d >= 256) {
            local_10d = 255;
        }
        if (local_14i >= 256) {
            local_14i = 255;
        }
        for (local_Cf = local_10d; local_Cf <= local_14i; local_Cf++) {
            if (D_00CB2B80[local_Cf] == local_4i) {
                ((int (*)(int, int, s16))func_0061028E)(6, 10, local_Cf);
                D_00CB23A8[D_00CB2014] += 11;
                return 0;
            }
        }
    }
    func_0061028E(6, 10, -1);
    D_00CB23A8[D_00CB2014] += 11;
    return 0;
}

/* @draft 0x00611008 ff7 func_00611008 */
int func_00611008(void)
{
    func_0060F9ED(1, 2, func_0060F6C0(1, 2) | 1 << func_0060F6C0(2, 3));
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x00611072 ff7 func_00611072 */
int func_00611072(void)
{
    func_0060F9ED(1, 2, func_0060F6C0(1, 2) & ~(1 << func_0060F6C0(2, 3)));
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x006110DE ff7 func_006110DE */
int func_006110DE(void)
{
    func_0060F9ED(1, 2, func_0060F6C0(1, 2) ^ 1 << func_0060F6C0(2, 3));
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x00611148 ff7 func_00611148 */
int func_00611148(void)
{
    s16 local_4i;

    if (D_00CB1F3C >= 32) {
        D_00CB23A8[D_00CB2014] += 13;
        return 0;
    }
    D_00CB0CB0[D_00CB2014] = D_00CB1F3C;
    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    local_4i |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) * 256;
    D_00CB3620[D_00CB1F3C].f00 = local_4i;
    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
    local_4i |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4) * 256;
    D_00CB3620[D_00CB1F3C].f02 = local_4i;
    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 5);
    local_4i |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 6) * 256;
    D_00CB3620[D_00CB1F3C].f04 = local_4i;
    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 7);
    local_4i |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 8) * 256;
    D_00CB3620[D_00CB1F3C].f06 = local_4i;
    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 9);
    local_4i |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 10) * 256;
    D_00CB3620[D_00CB1F3C].f08 = local_4i;
    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 11);
    local_4i |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 12) * 256;
    D_00CB3620[D_00CB1F3C].f0A = local_4i;
    D_00CB3620[D_00CB1F3C].f0C = 1;
    D_00CB3620[D_00CB1F3C].f0D = D_00CB2014;
    D_00CB1F3C++;
    D_00CB23A8[D_00CB2014] += 13;
    return 0;
}

/* @draft 0x00611440 ff7 func_00611440 */
int func_00611440(void)
{
    s16 local_4i;

    local_4i = D_00CB0CB0[D_00CB2014];
    D_00CB3620[local_4i].f00 = func_0060FCDC(1, 4);
    D_00CB3620[local_4i].f02 = func_0060FCDC(2, 6);
    D_00CB3620[local_4i].f04 = func_0060FCDC(3, 8);
    D_00CB3620[local_4i].f06 = func_0060FCDC(4, 10);
    D_00CB3620[local_4i].f08 = func_0060FCDC(5, 12);
    D_00CB3620[local_4i].f0A = func_0060FCDC(6, 14);
    D_00CB23A8[D_00CB2014] += 16;
    return 0;
}

/* @draft 0x0061151D ff7 func_0061151D */
int func_0061151D(void)
{
    D_00CB3620[D_00CB0CB0[D_00CB2014]].f0C = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    if (!*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1)) {
        D_00CB3620[D_00CB0CB0[D_00CB2014]].f0E = 0;
    }
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x006115B7 ff7 func_006115B7 */
int func_006115B7(void)
{
    D_00CB3620[D_00CB0CB0[D_00CB2014]].f16 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x00611616 ff7 func_00611616 */
int func_00611616(void)
{
    if (func_0061173B()) {
        D_00CB23A8[D_00CB2014] += 6;
    } else {
        D_00CB23A8[D_00CB2014] += *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 5) + 5;
    }
    return 0;
}

/* @draft 0x0061168F ff7 func_0061168F */
int func_0061168F(void)
{
    s16 local_4i;

    if (func_0061173B()) {
        D_00CB23A8[D_00CB2014] += 7;
    } else {
        local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 5);
        local_4i |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 6) * 256;
        D_00CB23A8[D_00CB2014] += local_4i + 5;
    }
    return 0;
}

/* @draft 0x0061173B ff7 func_0061173B */
int func_0061173B(void)
{
    u8 local_8a;
    u8 local_4i;

    local_4i = 0;
    local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
    switch (local_8a) {
    case 0:
        local_4i = func_0060F6C0(1, 2) == func_0060F6C0(2, 3);
        break;
    case 1:
        local_4i = func_0060F6C0(1, 2) != func_0060F6C0(2, 3);
        break;
    case 2:
        local_4i = func_0060F6C0(1, 2) > func_0060F6C0(2, 3);
        break;
    case 3:
        local_4i = func_0060F6C0(1, 2) < func_0060F6C0(2, 3);
        break;
    case 4:
        local_4i = func_0060F6C0(1, 2) >= func_0060F6C0(2, 3);
        break;
    case 5:
        local_4i = func_0060F6C0(1, 2) <= func_0060F6C0(2, 3);
        break;
    case 6:
        local_4i = func_0060F6C0(1, 2) & func_0060F6C0(2, 3);
        break;
    case 7:
        local_4i = func_0060F6C0(1, 2) ^ func_0060F6C0(2, 3);
        break;
    case 8:
        local_4i = func_0060F6C0(1, 2) | func_0060F6C0(2, 3);
        break;
    case 9:
        local_4i = func_0060F6C0(1, 2) & 1 << func_0060F6C0(2, 3);
        break;
    case 10:
        local_4i = func_0060F6C0(1, 2) & 1 << func_0060F6C0(2, 3);
        local_4i = !local_4i;
    }
    return local_4i;
}

/* @draft 0x006119F9 ff7 func_006119F9 */
int func_006119F9(void)
{
    if (func_00611B1E()) {
        D_00CB23A8[D_00CB2014] += 8;
    } else {
        D_00CB23A8[D_00CB2014] += *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 7) + 7;
    }
    return 0;
}

/* @draft 0x00611A72 ff7 func_00611A72 */
int func_00611A72(void)
{
    s16 local_4i;

    if (func_00611B1E()) {
        D_00CB23A8[D_00CB2014] += 9;
    } else {
        local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 7);
        local_4i |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 8) * 256;
        D_00CB23A8[D_00CB2014] += local_4i + 7;
    }
    return 0;
}

/* @draft 0x00611B1E ff7 func_00611B1E */
int func_00611B1E(void)
{
    u8 local_8a;
    u8 local_4i;

    local_4i = 0;
    local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 6);
    switch (local_8a) {
    case 0:
        local_4i = func_0060FCDC(1, 2) == func_0060FCDC(2, 4);
        break;
    case 1:
        local_4i = func_0060FCDC(1, 2) != func_0060FCDC(2, 4);
        break;
    case 2:
        local_4i = func_0060FCDC(1, 2) > func_0060FCDC(2, 4);
        break;
    case 3:
        local_4i = func_0060FCDC(1, 2) < func_0060FCDC(2, 4);
        break;
    case 4:
        local_4i = func_0060FCDC(1, 2) >= func_0060FCDC(2, 4);
        break;
    case 5:
        local_4i = func_0060FCDC(1, 2) <= func_0060FCDC(2, 4);
        break;
    case 6:
        local_4i = func_0060FCDC(1, 2) & func_0060FCDC(2, 4);
        break;
    case 7:
        local_4i = func_0060FCDC(1, 2) ^ func_0060FCDC(2, 4);
        break;
    case 8:
        local_4i = func_0060FCDC(1, 2) | func_0060FCDC(2, 4);
        break;
    case 9:
        local_4i = func_0060FCDC(1, 2) & 1 << func_0060FCDC(2, 4);
        break;
    case 10:
        local_4i = func_0060FCDC(1, 2) & 1 << func_0060FCDC(2, 4);
        local_4i = !local_4i;
    }
    return local_4i;
}

/* @draft 0x00611D8B ff7 func_00611D8B */
int func_00611D8B(void)
{
    if (func_00611EB0()) {
        D_00CB23A8[D_00CB2014] += 8;
    } else {
        D_00CB23A8[D_00CB2014] += *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 7) + 7;
    }
    return 0;
}

/* @draft 0x00611E04 ff7 func_00611E04 */
int func_00611E04(void)
{
    s16 local_4i;

    if (func_00611EB0()) {
        D_00CB23A8[D_00CB2014] += 9;
    } else {
        local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 7);
        local_4i |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 8) * 256;
        D_00CB23A8[D_00CB2014] += local_4i + 7;
    }
    return 0;
}

/* @draft 0x00611EB0 ff7 func_00611EB0 */
int func_00611EB0(void)
{
    u8 local_8a;
    u8 local_4i;

    local_4i = 0;
    local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 6);
    switch (local_8a) {
    case 0:
        local_4i = (u16)func_0060FCDC(1, 2) == (u16)func_0060FCDC(2, 4);
        break;
    case 1:
        local_4i = (u16)func_0060FCDC(1, 2) != (u16)func_0060FCDC(2, 4);
        break;
    case 2:
        local_4i = (u16)func_0060FCDC(1, 2) > (u16)func_0060FCDC(2, 4);
        break;
    case 3:
        local_4i = (u16)func_0060FCDC(1, 2) < (u16)func_0060FCDC(2, 4);
        break;
    case 4:
        local_4i = (u16)func_0060FCDC(1, 2) >= (u16)func_0060FCDC(2, 4);
        break;
    case 5:
        local_4i = (u16)func_0060FCDC(1, 2) <= (u16)func_0060FCDC(2, 4);
        break;
    case 6:
        local_4i = (u16)func_0060FCDC(1, 2) & (u16)func_0060FCDC(2, 4);
        break;
    case 7:
        local_4i = (u16)func_0060FCDC(1, 2) ^ (u16)func_0060FCDC(2, 4);
        break;
    case 8:
        local_4i = (u16)func_0060FCDC(1, 2) | (u16)func_0060FCDC(2, 4);
        break;
    case 9:
        local_4i = (u16)func_0060FCDC(1, 2) & 1 << (u16)func_0060FCDC(2, 4);
        break;
    case 10:
        local_4i = (u16)func_0060FCDC(1, 2) & 1 << (u16)func_0060FCDC(2, 4);
        local_4i = !local_4i;
    }
    return local_4i;
}

/* @draft 0x0061217D ff7 func_0061217D */
void func_0061217D(void)
{
    if (*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) & 2) {
        func_00612273(D_00CB1088->f78);
    } else {
        func_00612273(D_00CB1088->f68);
    }
}

/* @draft 0x006121CD ff7 func_006121CD */
void func_006121CD(void)
{
    if (*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) & 2) {
        func_00612273(D_00CB1088->f80);
    } else {
        func_00612273(D_00CB1088->f70);
    }
}

/* @draft 0x00612220 ff7 func_00612220 */
void func_00612220(void)
{
    if (*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) & 2) {
        func_00612273(D_00CB1088->f84);
    } else {
        func_00612273(D_00CB1088->f74);
    }
}

/* @draft 0x00612273 ff7 func_00612273 */
int func_00612273(u16 arg0)
{
    int unused_8d;
    u16 local_4i;

    local_4i = 0;
    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    local_4i |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) * 256;
    if (arg0 & local_4i) {
        D_00CB23A8[D_00CB2014] += 4;
    } else {
        D_00CB23A8[D_00CB2014] += *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3) + 3;
    }
    return 0;
}

/* @draft 0x00612352 ff7 func_00612352 */
void func_00612352(void)
{
    u8 local_Cb;
    u8 local_8;
    u8 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) >> 5 & 7;
    local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) & 0x1f;
    func_00612712(1, local_4i, local_Cb, local_8);
}

/* @draft 0x006123DA ff7 func_006123DA */
void func_006123DA(void)
{
    u8 local_Cb;
    u8 local_8;
    u8 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) >> 5 & 7;
    local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) & 0x1f;
    func_00612712(2, local_4i, local_Cb, local_8);
}

/* @draft 0x00612462 ff7 func_00612462 */
void func_00612462(void)
{
    u8 local_Cb;
    u8 local_8;
    u8 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) >> 5 & 7;
    local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) & 0x1f;
    func_00612712(3, local_4i, local_Cb, local_8);
}

/* @draft 0x006124EA ff7 func_006124EA */
void func_006124EA(void)
{
    u8 local_10i;
    u8 local_Cd;
    u8 local_8e;
    u8 local_4i;

    local_8e = D_00DB1FCD[*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1)];
    if (local_8e == 255) {
        local_4i = 255;
    } else {
        local_4i = D_00CB2048[local_8e];
    }
    local_10i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) >> 5 & 7;
    local_Cd = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) & 0x1f;
    func_00612712(1, local_4i, local_10i, local_Cd);
}

/* @draft 0x006125A2 ff7 func_006125A2 */
void func_006125A2(void)
{
    u8 local_10i;
    u8 local_Cd;
    u8 local_8e;
    u8 local_4i;

    local_8e = D_00DB1FCD[*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1)];
    if (local_8e == 255) {
        local_4i = 255;
    } else {
        local_4i = D_00CB2048[local_8e];
    }
    local_10i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) >> 5 & 7;
    local_Cd = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) & 0x1f;
    func_00612712(2, local_4i, local_10i, local_Cd);
}

/* @draft 0x0061265A ff7 func_0061265A */
void func_0061265A(void)
{
    u8 local_10i;
    u8 local_Cd;
    u8 local_8e;
    u8 local_4i;

    local_8e = D_00DB1FCD[*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1)];
    if (local_8e == 255) {
        local_4i = 255;
    } else {
        local_4i = D_00CB2048[local_8e];
    }
    local_10i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) >> 5 & 7;
    local_Cd = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) & 0x1f;
    func_00612712(3, local_4i, local_10i, local_Cd);
}

/* WHAT IT DOES: Asks another entity to run a script, in one of the three ways the script language has.
 * HOW: Way 1 asks and goes on whatever happens, way 2 waits until the request is taken, way 3 waits until the script
 *      is done. A request of the priority the entity has now is refused, a less urgent one is stored as a script
 *      waiting at its priority, and a more urgent one starts at once and puts the present place aside.
 * Entry: the way, the entity (255 for none), the priority, the script.
 * Exit: 0 when the asking script goes on, 1 when it has to come back to this opcode. */
/* @implements 0x00612712 ff7 func_00612712 */
int func_00612712(s16 arg0, u8 arg1, u8 arg2, u8 arg3)
{
    s16 local_4i;

    if (arg1 == 255) {
        D_00CB23A8[D_00CB2014] += 3;
        return 0;
    }
    switch (arg0) {
    case 1:
        break;
    case 3:
        if (*(u8 *)((char *)D_00CB2060 + arg1 * 8 + arg2) == D_00CB2014) {
            switch (*(u8 *)((char *)D_00CB2228 + arg1 * 8 + arg2)) {
            case 1:
                return 1;
            case 2:
                *(u8 *)((char *)D_00CB2228 + arg1 * 8 + arg2) = 0;
                *(u8 *)((char *)D_00CB2060 + arg1 * 8 + arg2) = 255;
                D_00CB23A8[D_00CB2014] += 3;
                return 0;
            }
        }
    }
    if (D_00CB21E0[arg1] == arg2) {
        switch (arg0) {
        case 1:
            D_00CB23A8[D_00CB2014] += 3;
            return 0;
        case 2:
        case 3:
            return 1;
        }
    } else if (D_00CB21E0[arg1] < arg2) {
        if (*(u16 *)((char *)D_00CB0D70 + arg1 * 16 + arg2 * 2)) {
            switch (arg0) {
            case 1:
                D_00CB23A8[D_00CB2014] += 3;
                return 0;
            case 2:
            case 3:
                return 1;
            }
        } else {
            local_4i = *(u16 *)((char *)D_00CB0C98 + 6) * 4;
            *(s16 *)((char *)D_00CB0D70 + arg1 * 16 + arg2 * 2) = ((u8 *)D_00CB0C98)[D_00CB0C98->f02 * 8 + arg1 * 64 + arg3 * 2 + local_4i + 32];
            *(s16 *)((char *)D_00CB0D70 + arg1 * 16 + arg2 * 2) |= ((u8 *)D_00CB0C98 + (D_00CB0C98->f02 * 8 + arg1 * 64 + 32) + arg3 * 2)[local_4i + 1] * 256;
            switch (arg0) {
            case 1:
            case 2:
                D_00CB23A8[D_00CB2014] += 3;
                return 0;
            case 3:
                *(u8 *)((char *)D_00CB2060 + arg1 * 8 + arg2) = D_00CB2014;
                *(u8 *)((char *)D_00CB2228 + arg1 * 8 + arg2) = 1;
                return 1;
            }
        }
    } else if (!*(u8 *)((char *)D_00CB2228 + arg1 * 8 + arg2)) {
        *(u8 *)((char *)D_00CB1098 + arg1 * 8 + arg2) = arg3;
        *(s16 *)((char *)D_00CB0D70 + arg1 * 16 + D_00CB21E0[arg1] * 2) = D_00CB23A8[arg1];
        local_4i = *(u16 *)((char *)D_00CB0C98 + 6) * 4;
        D_00CB23A8[arg1] = ((u8 *)D_00CB0C98)[D_00CB0C98->f02 * 8 + arg1 * 64 + arg3 * 2 + local_4i + 32];
        D_00CB23A8[arg1] |= ((u8 *)D_00CB0C98 + (D_00CB0C98->f02 * 8 + arg1 * 64 + 32) + arg3 * 2)[local_4i + 1] * 256;
        D_00CB21E0[arg1] = arg2;
        if (D_00CB1220[arg1] != 255) {
            D_00CB2210[D_00CB1220[arg1]].f63 = 0;
        }
        D_00CB1FB0[arg1] = 0;
        switch (arg0) {
        case 1:
        case 2:
            D_00CB23A8[D_00CB2014] += 3;
            return 0;
        case 3:
            *(u8 *)((char *)D_00CB2060 + arg1 * 8 + arg2) = D_00CB2014;
            *(u8 *)((char *)D_00CB2228 + arg1 * 8 + arg2) = 1;
            return 1;
        }
    }
    return 1;
}

/* @draft 0x00612CAC ff7 func_00612CAC */
int func_00612CAC(void)
{
    if (D_00CB21E0[D_00CB2014] >= 7) {
        return 1;
    }
    if (*(u8 *)((char *)D_00CB2228 + D_00CB2014 * 8 + D_00CB21E0[D_00CB2014]) == 1) {
        *(u8 *)((char *)D_00CB2228 + D_00CB2014 * 8 + D_00CB21E0[D_00CB2014]) = 2;
    }
    do {
        D_00CB21E0[D_00CB2014]++;
        D_00CB23A8[D_00CB2014] = *(s16 *)((char *)D_00CB0D70 + D_00CB2014 * 16 + D_00CB21E0[D_00CB2014] * 2);
        if (D_00CB23A8[D_00CB2014]) {
            break;
        }
    } while (D_00CB21E0[D_00CB2014] < 7);
    *(s16 *)((char *)D_00CB0D70 + D_00CB2014 * 16 + D_00CB21E0[D_00CB2014] * 2) = 0;
    return 0;
}

/* WHAT IT DOES: Opcode that ends the present script and goes on with another one at a given priority.
 * HOW: The argument holds the priority in its upper three bits and the script in its lower five. Every priority that
 *      is passed on the way is marked as done and its waiting place is cleared.
 * Entry: nothing; the argument stands at the entity's script place. Exit: 0. */
/* @implements 0x00612DB7 ff7 func_00612DB7 */
int func_00612DB7(void)
{
    s16 local_Cb;
    s16 local_8;
    s16 local_4i;

    local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1) >> 5 & 7;
    local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1) & 0x1f;
    while (D_00CB21E0[D_00CB2014] < local_Cb - 1 && D_00CB21E0[D_00CB2014] < 7) {
        if (*(u8 *)((char *)D_00CB2228 + D_00CB2014 * 8 + D_00CB21E0[D_00CB2014]) == 1) {
            *(u8 *)((char *)D_00CB2228 + D_00CB2014 * 8 + D_00CB21E0[D_00CB2014]) = 2;
        }
        D_00CB21E0[D_00CB2014]++;
        *(s16 *)((char *)D_00CB0D70 + D_00CB2014 * 16 + D_00CB21E0[D_00CB2014] * 2) = 0;
    }
    *(u8 *)((char *)D_00CB1098 + D_00CB2014 * 8 + local_Cb) = local_8;
    local_4i = *(u16 *)((char *)D_00CB0C98 + 6) * 4;
    D_00CB23A8[D_00CB2014] = ((u8 *)D_00CB0C98)[D_00CB0C98->f02 * 8 + D_00CB2014 * 64 + local_8 * 2 + local_4i + 32];
    D_00CB23A8[D_00CB2014] |= ((u8 *)D_00CB0C98 + (D_00CB0C98->f02 * 8 + D_00CB2014 * 64 + 32) + local_8 * 2)[local_4i + 1] * 256;
    D_00CB21E0[D_00CB2014] = local_Cb;
    return 0;
}

/* @draft 0x00612FA0 ff7 func_00612FA0 */
int func_00612FA0(void)
{
    D_00CB23A8[D_00CB2014] -= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    return 1;
}

/* @draft 0x00612FEA ff7 func_00612FEA */
int func_00612FEA(void)
{
    s16 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    local_4i |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) * 256;
    D_00CB23A8[D_00CB2014] -= local_4i;
    return 1;
}

/* @draft 0x00613066 ff7 func_00613066 */
int func_00613066(void)
{
    D_00CB23A8[D_00CB2014] += *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1) + 1;
    return 0;
}

/* @draft 0x006130B1 ff7 func_006130B1 */
int func_006130B1(void)
{
    u16 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    local_4i |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) * 256;
    D_00CB23A8[D_00CB2014] += local_4i + 1;
    return 0;
}

/* @draft 0x00613134 ff7 func_00613134 */
int func_00613134(void)
{
    switch (D_00CB1088->f01) {
    case 0:
        D_00CB1088->f01 = 1;
        D_00CB1088->f26 = 0;
        D_00CB1088->f02 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
        D_00CB1088->f02 |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) * 256;
        D_00CB1088->f04 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
        D_00CB1088->f04 |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4) * 256;
        D_00CB1088->f06 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 5);
        D_00CB1088->f06 |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 6) * 256;
        D_00CB1088->f22 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 7);
        D_00CB1088->f22 |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 8) * 256;
        D_00CB1088->f24 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 9);
        if (D_00CB1088->f02 == 787) {
            D_00CB1088->f02 = 345;
        }
        return 1;
        break;
    case 1:
        if (D_00CB1088->f26 == 2) {
            D_00CB23A8[D_00CB2014] += 10;
            D_00CB1088->f01 = 0;
            return 0;
            break;
        }
    default:
        return 1;
    }
}

/* @draft 0x00613375 ff7 func_00613375 */
int func_00613375(void)
{
    D_00CB2C84 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00CB2C84 |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) * 256;
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x006133F3 ff7 func_006133F3 */
int func_006133F3(void)
{
    if (D_00CB2C8C == 2) {
        D_00CB23A8[D_00CB2014]++;
        return 0;
    }
    return 1;
}

/* @draft 0x00613430 ff7 func_00613430 */
int func_00613430(void)
{
    switch (D_00CB1088->f01) {
    case 0:
        D_00CB1088->f01 = 12;
        D_00CB1088->f26 = 0;
        D_00CB1088->f02 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
        D_00CB1088->f02 |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) * 256;
        D_00CB1088->f04 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
        D_00CB1088->f04 |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4) * 256;
        D_00CB1088->f06 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 5);
        D_00CB1088->f06 |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 6) * 256;
        D_00CB1088->f22 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 7);
        D_00CB1088->f22 |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 8) * 256;
        D_00CB1088->f24 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 9);
        D_00CB1088->fF2 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 10);
        return 1;
        break;
    case 12:
        if (D_00CB1088->f26 == 2) {
            D_00CB23A8[D_00CB2014] += 11;
            D_00CB1088->f01 = 0;
            return 0;
            break;
        }
    default:
        return 1;
    }
}

/* @draft 0x0061367A ff7 func_0061367A */
int func_0061367A(void)
{
    switch (D_00CB1088->f01) {
    case 0:
        func_00630B5A();
        D_00CB1088->f01 = 2;
        D_00CB1088->f02 = func_0060FCDC(2, 2);
        D_00CB1088->f26 = 0;
        D_00CB0D68 = 1;
        return 1;
        break;
    case 2:
        if (D_00CB1088->f26 == 2) {
            D_00CB23A8[D_00CB2014] += 4;
            D_00CB1088->f01 = 0;
            D_00CB1088->f26 = 0;
            return 0;
            break;
        }
    default:
        return 1;
    }
}

/* @draft 0x0061372D ff7 func_0061372D */
void func_0061372D(void)
{
    int local_4i;

    D_00CF15C8->f00 = 0;
    for (local_4i = 0; local_4i < 6; local_4i++) {
        *(int *)((char *)D_00CF15C8 + local_4i * 4 + 4) = 0;
    }
}

/* @draft 0x00613769 ff7 func_00613769 */
int func_00613769(void)
{
    s16 local_4i;

    func_0061372D();
    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
    D_00CF15C8->f00 = local_4i;
    D_00CF15C8->f04 = func_0060F6C0(1, 5);
    D_00CF15C8->f08 = func_0060FCDC(2, 6);
    D_00CF15C8->f0C = func_0060FCDC(3, 8);
    D_00CF15C8->f10 = func_0060FCDC(4, 10);
    D_00CF15C8->f14 = func_0060FCDC(6, 12);
    func_00736F40(local_4i, D_00CF15C8->f04, D_00CF15C8->f08, D_00CF15C8->f0C, D_00CF15C8->f10, D_00CF15C8->f14, 0, 0, 0);
    D_00CB23A8[D_00CB2014] += 14;
    return 0;
}

/* @draft 0x00613884 ff7 func_00613884 */
int func_00613884(void)
{
    s16 local_4i;

    func_0061372D();
    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
    D_00CF15C8->f00 = local_4i;
    D_00CF15C8->f04 = func_0060FCDC(1, 5);
    D_00CF15C8->f08 = func_0060FCDC(2, 7);
    D_00CF15C8->f0C = func_0060FCDC(3, 9);
    D_00CF15C8->f10 = func_0060FCDC(4, 11);
    D_00CF15C8->f14 = func_0060FCDC(6, 13);
    func_00736F40(local_4i, D_00CF15C8->f04, D_00CF15C8->f08, D_00CF15C8->f0C, D_00CF15C8->f10, D_00CF15C8->f14, 0, 0, 0);
    D_00CB23A8[D_00CB2014] += 15;
    return 0;
}

/* @draft 0x0061399D ff7 func_0061399D */
int func_0061399D(void)
{
    func_0061372D();
    D_00CF15C8->f00 = 32;
    D_00CF15C8->f04 = func_0060F6C0(2, 4);
    D_00CF15C8->f08 = func_0060FCDC(1, 2);
    func_00736F40(D_00CF15C8->f00, D_00CF15C8->f04, D_00CF15C8->f08, 0, 0, 0, 0, 0, 0);
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x00613A38 ff7 func_00613A38 */
void func_00613A38(void)
{
    func_0061372D();
    D_00CF15C8->f00 = 16;
    func_00613B13();
}

/* @draft 0x00613A51 ff7 func_00613A51 */
void func_00613A51(void)
{
    func_0061372D();
    D_00CF15C8->f00 = 20;
    func_00613B13();
}

/* @draft 0x00613A6A ff7 func_00613A6A */
void func_00613A6A(void)
{
    func_0061372D();
    D_00CF15C8->f00 = 21;
    func_00613B13();
}

/* @draft 0x00613A83 ff7 func_00613A83 */
int func_00613A83(void)
{
    int local_4i;

    func_0061372D();
    D_00CF15C8->f00 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
    D_00CF15C8->f08 = func_0060FCDC(3, 4);
    D_00CF15C8->f0C = func_0060FCDC(4, 6);
    local_4i = func_00613B13();
    D_00CB23A8[D_00CB2014] += 6;
    return local_4i;
}

/* @draft 0x00613B13 ff7 func_00613B13 */
int func_00613B13(void)
{
    S_00613B13_mC *local_Cb;
    s16 local_8;
    int local_4i;

    if (!D_00CB1070) {
        local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
        local_4i = func_00613C4B(local_8);
        local_Cb = (S_00613B13_mC *)((int)D_00CB0C98 + local_4i);
        local_8 = local_Cb->f04 - 1;
        D_00CF15C8->f04 = local_8;
        D_00CB1088->f48 = local_8;
        D_00CF0958 = D_00CB1088->f48;
        if (D_00CF0B18 == 778 && local_8 == 10) {
            D_00CB23A8[D_00CB2014] += 2;
            return 0;
        }
        if (D_00CF0B18 != 116) {
            func_00736F40(D_00CF15C8->f00, D_00CF15C8->f04, D_00CF15C8->f08, D_00CF15C8->f0C, 0, 0, 0, 0, 0);
        }
    }
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* WHAT IT DOES: Returns the offset of one of the extra blocks of the field's script file.
 * HOW: The table of offsets stands behind the entities' names, four bytes each, lowest byte first.
 * Entry: the block's number. Exit: its offset. */
/* @implements 0x00613C4B ff7 func_00613C4B */
int func_00613C4B(s16 arg0)
{
    int local_4i;

    local_4i = ((ScriptFile *)D_00CB0C98)->names[D_00CB0C98->f02 * 8 + arg0 * 4];
    local_4i |= ((ScriptFile *)D_00CB0C98)->names[D_00CB0C98->f02 * 8 + arg0 * 4 + 1] * 256;
    local_4i |= ((ScriptFile *)D_00CB0C98)->names[D_00CB0C98->f02 * 8 + arg0 * 4 + 2] << 16;
    local_4i |= ((ScriptFile *)D_00CB0C98)->names[D_00CB0C98->f02 * 8 + arg0 * 4 + 3] << 24;
    return local_4i;
}

/* @draft 0x00613CEE ff7 func_00613CEE */
int func_00613CEE(void)
{
    S_00613CEE_mC *local_Cb;
    s16 local_8;
    int local_4i;

    if (!D_00CB1070) {
        local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
        local_4i = func_00613C4B(local_8);
        local_Cb = (S_00613CEE_mC *)((int)D_00CB0C98 + local_4i);
        local_8 = local_Cb->f04 - 1;
        D_00CB1088->f44 = local_8;
    } else {
        D_00CB1088->f44 = 0;
    }
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x00613D8F ff7 func_00613D8F */
int func_00613D8F(void)
{
    S_00613D8F_mC *local_Cb;
    s16 local_8;
    int local_4i;

    if (!D_00CB1070) {
        local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
        local_4i = func_00613C4B(local_8);
        local_Cb = (S_00613D8F_mC *)((int)D_00CB0C98 + local_4i);
        local_8 = local_Cb->f04 - 1;
        D_00CB1088->f48 = local_8;
        D_00CF0958 = D_00CB1088->f48;
    } else {
        D_00CB1088->f48 = 0;
    }
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x00613E3F ff7 func_00613E3F */
int func_00613E3F(void)
{
    s16 local_8a;
    int unused_4m;

    switch (D_00CB1088->f01) {
    case 0:
        D_00CB1088->f01 = 9;
        D_00CB1088->f02 = 1;
        D_00CB1088->f26 = 0;
        D_00CB0D68 = 1;
        local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
        if (D_00CF115C) {
            if (D_00CF0B18 == 154) {
                local_8a = 1;
            }
            D_00CB1FA0 = func_0063A9E8((s16 *)D_00CF115C, local_8a - 1);
        }
        return 1;
        break;
    default:
        if (D_00CB1088->f01 == 9 && D_00CB1088->f26 == 2) {
            D_00CB1088->f01 = 0;
            D_00CB1088->f26 = 0;
            D_00CB23A8[D_00CB2014] += 2;
            return 0;
            break;
        }
        return 1;
    }
}

/* @draft 0x00613F49 ff7 func_00613F49 */
int func_00613F49(void)
{
    D_00CB1070 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x00613F93 ff7 func_00613F93 */
int func_00613F93(void)
{
    D_00CB1088->f3A = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x00613FE1 ff7 func_00613FE1 */
int func_00613FE1(void)
{
    D_00CB1088->f37 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x0061402F ff7 func_0061402F */
int func_0061402F(void)
{
    switch (D_00CB1088->f01) {
    case 0:
        D_00CB1088->f01 = 13;
        D_00DB21C4 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
        return 1;
        break;
    case 13:
        if (D_00CB1088->f26 == 2) {
            D_00CB1088->f01 = 0;
            D_00CB23A8[D_00CB2014] += 2;
            return 0;
            break;
        }
    default:
        return 1;
    }
}

/* @draft 0x006140C5 ff7 func_006140C5 */
int func_006140C5(void)
{
    D_00CB1088->f32 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00CB1ABC = D_00CB1088->f32;
    if (!D_00CB1ABC) {
        D_00CB2030[D_00CB1088->f2A] = 0;
    }
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x0061413C ff7 func_0061413C */
int func_0061413C(void)
{
    D_00CB1088->f3B = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x0061418A ff7 func_0061418A */
int func_0061418A(void)
{
    D_00CB1088->f38 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x006141D8 ff7 func_006141D8 */
int func_006141D8(void)
{
    D_00CB1088->f39 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x00614226 ff7 func_00614226 */
int func_00614226(void)
{
    D_00CB1088->f01 = 26;
    D_00CB1088->f26 = 0;
    return 1;
}

/* @draft 0x00614245 ff7 func_00614245 */
int func_00614245(void)
{
    u8 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    if (D_00CB1220[local_4i] != 255) {
        D_00CB1088->f2A = D_00CB1220[local_4i];
    }
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x006142C3 ff7 func_006142C3 */
int func_006142C3(void)
{
    D_00CB1220[D_00CB2014] = D_00CB1F48;
    D_00CB1F48++;
    D_00CB2210[D_00CB1220[D_00CB2014]].f6C = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00CB2210[D_00CB1220[D_00CB2014]].f62 = 1;
    D_00CB2210[D_00CB1220[D_00CB2014]].f5D = D_00CB2014;
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x00614394 ff7 func_00614394 */
int func_00614394(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        D_00CB1F28[D_00CB1220[D_00CB2014]] = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
        D_00CB0C70[D_00CB1220[D_00CB2014]] = D_00CB2410[D_00CB1220[D_00CB2014]] / *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
        if (D_00CB2030[D_00CB1220[D_00CB2014]] == 3) {
            D_00CB2030[D_00CB1220[D_00CB2014]] = 0;
        }
    }
    D_00CB23A8[D_00CB2014] += 3;
    return 1;
}

/* @draft 0x00614495 ff7 func_00614495 */
int func_00614495(void)
{
    switch (*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3)) {
    case 0:
        D_00CB1088->f2C = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
        break;
    case 1:
        D_00CB1088->f2E = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
        break;
    case 2:
        D_00CB1088->f30 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    }
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x0061456D ff7 func_0061456D */
void func_0061456D(void)
{
    D_00CB2210[D_00CB1220[D_00CB2014]].f64 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00CB2210[D_00CB1220[D_00CB2014]].f66 = D_00CB2410[D_00CB1220[D_00CB2014]] / *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    if (D_00CF0DE8) {
        if (*(int *)((char *)D_00CF0DE8 + D_00CB1220[D_00CB2014] * 400 + D_00CB2210[D_00CB1220[D_00CB2014]].f64 * 4 + 36) > 1 && *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) > 1) {
            D_00CB2210[D_00CB1220[D_00CB2014]].f66 *= *(s16 *)((char *)D_00CF0DE8 + D_00CB1220[D_00CB2014] * 400 + D_00CB2210[D_00CB1220[D_00CB2014]].f64 * 4 + 36);
        }
        D_00CB2210[D_00CB1220[D_00CB2014]].f68 = 0;
        func_00638B1B((S_0063E1EB_m184 *)((int)D_00CF0DE8 + D_00CB1220[D_00CB2014] * 400), D_00CB2210[D_00CB1220[D_00CB2014]].f64);
        D_00CB2210[D_00CB1220[D_00CB2014]].f6A = D_00CF0DE8[D_00CB1220[D_00CB2014]].f178->f08 - 1;
    }
}

/* @draft 0x006147BA ff7 func_006147BA */
int func_006147BA(void)
{
    if (D_00CB1220[D_00CB2014] == 255) {
        D_00CB23A8[D_00CB2014] += 3;
        return 0;
    }
    switch (D_00CB2030[D_00CB1220[D_00CB2014]]) {
    case 0:
    case 1:
    case 3:
        func_0061456D();
        if (D_00CB1F40 == 174) {
            D_00CB2030[D_00CB1220[D_00CB2014]] = 5;
            D_00CB23A8[D_00CB2014] += 3;
            return 0;
        }
        D_00CB2030[D_00CB1220[D_00CB2014]] = 2;
        break;
    case 4:
        if (D_00CF093C) {
            D_00CB2030[D_00CB1220[D_00CB2014]] = 3;
        } else {
            D_00CB2030[D_00CB1220[D_00CB2014]] = 0;
        }
        D_00CB23A8[D_00CB2014] += 3;
        return 0;
    }
    return 1;
}

/* @draft 0x00614915 ff7 func_00614915 */
int func_00614915(void)
{
    if (D_00CB1220[D_00CB2014] == 255) {
        D_00CB23A8[D_00CB2014] += 3;
        return 0;
    }
    switch (D_00CB2030[D_00CB1220[D_00CB2014]]) {
    case 0:
    case 1:
    case 3:
        func_0061456D();
        if (D_00CB1F40 == 175) {
            D_00CB2030[D_00CB1220[D_00CB2014]] = 6;
            D_00CB23A8[D_00CB2014] += 3;
            return 0;
        }
        D_00CB2030[D_00CB1220[D_00CB2014]] = 2;
        break;
    case 4:
        D_00CB2030[D_00CB1220[D_00CB2014]] = 3;
        D_00CB23A8[D_00CB2014] += 3;
        return 0;
    }
    return 1;
}

/* @draft 0x00614A4E ff7 func_00614A4E */
int func_00614A4E(void)
{
    s16 local_Cb;
    s16 local_8;
    s16 local_4i;

    if (D_00CB1220[D_00CB2014] == 255) {
        D_00CB23A8[D_00CB2014] += 5;
        return 0;
    }
    switch (D_00CB2030[D_00CB1220[D_00CB2014]]) {
    case 0:
    case 1:
    case 3:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
        D_00CB2210[D_00CB1220[D_00CB2014]].f64 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
        D_00CB2210[D_00CB1220[D_00CB2014]].f66 = D_00CB2410[D_00CB1220[D_00CB2014]] / local_Cb;
        D_00CB2210[D_00CB1220[D_00CB2014]].f68 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) / local_Cb * 16;
        if (D_00CF0DE8) {
            func_00638B1B((S_0063E1EB_m184 *)((int)D_00CF0DE8 + D_00CB1220[D_00CB2014] * 400), D_00CB2210[D_00CB1220[D_00CB2014]].f64);
            D_00CB2210[D_00CB1220[D_00CB2014]].f6A = D_00CF0DE8[D_00CB1220[D_00CB2014]].f178->f08 - 1;
            local_4i = D_00CF0DE8[D_00CB1220[D_00CB2014]].f178->f08 - 1;
        }
        local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3) / local_Cb;
        if (local_8 > local_4i) {
            D_00CB2210[D_00CB1220[D_00CB2014]].f6A = local_4i;
        } else {
            D_00CB2210[D_00CB1220[D_00CB2014]].f6A = local_8;
        }
        if (D_00CB1F40 == 176) {
            D_00CB2030[D_00CB1220[D_00CB2014]] = 5;
            D_00CB23A8[D_00CB2014] += 5;
            return 0;
        }
        D_00CB2030[D_00CB1220[D_00CB2014]] = 2;
        break;
    case 4:
        D_00CB2030[D_00CB1220[D_00CB2014]] = 0;
        D_00CB23A8[D_00CB2014] += 5;
        return 0;
    }
    return 1;
}

/* @draft 0x00614DAE ff7 func_00614DAE */
int func_00614DAE(void)
{
    s16 local_Cb;
    s16 local_8;
    s16 local_4i;

    if (D_00CB1220[D_00CB2014] == 255) {
        D_00CB23A8[D_00CB2014] += 5;
        return 0;
    }
    switch (D_00CB2030[D_00CB1220[D_00CB2014]]) {
    case 0:
    case 1:
    case 3:
        local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
        D_00CB2210[D_00CB1220[D_00CB2014]].f64 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
        D_00CB2210[D_00CB1220[D_00CB2014]].f66 = D_00CB2410[D_00CB1220[D_00CB2014]] / local_Cb;
        D_00CB2210[D_00CB1220[D_00CB2014]].f68 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) * 16;
        if (D_00CF0DE8) {
            func_00638B1B((S_0063E1EB_m184 *)((int)D_00CF0DE8 + D_00CB1220[D_00CB2014] * 400), D_00CB2210[D_00CB1220[D_00CB2014]].f64);
            D_00CB2210[D_00CB1220[D_00CB2014]].f6A = D_00CF0DE8[D_00CB1220[D_00CB2014]].f178->f08 - 1;
            local_4i = D_00CF0DE8[D_00CB1220[D_00CB2014]].f178->f08 - 1;
        }
        local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3) / local_Cb;
        if (local_8 > local_4i) {
            D_00CB2210[D_00CB1220[D_00CB2014]].f6A = local_4i;
        } else {
            D_00CB2210[D_00CB1220[D_00CB2014]].f6A = local_8;
        }
        if (D_00CB1F40 == 177) {
            D_00CB2030[D_00CB1220[D_00CB2014]] = 6;
            D_00CB23A8[D_00CB2014] += 5;
            return 0;
        }
        D_00CB2030[D_00CB1220[D_00CB2014]] = 2;
        break;
    case 4:
        D_00CB2030[D_00CB1220[D_00CB2014]] = 3;
        D_00CB23A8[D_00CB2014] += 5;
        return 0;
    }
    return 1;
}

/* @draft 0x0061510D ff7 func_0061510D */
int func_0061510D(void)
{
    if (D_00CB1220[D_00CB2014] == 255) {
        D_00CB23A8[D_00CB2014]++;
        return 0;
    }
    switch (D_00CB2030[D_00CB1220[D_00CB2014]]) {
    case 2:
    case 5:
    case 6:
        break;
    case 4:
        D_00CB2030[D_00CB1220[D_00CB2014]] = 0;
    default:
        D_00CB23A8[D_00CB2014]++;
        return 0;
    }
    return 1;
}

/* @draft 0x006151E1 ff7 func_006151E1 */
int func_006151E1(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        D_00CB2210[D_00CB1220[D_00CB2014]].f6A = D_00CB2210[D_00CB1220[D_00CB2014]].f68 >> 4;
        D_00CB2030[D_00CB1220[D_00CB2014]] = 3;
    }
    D_00CB23A8[D_00CB2014]++;
    return 0;
}

/* @draft 0x0061527C ff7 func_0061527C */
int func_0061527C(void)
{
    if (D_00CB1220[D_00CB2014] == 255) {
        D_00CB23A8[D_00CB2014] += 6;
        return 0;
    }
    D_00CB2210[D_00CB1220[D_00CB2014]].f6E = 0;
    D_00CB2210[D_00CB1220[D_00CB2014]].f37 = 0;
    D_00CB2210[D_00CB1220[D_00CB2014]].f7C = func_0060FCDC(1, 2) << 12;
    D_00CB2210[D_00CB1220[D_00CB2014]].f80 = func_0060FCDC(2, 4) << 12;
    if (D_00CB2210[D_00CB1220[D_00CB2014]].f76 > D_00CB1088->f10 * 0x600 / 512) {
        if (D_00CB2210[D_00CB1220[D_00CB2014]].f64 != 2) {
            D_00CB2210[D_00CB1220[D_00CB2014]].f64 = 2;
            D_00CB2210[D_00CB1220[D_00CB2014]].f66 = 16;
            D_00CB2210[D_00CB1220[D_00CB2014]].f68 = 0;
            if (D_00CF0DE8) {
                func_00638B1B((S_0063E1EB_m184 *)((int)D_00CF0DE8 + D_00CB1220[D_00CB2014] * 400), D_00CB2210[D_00CB1220[D_00CB2014]].f64);
                D_00CB2210[D_00CB1220[D_00CB2014]].f6A = D_00CF0DE8[D_00CB1220[D_00CB2014]].f178->f08 - 1;
            }
        }
    } else if (D_00CB2210[D_00CB1220[D_00CB2014]].f64 != 1) {
        D_00CB2210[D_00CB1220[D_00CB2014]].f64 = 1;
        D_00CB2210[D_00CB1220[D_00CB2014]].f66 = 16;
        D_00CB2210[D_00CB1220[D_00CB2014]].f68 = 0;
        if (D_00CF0DE8) {
            func_00638B1B((S_0063E1EB_m184 *)((int)D_00CF0DE8 + D_00CB1220[D_00CB2014] * 400), D_00CB2210[D_00CB1220[D_00CB2014]].f64);
            D_00CB2210[D_00CB1220[D_00CB2014]].f6A = D_00CF0DE8[D_00CB1220[D_00CB2014]].f178->f08 - 1;
        }
    }
    D_00CB2030[D_00CB1220[D_00CB2014]] = 1;
    if (D_00CB2210[D_00CB1220[D_00CB2014]].f63 == 1) {
        switch (D_00CB2210[D_00CB1220[D_00CB2014]].f70) {
        case 1:
            return 1;
        case 2:
            D_00CB2210[D_00CB1220[D_00CB2014]].f63 = 0;
            D_00CB2210[D_00CB1220[D_00CB2014]].f70 = 0;
            D_00CB2030[D_00CB1220[D_00CB2014]] = 0;
            D_00CB23A8[D_00CB2014] += 6;
            return 0;
        }
    }
    D_00CB2210[D_00CB1220[D_00CB2014]].f63 = 1;
    D_00CB2210[D_00CB1220[D_00CB2014]].f70 = 0;
    return 1;
}

/* @draft 0x00615758 ff7 func_00615758 */
int func_00615758(void)
{
    if (D_00CB1220[D_00CB2014] == 255) {
        D_00CB23A8[D_00CB2014] += 6;
        return 0;
    }
    D_00CB2210[D_00CB1220[D_00CB2014]].f6E = 0;
    D_00CB2210[D_00CB1220[D_00CB2014]].f37 = 0;
    D_00CB2210[D_00CB1220[D_00CB2014]].f7C = func_0060FCDC(1, 2) << 12;
    D_00CB2210[D_00CB1220[D_00CB2014]].f80 = func_0060FCDC(2, 4) << 12;
    if (D_00CB2210[D_00CB1220[D_00CB2014]].f63 == 1) {
        switch (D_00CB2210[D_00CB1220[D_00CB2014]].f70) {
        case 1:
            return 1;
        case 2:
            D_00CB2210[D_00CB1220[D_00CB2014]].f63 = 0;
            D_00CB2210[D_00CB1220[D_00CB2014]].f70 = 0;
            D_00CB23A8[D_00CB2014] += 6;
            return 0;
        }
    }
    D_00CB2210[D_00CB1220[D_00CB2014]].f63 = 1;
    D_00CB2210[D_00CB1220[D_00CB2014]].f70 = 0;
    return 1;
}

/* @draft 0x00615964 ff7 func_00615964 */
int func_00615964(void)
{
    if (D_00CB1220[D_00CB2014] == 255) {
        D_00CB23A8[D_00CB2014] += 6;
        return 0;
    }
    D_00CB2210[D_00CB1220[D_00CB2014]].f6E = 0;
    D_00CB2210[D_00CB1220[D_00CB2014]].f37 = 1;
    D_00CB2210[D_00CB1220[D_00CB2014]].f7C = func_0060FCDC(1, 2) << 12;
    D_00CB2210[D_00CB1220[D_00CB2014]].f80 = func_0060FCDC(2, 4) << 12;
    if (D_00CB2210[D_00CB1220[D_00CB2014]].f63 == 1) {
        switch (D_00CB2210[D_00CB1220[D_00CB2014]].f70) {
        case 1:
            return 1;
        case 2:
            D_00CB2210[D_00CB1220[D_00CB2014]].f37 = 0;
            D_00CB2210[D_00CB1220[D_00CB2014]].f63 = 0;
            D_00CB2210[D_00CB1220[D_00CB2014]].f70 = 0;
            D_00CB23A8[D_00CB2014] += 6;
            return 0;
        }
    }
    D_00CB2210[D_00CB1220[D_00CB2014]].f63 = 1;
    D_00CB2210[D_00CB1220[D_00CB2014]].f70 = 0;
    return 1;
}

/* @draft 0x00615B94 ff7 func_00615B94 */
int func_00615B94(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        D_00CB2210[D_00CB1220[D_00CB2014]].f37 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    }
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x00615C13 ff7 func_00615C13 */
int func_00615C13(void)
{
    if (D_00CB1220[D_00CB2014] == 255) {
        D_00CB23A8[D_00CB2014] += 11;
        return 0;
    }
    if (D_00CB2210[D_00CB1220[D_00CB2014]].f63 == 3) {
        switch (D_00CB2210[D_00CB1220[D_00CB2014]].f70) {
        case 1:
            return 1;
        case 2:
            D_00CB2210[D_00CB1220[D_00CB2014]].f63 = 0;
            D_00CB2210[D_00CB1220[D_00CB2014]].f70 = 0;
            D_00CB23A8[D_00CB2014] += 11;
            return 0;
        }
    }
    D_00CB2210[D_00CB1220[D_00CB2014]].f63 = 3;
    D_00CB2210[D_00CB1220[D_00CB2014]].f70 = 0;
    D_00CB2210[D_00CB1220[D_00CB2014]].f7C = func_0060FCDC(1, 3) << 12;
    D_00CB2210[D_00CB1220[D_00CB2014]].f80 = func_0060FCDC(2, 5) << 12;
    D_00CB2210[D_00CB1220[D_00CB2014]].f7A = func_0060FCDC(3, 7);
    D_00CB2210[D_00CB1220[D_00CB2014]].f30 = func_0060FCDC(4, 9);
    return 1;
}

/* @draft 0x00615E36 ff7 func_00615E36 */
int func_00615E36(void)
{
    if (D_00CB1220[D_00CB2014] == 255) {
        D_00CB23A8[D_00CB2014] += 15;
        return 0;
    }
    switch (D_00CB2210[D_00CB1220[D_00CB2014]].f63) {
    case 4:
    case 5:
        switch (D_00CB2210[D_00CB1220[D_00CB2014]].f70) {
        case 1:
            return 1;
        case 2:
            D_00CB2210[D_00CB1220[D_00CB2014]].f63 = 0;
            D_00CB2210[D_00CB1220[D_00CB2014]].f70 = 0;
            D_00CB23A8[D_00CB2014] += 15;
            return 0;
        }
    }
    switch (*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 11)) {
    case 0:
        D_00CB2210[D_00CB1220[D_00CB2014]].f63 = 4;
        D_00CB2210[D_00CB1220[D_00CB2014]].f6E = 0;
        break;
    case 1:
        D_00CB2210[D_00CB1220[D_00CB2014]].f63 = 4;
        D_00CB2210[D_00CB1220[D_00CB2014]].f6E = 1;
        break;
    case 2:
        D_00CB2210[D_00CB1220[D_00CB2014]].f63 = 5;
        D_00CB2210[D_00CB1220[D_00CB2014]].f6E = 0;
        break;
    case 3:
        D_00CB2210[D_00CB1220[D_00CB2014]].f63 = 5;
        D_00CB2210[D_00CB1220[D_00CB2014]].f6E = 1;
    }
    D_00CB2210[D_00CB1220[D_00CB2014]].f70 = 0;
    D_00CB2210[D_00CB1220[D_00CB2014]].f7C = func_0060FCDC(1, 3) << 12;
    D_00CB2210[D_00CB1220[D_00CB2014]].f80 = func_0060FCDC(2, 5) << 12;
    D_00CB2210[D_00CB1220[D_00CB2014]].f84 = func_0060FCDC(3, 7) << 12;
    D_00CB2210[D_00CB1220[D_00CB2014]].f7A = func_0060FCDC(4, 9);
    D_00CB2210[D_00CB1220[D_00CB2014]].f64 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 12);
    D_00CB2210[D_00CB1220[D_00CB2014]].f66 = D_00CB2410[D_00CB1220[D_00CB2014]] / *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 14);
    D_00CB2210[D_00CB1220[D_00CB2014]].f68 = 0;
    if (D_00CF0DE8) {
        func_00638B1B((S_0063E1EB_m184 *)((int)D_00CF0DE8 + D_00CB1220[D_00CB2014] * 400), D_00CB2210[D_00CB1220[D_00CB2014]].f64);
        D_00CB2210[D_00CB1220[D_00CB2014]].f6A = D_00CF0DE8[D_00CB1220[D_00CB2014]].f178->f08 - 1;
    }
    D_00CB2030[D_00CB1220[D_00CB2014]] = 0;
    D_00CB2210[D_00CB1220[D_00CB2014]].f38 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 13);
    return 1;
}

/* @draft 0x00616350 ff7 func_00616350 */
void func_00616350(void)
{
    u8 local_8a;
    u8 local_4i;

    local_8a = D_00DB1FCD[*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1)];
    if (local_8a == 255) {
        local_4i = 255;
    } else {
        local_4i = D_00CB2048[local_8a];
    }
    func_006163E6(local_4i);
}

/* @draft 0x006163B4 ff7 func_006163B4 */
void func_006163B4(void)
{
    u8 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    func_006163E6(local_4i);
}

/* @draft 0x006163E6 ff7 func_006163E6 */
int func_006163E6(u8 arg0)
{
    if (D_00CB1220[D_00CB2014] == 255 || D_00CB1220[arg0] == 255) {
        D_00CB23A8[D_00CB2014] += 2;
        return 0;
    }
    D_00CB2210[D_00CB1220[D_00CB2014]].f6E = D_00CB2210[D_00CB1220[arg0]].f72;
    D_00CB2210[D_00CB1220[D_00CB2014]].f37 = 0;
    D_00CB2210[D_00CB1220[D_00CB2014]].f7C = D_00CB2210[D_00CB1220[arg0]].f0C;
    D_00CB2210[D_00CB1220[D_00CB2014]].f80 = D_00CB2210[D_00CB1220[arg0]].f10;
    if (D_00CB2210[D_00CB1220[D_00CB2014]].f63 == 1) {
        switch (D_00CB2210[D_00CB1220[D_00CB2014]].f70) {
        case 1:
            if (D_00CB2210[D_00CB1220[D_00CB2014]].f76 > D_00CB1088->f10 * 0x600 / 512) {
                if (D_00CB2210[D_00CB1220[D_00CB2014]].f64 != 2) {
                    D_00CB2210[D_00CB1220[D_00CB2014]].f64 = 2;
                    D_00CB2210[D_00CB1220[D_00CB2014]].f66 = 16;
                    D_00CB2210[D_00CB1220[D_00CB2014]].f68 = 0;
                    if (D_00CF0DE8) {
                        func_00638B1B((S_0063E1EB_m184 *)((int)D_00CF0DE8 + D_00CB1220[D_00CB2014] * 400), D_00CB2210[D_00CB1220[D_00CB2014]].f64);
                        D_00CB2210[D_00CB1220[D_00CB2014]].f6A = D_00CF0DE8[D_00CB1220[D_00CB2014]].f178->f08 - 1;
                    }
                }
            } else if (D_00CB2210[D_00CB1220[D_00CB2014]].f64 != 1) {
                D_00CB2210[D_00CB1220[D_00CB2014]].f64 = 1;
                D_00CB2210[D_00CB1220[D_00CB2014]].f66 = 16;
                D_00CB2210[D_00CB1220[D_00CB2014]].f68 = 0;
                if (D_00CF0DE8) {
                    func_00638B1B((S_0063E1EB_m184 *)((int)D_00CF0DE8 + D_00CB1220[D_00CB2014] * 400), D_00CB2210[D_00CB1220[D_00CB2014]].f64);
                    D_00CB2210[D_00CB1220[D_00CB2014]].f6A = D_00CF0DE8[D_00CB1220[D_00CB2014]].f178->f08 - 1;
                }
            }
            D_00CB2030[D_00CB1220[D_00CB2014]] = 1;
            return 1;
        case 2:
            D_00CB2210[D_00CB1220[D_00CB2014]].f63 = 0;
            D_00CB2030[D_00CB1220[D_00CB2014]] = 0;
            D_00CB23A8[D_00CB2014] += 2;
            return 0;
        }
    }
    D_00CB2210[D_00CB1220[D_00CB2014]].f63 = 1;
    D_00CB2210[D_00CB1220[D_00CB2014]].f70 = 0;
    return 1;
}

/* @draft 0x006168FA ff7 func_006168FA */
void func_006168FA(void)
{
    u8 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    func_00616994(local_4i);
}

/* @draft 0x0061692E ff7 func_0061692E */
void func_0061692E(void)
{
    u8 local_8a;
    u8 local_4i;

    local_8a = D_00DB1FCD[*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1)];
    if (local_8a == 255) {
        local_4i = 255;
    } else {
        local_4i = D_00CB2048[local_8a];
    }
    func_00616994(local_4i);
}

/* @draft 0x00616994 ff7 func_00616994 */
int func_00616994(s16 arg0)
{
    int local_24;
    int local_20f;
    int unused_1Cc[2];
    int local_14c;
    int local_10a;
    int local_Cj;
    int unused_8l[2];

    if (D_00CB1220[D_00CB2014] == 255 || D_00CB1220[arg0] == 255) {
        D_00CB23A8[D_00CB2014] += 2;
        return 0;
    }
    func_00649600((S_00649600_8 *)(int)&local_10a, D_00CB2210[D_00CB1220[D_00CB2014]].f0C >> 12, D_00CB2210[D_00CB1220[D_00CB2014]].f10 >> 12, D_00CB2210[D_00CB1220[D_00CB2014]].f14 >> 12);
    func_00649600((S_00649600_8 *)(int)&local_24, D_00CB2210[D_00CB1220[arg0]].f0C >> 12, D_00CB2210[D_00CB1220[arg0]].f10 >> 12, D_00CB2210[D_00CB1220[arg0]].f14 >> 12);
    if (local_10a == local_24 && local_Cj == local_20f) {
        local_10a++;
    }
    D_00CB2210[D_00CB1220[D_00CB2014]].f38 = func_00636485((S_006377E9_C *)(int)&local_10a, (S_006377E9_10 *)(int)&local_24, (int *)(int)&local_14c);
    D_00CB2210[D_00CB1220[D_00CB2014]].f3B = 0;
    D_00CB2210[D_00CB1220[D_00CB2014]].f3A = 0;
    D_00CB23A8[D_00CB2014] += 2;
    return 1;
}

/* @draft 0x00616B8B ff7 func_00616B8B */
void func_00616B8B(void)
{
    u8 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    func_00616C25(local_4i);
}

/* @draft 0x00616BBF ff7 func_00616BBF */
void func_00616BBF(void)
{
    u8 local_8a;
    u8 local_4i;

    local_8a = D_00DB1FCD[*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1)];
    if (local_8a == 255) {
        local_4i = 255;
    } else {
        local_4i = D_00CB2048[local_8a];
    }
    func_00616C25(local_4i);
}

/* @draft 0x00616C25 ff7 func_00616C25 */
int func_00616C25(s16 arg0)
{
    s16 local_28k;
    int local_24i;
    int local_20g;
    int unused_1Cb[2];
    int local_14c;
    int local_10a;
    int local_Cj;
    int unused_8l[2];

    if (D_00CB1220[D_00CB2014] == 255 || D_00CB1220[arg0] == 255) {
        D_00CB23A8[D_00CB2014] += 4;
        return 0;
    }
    switch (D_00CB2210[D_00CB1220[D_00CB2014]].f3B) {
    case 3:
        D_00CB2210[D_00CB1220[D_00CB2014]].f3B = 0;
        D_00CB2210[D_00CB1220[D_00CB2014]].f3A = 0;
        D_00CB2210[D_00CB1220[D_00CB2014]].f39 = 0;
        D_00CB23A8[D_00CB2014] += 4;
        return 0;
        break;
    default:
        if (!D_00CB2210[D_00CB1220[D_00CB2014]].f3A || (D_00CB2210[D_00CB1220[D_00CB2014]].f3B != 2 || D_00CB2210[D_00CB1220[D_00CB2014]].f39 != *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2))) {
            D_00CB2210[D_00CB1220[D_00CB2014]].f3C = D_00CB2210[D_00CB1220[D_00CB2014]].f38;
            D_00CB2210[D_00CB1220[D_00CB2014]].f3B = 2;
            D_00CB2210[D_00CB1220[D_00CB2014]].f39 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
            func_00649600((S_00649600_8 *)(int)&local_10a, D_00CB2210[D_00CB1220[D_00CB2014]].f0C >> 12, D_00CB2210[D_00CB1220[D_00CB2014]].f10 >> 12, D_00CB2210[D_00CB1220[D_00CB2014]].f14 >> 12);
            func_00649600((S_00649600_8 *)(int)&local_24i, D_00CB2210[D_00CB1220[arg0]].f0C >> 12, D_00CB2210[D_00CB1220[arg0]].f10 >> 12, D_00CB2210[D_00CB1220[arg0]].f14 >> 12);
            if (local_10a == local_24i && local_Cj == local_20g) {
                local_10a++;
            }
            D_00CB2210[D_00CB1220[D_00CB2014]].f3E = func_00636485((S_006377E9_C *)(int)&local_10a, (S_006377E9_10 *)(int)&local_24i, (int *)(int)&local_14c) & 0xff & 0xff;
            switch (*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3)) {
            case 2:
                local_28k = D_00CB2210[D_00CB1220[D_00CB2014]].f3E - D_00CB2210[D_00CB1220[D_00CB2014]].f3C;
                if (local_28k < 0) {
                    local_28k ^= 0xffff;
                    local_28k++;
                }
                if (local_28k > 128) {
                    if (D_00CB2210[D_00CB1220[D_00CB2014]].f3E > D_00CB2210[D_00CB1220[D_00CB2014]].f3C) {
                        D_00CB2210[D_00CB1220[D_00CB2014]].f3E += 0xff00;
                    } else {
                        D_00CB2210[D_00CB1220[D_00CB2014]].f3E += 256;
                    }
                }
                break;
            case 1:
                if (D_00CB2210[D_00CB1220[D_00CB2014]].f38 < D_00CB2210[D_00CB1220[D_00CB2014]].f3E) {
                    D_00CB2210[D_00CB1220[D_00CB2014]].f3E += 0xff00;
                }
                break;
            case 0:
                if (D_00CB2210[D_00CB1220[D_00CB2014]].f38 > D_00CB2210[D_00CB1220[D_00CB2014]].f3E) {
                    D_00CB2210[D_00CB1220[D_00CB2014]].f3E += 256;
                }
            }
        }
        return 1;
    }
}

/* @draft 0x00617258 ff7 func_00617258 */
int func_00617258(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        D_00CB2210[D_00CB1220[D_00CB2014]].f5A = 0;
        D_00CB2210[D_00CB1220[D_00CB2014]].f58 = func_0060FCDC(4, 10);
        D_00CB2210[D_00CB1220[D_00CB2014]].f46 = func_0060FCDC(1, 4);
        D_00CB2210[D_00CB1220[D_00CB2014]].f4E = func_0060FCDC(2, 6);
        D_00CB2210[D_00CB1220[D_00CB2014]].f56 = func_0060FCDC(3, 8);
        D_00CB2210[D_00CB1220[D_00CB2014]].f5C = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
        if (D_00CB2210[D_00CB1220[D_00CB2014]].f5C) {
            D_00CB2210[D_00CB1220[D_00CB2014]].f44 = D_00CB2210[D_00CB1220[D_00CB2014]].f40;
            D_00CB2210[D_00CB1220[D_00CB2014]].f4C = D_00CB2210[D_00CB1220[D_00CB2014]].f48;
            D_00CB2210[D_00CB1220[D_00CB2014]].f54 = D_00CB2210[D_00CB1220[D_00CB2014]].f50;
        } else {
            D_00CB2210[D_00CB1220[D_00CB2014]].f40 = D_00CB2210[D_00CB1220[D_00CB2014]].f46;
            D_00CB2210[D_00CB1220[D_00CB2014]].f48 = D_00CB2210[D_00CB1220[D_00CB2014]].f4E;
            D_00CB2210[D_00CB1220[D_00CB2014]].f50 = D_00CB2210[D_00CB1220[D_00CB2014]].f56;
        }
    }
    D_00CB23A8[D_00CB2014] += 12;
    return 0;
}

/* @draft 0x00617563 ff7 func_00617563 */
int func_00617563(void)
{
    if (D_00CB1220[D_00CB2014] == 255) {
        D_00CB23A8[D_00CB2014]++;
        return 0;
    }
    switch (D_00CB2210[D_00CB1220[D_00CB2014]].f5C) {
    case 0:
    case 3:
        D_00CB2210[D_00CB1220[D_00CB2014]].f5C = 0;
        D_00CB2210[D_00CB1220[D_00CB2014]].f5A = 0;
        D_00CB2210[D_00CB1220[D_00CB2014]].f58 = 0;
        D_00CB23A8[D_00CB2014]++;
        return 0;
        break;
    default:
        return 1;
    }
}

/* @draft 0x00617671 ff7 func_00617671 */
int func_00617671(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        switch (D_00CB2210[D_00CB1220[D_00CB2014]].f3B) {
        case 0:
            D_00CB23A8[D_00CB2014]++;
            return 0;
        case 3:
            D_00CB2210[D_00CB1220[D_00CB2014]].f3B = 0;
            D_00CB2210[D_00CB1220[D_00CB2014]].f3A = 0;
            D_00CB2210[D_00CB1220[D_00CB2014]].f39 = 0;
            D_00CB23A8[D_00CB2014]++;
            return 0;
        }
        return 1;
    }
    D_00CB23A8[D_00CB2014]++;
    return 0;
}

/* @draft 0x006177A5 ff7 func_006177A5 */
int func_006177A5(void)
{
    s16 local_4i;

    if (D_00CB1220[D_00CB2014] != 255) {
        switch (D_00CB2210[D_00CB1220[D_00CB2014]].f3B) {
        case 3:
            D_00CB2210[D_00CB1220[D_00CB2014]].f3B = 0;
            D_00CB2210[D_00CB1220[D_00CB2014]].f3A = 0;
            D_00CB2210[D_00CB1220[D_00CB2014]].f39 = 0;
            D_00CB23A8[D_00CB2014] += 6;
            return 0;
        }
        local_4i = func_0060FCDC(2, 2);
        if (!D_00CB2210[D_00CB1220[D_00CB2014]].f3A || (local_4i != D_00CB2210[D_00CB1220[D_00CB2014]].f3E || (D_00CB2210[D_00CB1220[D_00CB2014]].f3B != *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 5) || D_00CB2210[D_00CB1220[D_00CB2014]].f39 != *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4)))) {
            D_00CB2210[D_00CB1220[D_00CB2014]].f3C = D_00CB2210[D_00CB1220[D_00CB2014]].f38;
            D_00CB2210[D_00CB1220[D_00CB2014]].f3B = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 5);
            D_00CB2210[D_00CB1220[D_00CB2014]].f39 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
            D_00CB2210[D_00CB1220[D_00CB2014]].f3E = local_4i;
        }
    } else {
        D_00CB23A8[D_00CB2014] += 6;
        return 0;
    }
    return 1;
}

/* @draft 0x00617A7F ff7 func_00617A7F */
int func_00617A7F(void)
{
    s16 local_4i;

    if (D_00CB1220[D_00CB2014] != 255) {
        switch (D_00CB2210[D_00CB1220[D_00CB2014]].f3B) {
        case 3:
            D_00CB2210[D_00CB1220[D_00CB2014]].f3B = 0;
            D_00CB2210[D_00CB1220[D_00CB2014]].f3A = 0;
            D_00CB2210[D_00CB1220[D_00CB2014]].f39 = 0;
            D_00CB23A8[D_00CB2014] += 6;
            return 0;
        }
        if (!D_00CB2210[D_00CB1220[D_00CB2014]].f3A || (D_00CB2210[D_00CB1220[D_00CB2014]].f3B != *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 5) || D_00CB2210[D_00CB1220[D_00CB2014]].f39 != *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4))) {
            D_00CB2210[D_00CB1220[D_00CB2014]].f3C = D_00CB2210[D_00CB1220[D_00CB2014]].f38;
            D_00CB2210[D_00CB1220[D_00CB2014]].f3B = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 5);
            D_00CB2210[D_00CB1220[D_00CB2014]].f39 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
            D_00CB2210[D_00CB1220[D_00CB2014]].f3E = func_0060F6C0(2, 2) & 0xff;
            switch (*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3)) {
            case 2:
                local_4i = D_00CB2210[D_00CB1220[D_00CB2014]].f3E - D_00CB2210[D_00CB1220[D_00CB2014]].f3C;
                if (local_4i < 0) {
                    local_4i ^= 0xffff;
                    local_4i++;
                }
                if (local_4i > 128) {
                    if (D_00CB2210[D_00CB1220[D_00CB2014]].f3E > D_00CB2210[D_00CB1220[D_00CB2014]].f3C) {
                        D_00CB2210[D_00CB1220[D_00CB2014]].f3E += 0xff00;
                    } else {
                        D_00CB2210[D_00CB1220[D_00CB2014]].f3E += 256;
                    }
                }
                break;
            case 1:
                if (D_00CB2210[D_00CB1220[D_00CB2014]].f38 < D_00CB2210[D_00CB1220[D_00CB2014]].f3E) {
                    D_00CB2210[D_00CB1220[D_00CB2014]].f3E += 0xff00;
                }
                break;
            case 0:
                if (D_00CB2210[D_00CB1220[D_00CB2014]].f38 > D_00CB2210[D_00CB1220[D_00CB2014]].f3E) {
                    D_00CB2210[D_00CB1220[D_00CB2014]].f3E += 256;
                }
            }
        }
    } else {
        D_00CB23A8[D_00CB2014] += 6;
        return 0;
    }
    return 1;
}

/* @draft 0x00617FD2 ff7 func_00617FD2 */
int func_00617FD2(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        D_00CB2210[D_00CB1220[D_00CB2014]].f38 = func_0060F6C0(2, 2);
        D_00CB2210[D_00CB1220[D_00CB2014]].f3B = 0;
        D_00CB2210[D_00CB1220[D_00CB2014]].f3A = 0;
        D_00CB23A8[D_00CB2014] += 3;
        return 1;
    }
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x006180AD ff7 func_006180AD */
int func_006180AD(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        D_00CB2210[D_00CB1220[D_00CB2014]].f72 = func_0060F6C0(2, 2) * D_00CB1088->f10 / 512;
    }
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x00618139 ff7 func_00618139 */
int func_00618139(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        D_00CB2210[D_00CB1220[D_00CB2014]].f72 = func_0060FCDC(2, 2) * D_00CB1088->f10 / 512;
    }
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x006181C3 ff7 func_006181C3 */
int func_006181C3(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        D_00CB2210[D_00CB1220[D_00CB2014]].f74 = func_0060F6C0(2, 2) * D_00CB1088->f10 / 512;
    }
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x0061824F ff7 func_0061824F */
int func_0061824F(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        D_00CB2210[D_00CB1220[D_00CB2014]].f74 = func_0060FCDC(2, 2) * D_00CB1088->f10 / 512;
    }
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x006182D9 ff7 func_006182D9 */
int func_006182D9(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        D_00CB2210[D_00CB1220[D_00CB2014]].f76 = func_0060FCDC(2, 2) * D_00CB1088->f10 / 512;
    }
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x00618363 ff7 func_00618363 */
int func_00618363(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        D_00CB2210[D_00CB1220[D_00CB2014]].f66 = func_0060FCDC(2, 2);
        D_00CB2410[D_00CB1220[D_00CB2014]] = D_00CB2210[D_00CB1220[D_00CB2014]].f66;
    }
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x0061840A ff7 func_0061840A */
int func_0061840A(void)
{
    u8 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    if (D_00CB1220[local_4i] != 255) {
        func_0060F9ED(2, 3, D_00CB2210[D_00CB1220[local_4i]].f38);
    }
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x0061849B ff7 func_0061849B */
int func_0061849B(void)
{
    u8 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    if (local_4i < 3) {
        local_4i = D_00DB1FCD[local_4i];
        if (local_4i != 255) {
            local_4i = D_00CB2048[local_4i];
            if (local_4i != 255 && D_00CB1220[local_4i] != 255) {
                func_0060F9ED(2, 3, D_00CB2210[D_00CB1220[local_4i]].f38);
            }
        }
    }
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x00618584 ff7 func_00618584 */
int func_00618584(void)
{
    u8 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    if (D_00CB1220[local_4i] != 255) {
        ((int (*)(int, int, s16))func_0061028E)(2, 3, D_00CB2210[D_00CB1220[local_4i]].f78);
    }
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x00618616 ff7 func_00618616 */
int func_00618616(void)
{
    u8 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    if (D_00CB1220[local_4i] != 255) {
        func_0061028E(1, 3, D_00CB2210[D_00CB1220[local_4i]].f0C >> 12);
        func_0061028E(2, 4, D_00CB2210[D_00CB1220[local_4i]].f10 >> 12);
    }
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x006186DB ff7 func_006186DB */
int func_006186DB(void)
{
    u8 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
    if (D_00CB1220[local_4i] != 255) {
        func_0061028E(1, 4, D_00CB2210[D_00CB1220[local_4i]].f0C >> 12);
        func_0061028E(2, 5, D_00CB2210[D_00CB1220[local_4i]].f10 >> 12);
        func_0061028E(3, 6, D_00CB2210[D_00CB1220[local_4i]].f14 >> 12);
        ((int (*)(int, int, s16))func_0061028E)(4, 7, D_00CB2210[D_00CB1220[local_4i]].f78);
    }
    D_00CB23A8[D_00CB2014] += 8;
    return 0;
}

/* @draft 0x00618802 ff7 func_00618802 */
int func_00618802(void)
{
    u8 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
    if (local_4i < 3) {
        local_4i = D_00DB1FCD[local_4i];
        if (local_4i < 9) {
            local_4i = D_00CB2048[local_4i];
            if (D_00CB1220[local_4i] != 255) {
                func_0061028E(1, 4, D_00CB2210[D_00CB1220[local_4i]].f0C >> 12);
                func_0061028E(2, 5, D_00CB2210[D_00CB1220[local_4i]].f10 >> 12);
                func_0061028E(3, 6, D_00CB2210[D_00CB1220[local_4i]].f14 >> 12);
                ((int (*)(int, int, s16))func_0061028E)(4, 7, D_00CB2210[D_00CB1220[local_4i]].f78);
            }
        }
    }
    D_00CB23A8[D_00CB2014] += 8;
    return 0;
}

/* @draft 0x00618971 ff7 func_00618971 */
int func_00618971(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        D_00CB2210[D_00CB1220[D_00CB2014]].f62 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    }
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x006189F0 ff7 func_006189F0 */
int func_006189F0(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        D_00CB2210[D_00CB1220[D_00CB2014]].f61 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    }
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x00618A6F ff7 func_00618A6F */
int func_00618A6F(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        D_00CB2210[D_00CB1220[D_00CB2014]].f0C = func_0060FCDC(1, 3) << 12;
        D_00CB2210[D_00CB1220[D_00CB2014]].f10 = func_0060FCDC(2, 5) << 12;
        D_00CB2210[D_00CB1220[D_00CB2014]].f14 = func_0060FCDC(3, 7) << 12;
        D_00CB2210[D_00CB1220[D_00CB2014]].f78 = func_0060FCDC(4, 9);
    }
    D_00CB23A8[D_00CB2014] += 11;
    return 1;
}

/* @draft 0x00618B78 ff7 func_00618B78 */
int func_00618B78(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        D_00CB2210[D_00CB1220[D_00CB2014]].f0C = func_0060FCDC(1, 3) << 12;
        D_00CB2210[D_00CB1220[D_00CB2014]].f10 = func_0060FCDC(2, 5) << 12;
        D_00CB2210[D_00CB1220[D_00CB2014]].f14 = func_0060FCDC(3, 7) << 12;
    }
    D_00CB23A8[D_00CB2014] += 9;
    return 1;
}

/* @draft 0x00618C55 ff7 func_00618C55 */
int func_00618C55(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        D_00CB2210[D_00CB1220[D_00CB2014]].f0C = func_0060FCDC(1, 3) << 12;
        D_00CB2210[D_00CB1220[D_00CB2014]].f10 = func_0060FCDC(2, 5) << 12;
        D_00CB2210[D_00CB1220[D_00CB2014]].f78 = func_0060FCDC(3, 7);
    }
    D_00CB23A8[D_00CB2014] += 9;
    return 1;
}

/* @draft 0x00618D2D ff7 func_00618D2D */
int func_00618D2D(void)
{
    if (func_00630CC0(*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1), *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2))) {
        D_00CB23A8[D_00CB2014] += 3;
        return 0;
    }
    return 1;
}

/* @draft 0x00618DA3 ff7 func_00618DA3 */
int func_00618DA3(void)
{
    func_00633601(*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1));
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x00618DF3 ff7 func_00618DF3 */
int func_00618DF3(void)
{
    u8 local_4i;

    *(s16 *)&local_4i = func_0060F6C0(2, 6);
    if (func_00631011(*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2), *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3), *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4), *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 5), (s16 *)(int)&local_4i)) {
        func_0060F9ED(2, 6, local_4i);
        D_00CB1088->f32 = D_00CB1ABC;
        D_00CB23A8[D_00CB2014] += 7;
        return 0;
    }
    func_0060F9ED(2, 6, local_4i);
    D_00CB1088->f32 = 1;
    return 1;
}

/* @draft 0x00618EF6 ff7 func_00618EF6 */
int func_00618EF6(void)
{
    s16 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    if (D_00CB2010[local_4i] == 255) {
        D_00CB23A8[D_00CB2014] += 2;
        return 0;
    }
    func_00630AAD(local_4i);
    func_00630CC0(local_4i, 0);
    return 1;
}

/* @draft 0x00618F7A ff7 func_00618F7A */
int func_00618F7A(void)
{
    s16 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    if (D_00CB2010[local_4i] == 255) {
        return func_00618FF6();
    }
    if (D_00CB2010[local_4i] == D_00CB2014) {
        func_00630AAD(local_4i);
        func_00630CC0(local_4i, 0);
    }
    return 1;
}

/* @draft 0x00618FF6 ff7 func_00618FF6 */
int func_00618FF6(void)
{
    s16 local_14i;
    s16 local_10d;
    s16 local_Cf;
    s16 local_8f;
    s16 local_4i;

    local_14i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    local_Cf = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    local_Cf |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3) * 256;
    local_10d = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
    local_10d |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 5) * 256;
    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 6);
    local_4i |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 7) * 256;
    local_8f = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 8);
    local_8f |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 9) * 256;
    func_00630BB8(local_14i, local_Cf, local_10d, local_4i, local_8f);
    D_00CB23A8[D_00CB2014] += 10;
    return 0;
}

/* @draft 0x0061919B ff7 func_0061919B */
int func_0061919B(void)
{
    s16 local_8a;
    s16 local_4i;

    local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    local_4i = *(s8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    func_00630CA9(local_8a, local_4i * 16 + 9);
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x00619224 ff7 func_00619224 */
int func_00619224(void)
{
    s16 local_Cb;
    s16 local_8;
    s16 local_4i;

    local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    local_4i |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3) * 256;
    local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
    local_8 |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 5) * 256;
    func_00630C64(local_Cb, local_4i, local_8);
    D_00CB23A8[D_00CB2014] += 6;
    return 0;
}

/* @draft 0x00619325 ff7 func_00619325 */
int func_00619325(void)
{
    s16 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    func_00630954(local_4i);
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x00619381 ff7 func_00619381 */
int func_00619381(void)
{
    s16 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    if (func_00630AAD(local_4i)) {
        D_00CB23A8[D_00CB2014] += 2;
        return 0;
    }
    return 1;
}

/* @draft 0x006193E8 ff7 func_006193E8 */
int func_006193E8(void)
{
    s16 local_Cb;
    s16 local_8;
    s16 local_4i;

    local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    local_8 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
    func_00630B33(local_Cb, local_4i, local_8);
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x00619492 ff7 func_00619492 */
int func_00619492(void)
{
    func_0060F9ED(1, 2, func_0060F6C0(1, 2) & func_0060F6C0(2, 3));
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x006194F2 ff7 func_006194F2 */
int func_006194F2(void)
{
    func_0061028E(1, 2, func_0060FCDC(1, 2) & func_0060FCDC(2, 3));
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x0061954B ff7 func_0061954B */
int func_0061954B(void)
{
    func_0060F9ED(1, 2, func_0060F6C0(1, 2) | func_0060F6C0(2, 3));
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x006195AB ff7 func_006195AB */
int func_006195AB(void)
{
    func_0061028E(1, 2, func_0060FCDC(1, 2) | func_0060FCDC(2, 3));
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x00619604 ff7 func_00619604 */
int func_00619604(void)
{
    func_0060F9ED(1, 2, func_0060F6C0(1, 2) ^ func_0060F6C0(2, 3));
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x00619664 ff7 func_00619664 */
int func_00619664(void)
{
    func_0061028E(1, 2, func_0060FCDC(1, 2) ^ func_0060FCDC(2, 3));
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x006196BD ff7 func_006196BD */
int func_006196BD(void)
{
    func_0060F9ED(1, 2, func_0060F6C0(1, 2) + func_0060F6C0(2, 3));
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x0061971D ff7 func_0061971D */
int func_0061971D(void)
{
    s16 local_4i;

    local_4i = func_0060F6C0(1, 2) + func_0060F6C0(2, 3);
    if (local_4i > 255) {
        local_4i = 255;
    }
    func_0060F9ED(1, 2, local_4i);
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x00619799 ff7 func_00619799 */
int func_00619799(void)
{
    func_0061028E(1, 2, func_0060FCDC(1, 2) + func_0060FCDC(2, 3));
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x006197F2 ff7 func_006197F2 */
int func_006197F2(void)
{
    int local_4i;

    local_4i = func_0060FCDC(1, 2) + func_0060FCDC(2, 3);
    if (local_4i > 0x7fff) {
        local_4i = 0x7fff;
    }
    ((int (*)(int, int, s16))func_0061028E)(1, 2, local_4i);
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x00619866 ff7 func_00619866 */
int func_00619866(void)
{
    func_0060F9ED(1, 2, func_0060F6C0(1, 2) - func_0060F6C0(2, 3));
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x006198C6 ff7 func_006198C6 */
int func_006198C6(void)
{
    s16 local_4i;

    local_4i = func_0060F6C0(1, 2) - func_0060F6C0(2, 3);
    if (local_4i < 0) {
        local_4i = 0;
    }
    func_0060F9ED(1, 2, local_4i);
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x0061993F ff7 func_0061993F */
int func_0061993F(void)
{
    func_0061028E(1, 2, func_0060FCDC(1, 2) - func_0060FCDC(2, 3));
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x00619998 ff7 func_00619998 */
int func_00619998(void)
{
    int local_4i;

    local_4i = func_0060FCDC(1, 2) - func_0060FCDC(2, 3);
    if (local_4i < 0x8000) {
        local_4i = 0x8000;
    }
    ((int (*)(int, int, s16))func_0061028E)(1, 2, local_4i);
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x00619A0C ff7 func_00619A0C */
int func_00619A0C(void)
{
    func_0060F9ED(1, 2, func_0060F6C0(1, 2) * func_0060F6C0(2, 3));
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x00619A6D ff7 func_00619A6D */
int func_00619A6D(void)
{
    func_0061028E(1, 2, func_0060FCDC(1, 2) * func_0060FCDC(2, 3));
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x00619AC7 ff7 func_00619AC7 */
int func_00619AC7(void)
{
    func_0060F9ED(1, 2, func_0060F6C0(1, 2) / func_0060F6C0(2, 3));
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x00619B2E ff7 func_00619B2E */
int func_00619B2E(void)
{
    func_0061028E(1, 2, func_0060FCDC(1, 2) / func_0060FCDC(2, 3));
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x00619B8B ff7 func_00619B8B */
int func_00619B8B(void)
{
    func_0060F9ED(1, 2, func_0060F6C0(1, 2) % func_0060F6C0(2, 3));
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x00619BF2 ff7 func_00619BF2 */
int func_00619BF2(void)
{
    func_0061028E(1, 2, func_0060FCDC(1, 2) % func_0060FCDC(2, 3));
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x00619C4F ff7 func_00619C4F */
int func_00619C4F(void)
{
    func_0060F9ED(2, 2, func_0060F6C0(2, 2) + 1);
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x00619C9A ff7 func_00619C9A */
int func_00619C9A(void)
{
    s16 local_4i;

    local_4i = func_0060F6C0(2, 2) + 1;
    if (local_4i > 255) {
        local_4i = 255;
    }
    func_0060F9ED(2, 2, local_4i);
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x00619D01 ff7 func_00619D01 */
int func_00619D01(void)
{
    func_0061028E(2, 2, func_0060FCDC(2, 2) + 1);
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x00619D4A ff7 func_00619D4A */
int func_00619D4A(void)
{
    int local_4i;

    local_4i = func_0060FCDC(2, 2) + 1;
    if (local_4i > 0x7fff) {
        local_4i = 0x7fff;
    }
    ((int (*)(int, int, s16))func_0061028E)(2, 2, local_4i);
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x00619DAE ff7 func_00619DAE */
int func_00619DAE(void)
{
    func_0060F9ED(2, 2, func_0060F6C0(2, 2) - 1);
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x00619DF9 ff7 func_00619DF9 */
int func_00619DF9(void)
{
    s16 local_4i;

    local_4i = func_0060F6C0(2, 2) - 1;
    if (local_4i < 0) {
        local_4i = 0;
    }
    func_0060F9ED(2, 2, local_4i);
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x00619E5D ff7 func_00619E5D */
int func_00619E5D(void)
{
    func_0061028E(2, 2, func_0060FCDC(2, 2) - 1);
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x00619EA6 ff7 func_00619EA6 */
int func_00619EA6(void)
{
    int local_4i;

    local_4i = func_0060FCDC(2, 2) - 1;
    if (local_4i < 0x8000) {
        local_4i = 0x8000;
    }
    ((int (*)(int, int, s16))func_0061028E)(2, 2, local_4i);
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x00619F0A ff7 func_00619F0A */
int func_00619F0A(void)
{
    D_00CB0C38 += D_008FBE40;
    func_0060F9ED(2, 2, D_008FB9A0[D_00CB0C38]);
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x00619F5F ff7 func_00619F5F */
int func_00619F5F(void)
{
    D_008FBE40 = func_0060F6C0(2, 2) * 16 + 1;
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x00619FA5 ff7 func_00619FA5 */
int func_00619FA5(void)
{
    u8 *local_8a;
    int unused_4m;

    local_8a = (u8 *)((int)D_00CB1088 + func_0060F6C0(1, 2) + 242);
    *local_8a |= 1 << func_0060F6C0(2, 3);
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x0061A01C ff7 func_0061A01C */
int func_0061A01C(void)
{
    u8 *local_4i;

    local_4i = (u8 *)((int)D_00CB1088 + func_0060F6C0(1, 2) + 242);
    *local_4i &= 1 << func_0060F6C0(2, 3) ^ 0xff;
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x0061A096 ff7 func_0061A096 */
int func_0061A096(void)
{
    *(u8 *)((char *)D_00CB1088 + func_0060F6C0(2, 2) + 242) = 0;
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x0061A0E0 ff7 func_0061A0E0 */
int func_0061A0E0(void)
{
    u8 *local_4i;

    local_4i = (u8 *)((int)D_00CB1088 + func_0060F6C0(2, 2) + 242);
    *local_4i <<= 1;
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x0061A13A ff7 func_0061A13A */
int func_0061A13A(void)
{
    u8 *local_4i;

    local_4i = (u8 *)((int)D_00CB1088 + func_0060F6C0(2, 2) + 242);
    *local_4i >>= 1;
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x0061A194 ff7 func_0061A194 */
int func_0061A194(void)
{
    if (D_00CB2218) {
        D_00CB23A8[D_00CB2014] += 2;
        return 0;
    }
    switch (D_00CB1088->f01) {
    case 3:
        switch (D_00CB1088->f26) {
        case 2:
            D_00CB1088->f01 = 0;
            D_00CB1088->f26 = 0;
            D_00CB23A8[D_00CB2014] += 2;
            return 0;
        case 1:
            return 1;
        }
        break;
    case 0:
        D_00CB1088->f01 = 3;
        D_00CB1088->f02 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
        D_00CB1088->f26 = 0;
    }
    return 1;
}

/* @draft 0x0061A291 ff7 func_0061A291 */
int func_0061A291(void)
{
    D_00CB1218 = 1;
    if (D_00CB2218) {
        D_00CB2220 = 0;
        D_00CB23A8[D_00CB2014]++;
        return 0;
    }
    switch (D_00CB1088->f01) {
    case 4:
        switch (D_00CB1088->f26) {
        case 2:
            D_00CB1088->f01 = 0;
            D_00CB1088->f26 = 0;
            D_00CB23A8[D_00CB2014]++;
            return 0;
        case 1:
            return 1;
        }
        break;
    case 20:
        D_00CB23A8[D_00CB2014]++;
        return 0;
    case 0:
        D_00CB1088->f01 = 4;
        D_00CB1088->f26 = 0;
    }
    return 1;
}

/* @draft 0x0061A3A8 ff7 func_0061A3A8 */
int func_0061A3A8(void)
{
    if (D_00CB2218) {
        ((int (*)(int, int, s16))func_0061028E)(2, 2, D_00CB2220);
        D_00CB2220++;
        D_00CB23A8[D_00CB2014] += 3;
        return 0;
    }
    ((int (*)(int, int, s16))func_0061028E)(2, 2, D_00CB1088->f88);
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x0061A444 ff7 func_0061A444 */
int func_0061A444(void)
{
    D_00CB1088->f36 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x0061A492 ff7 func_0061A492 */
int func_0061A492(void)
{
    D_00CB1088->f1D = 4;
    D_00CB1088->f0A = func_0060FCDC(1, 2);
    D_00CB1088->f0C = func_0060FCDC(2, 4);
    D_00CB1088->f1F = 0;
    D_00CB23A8[D_00CB2014] += 6;
    return 0;
}

/* @draft 0x0061A4FA ff7 func_0061A4FA */
int func_0061A4FA(void)
{
    D_00CB1088->f1D = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
    D_00CB1088->f1E = D_00CB1088->f2A;
    D_00CB1088->f20 = func_0060FCDC(2, 2);
    D_00CB1088->f1F = 0;
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x0061A577 ff7 func_0061A577 */
int func_0061A577(void)
{
    s16 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
    if (D_00CB1220[local_4i] != 255) {
        D_00CB1088->f1D = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 5);
        D_00CB1088->f1E = D_00CB1220[local_4i];
        D_00CB1088->f20 = func_0060FCDC(2, 2);
        D_00CB1088->f1F = 0;
    }
    D_00CB23A8[D_00CB2014] += 6;
    return 0;
}

/* @draft 0x0061A62D ff7 func_0061A62D */
int func_0061A62D(void)
{
    s16 local_8a;
    u8 local_4i;

    local_4i = D_00DB1FCD[*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4)];
    if (local_4i == 255) {
        local_8a = 255;
    } else {
        local_8a = D_00CB2048[local_4i];
    }
    if (D_00CB1220[local_8a] != 255) {
        D_00CB1088->f1D = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 5);
        D_00CB1088->f1E = D_00CB1220[local_8a];
        D_00CB1088->f20 = func_0060FCDC(2, 2);
        D_00CB1088->f1F = 0;
    }
    D_00CB23A8[D_00CB2014] += 6;
    return 0;
}

/* @draft 0x0061A719 ff7 func_0061A719 */
int func_0061A719(void)
{
    D_00CB1088->f1D = 0;
    D_00CB1088->f1E = D_00CB1088->f2A;
    D_00CB1088->f1F = 0;
    D_00CB23A8[D_00CB2014]++;
    return 0;
}

/* @draft 0x0061A769 ff7 func_0061A769 */
int func_0061A769(void)
{
    D_00CB1088->f1D = 6;
    D_00CB1088->f0A = func_0060FCDC(1, 3);
    D_00CB1088->f0C = func_0060FCDC(2, 5);
    D_00CB1088->f20 = func_0060FCDC(4, 7);
    D_00CB1088->f1F = 0;
    D_00CB23A8[D_00CB2014] += 9;
    return 0;
}

/* @draft 0x0061A7E8 ff7 func_0061A7E8 */
int func_0061A7E8(void)
{
    D_00CB1088->f1D = 5;
    D_00CB1088->f0A = func_0060FCDC(1, 3);
    D_00CB1088->f0C = func_0060FCDC(2, 5);
    D_00CB1088->f20 = func_0060FCDC(4, 7);
    D_00CB1088->f1F = 0;
    D_00CB23A8[D_00CB2014] += 9;
    return 0;
}

/* @draft 0x0061A867 ff7 func_0061A867 */
int func_0061A867(void)
{
    switch (D_00CB1088->f1F) {
    case 2:
        switch (D_00CB1088->f1D) {
        case 1:
        case 2:
        case 3:
            D_00CB1088->f1D = 1;
            break;
        case 5:
        case 6:
            D_00CB1088->f1D = 4;
        }
        D_00CB1088->f1F = 0;
        D_00CB23A8[D_00CB2014]++;
        return 0;
        break;
    default:
        return 1;
    }
}

/* @draft 0x0061A90D ff7 func_0061A90D */
int func_0061A90D(void)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    func_0061AC41((S_0061AC41_8 *)(int)&local_10i);
    local_Cd = func_0060F6C0(1, 2) + 480;
    local_10i = 0;
    local_8e = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4) + 1;
    local_4i = 1;
    func_00648A7D((S_00648A7D_8 *)(int)&local_10i, func_0060F6C0(2, 3) * 32 + (int)&D_00CB12B8[0].f00);
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x0061A9B8 ff7 func_0061A9B8 */
int func_0061A9B8(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    u8 local_4i;

    func_0061AC41((S_0061AC41_8 *)(int)&local_14i);
    local_10d = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1) + 480;
    local_14i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
    local_4i = local_14i;
    local_Cf = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4) + 1;
    local_8f = 1;
    func_00648A7D((S_00648A7D_8 *)(int)&local_14i, (int)&D_00CB12B8[0].f00 + *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) * 32 + local_4i * 2);
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x0061AAA7 ff7 func_0061AAA7 */
int func_0061AAA7(void)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    func_0061AC41((S_0061AC41_8 *)(int)&local_10i);
    local_Cd = func_0060F6C0(2, 3) + 480;
    local_10i = 0;
    local_8e = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4) + 1;
    local_4i = 1;
    func_00648BE1((S_00648BE1_8 *)(int)&local_10i, func_0060F6C0(1, 2) * 32 + (int)&D_00CB12B8[0].f00);
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x0061AB52 ff7 func_0061AB52 */
int func_0061AB52(void)
{
    int local_14i;
    int local_10d;
    int local_Cf;
    int local_8f;
    u8 local_4i;

    func_0061AC41((S_0061AC41_8 *)(int)&local_14i);
    local_10d = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) + 480;
    local_14i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
    local_4i = local_14i;
    local_Cf = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4) + 1;
    local_8f = 1;
    func_00648BE1((S_00648BE1_8 *)(int)&local_14i, (int)&D_00CB12B8[0].f00 + *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1) * 32 + local_4i * 2);
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x0061AC41 ff7 func_0061AC41 */
void func_0061AC41(S_0061AC41_8 *arg0)
{
    arg0->f00 = 0;
    arg0->f04 = 0;
    arg0->f08 = 0;
    arg0->f0C = 0;
}

/* @draft 0x0061AC6D ff7 func_0061AC6D */
int func_0061AC6D(void)
{
    s16 local_10i;
    s16 local_Cd;
    u8 local_8e;
    u8 local_4i;

    local_Cd = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4) + 1;
    local_4i = func_0060F6C0(1, 2);
    local_8e = func_0060F6C0(2, 3);
    for (local_10i = 0; local_10i < local_Cd; local_10i++) {
        *(s16 *)((char *)D_00CB12B8 + local_8e * 32 + local_10i * 2) = *(s16 *)((char *)D_00CB12B8 + local_4i * 32 + local_10i * 2);
    }
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x0061AD32 ff7 func_0061AD32 */
int func_0061AD32(void)
{
    s16 local_14i;
    s16 local_10d;
    s16 local_Cf;
    u8 local_8f;
    u8 local_4i;

    local_Cf = func_0060F6C0(4, 7) + 1;
    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
    local_8f = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
    local_10d = func_0060F6C0(1, 5);
    local_14i = func_0060F6C0(2, 6);
    for (local_Cf += local_10d; local_10d < local_Cf; local_10d++, local_14i++) {
        *(s16 *)((char *)D_00CB12B8 + local_8f * 32 + local_14i * 2) = *(s16 *)((char *)D_00CB12B8 + local_4i * 32 + local_10d * 2);
    }
    D_00CB23A8[D_00CB2014] += 8;
    return 0;
}

/* @draft 0x0061AE43 ff7 func_0061AE43 */
int func_0061AE43(void)
{
    s16 local_18;
    s16 local_14g;
    s16 local_10e;
    u8 local_Cg;
    u8 local_8g;
    s16 local_4i;

    local_10e = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 6) + 1;
    local_8g = func_0060F6C0(1, 3);
    local_Cg = func_0060F6C0(2, 4);
    local_4i = func_0060F6C0(4, 5);
    local_14g = 0;
    for (local_18 = local_4i; local_18 <= local_10e; local_14g++, local_18++) {
        *(s16 *)((char *)D_00CB12B8 + local_Cg * 32 + local_18 * 2) = *(s16 *)((char *)D_00CB12B8 + local_8g * 32 + local_14g * 2);
    }
    local_14g = local_10e - local_4i;
    for (local_18 = 0; local_14g <= local_10e; local_14g++, local_18++) {
        *(s16 *)((char *)D_00CB12B8 + local_Cg * 32 + local_18 * 2) = *(s16 *)((char *)D_00CB12B8 + local_8g * 32 + local_14g * 2);
    }
    D_00CB23A8[D_00CB2014] += 7;
    return 0;
}

/* @draft 0x0061AF9C ff7 func_0061AF9C */
int func_0061AF9C(void)
{
    s16 local_1Ck;
    s16 local_18f;
    s16 local_14d;
    s16 local_10c;
    s16 local_Ch;
    u8 local_8g;
    u8 local_4i;

    local_Ch = func_0060F6C0(4, 7) + 1;
    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
    local_8g = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
    local_14d = func_0060F6C0(1, 5);
    local_18f = func_0060F6C0(2, 6);
    local_Ch += local_14d;
    local_10c = local_14d;
    for (local_1Ck = local_18f; local_1Ck <= local_Ch; local_10c++, local_1Ck++) {
        *(s16 *)((char *)D_00CB12B8 + local_8g * 32 + local_1Ck * 2) = *(s16 *)((char *)D_00CB12B8 + local_4i * 32 + local_10c * 2);
    }
    local_10c = local_Ch - local_18f;
    for (local_1Ck = local_14d; local_10c <= local_Ch; local_10c++, local_1Ck++) {
        *(s16 *)((char *)D_00CB12B8 + local_8g * 32 + local_1Ck * 2) = *(s16 *)((char *)D_00CB12B8 + local_4i * 32 + local_10c * 2);
    }
    D_00CB23A8[D_00CB2014] += 8;
    return 0;
}

/* WHAT IT DOES: Opcode that adds a colour to a run of palette entries.
 * HOW: Copies the entries from one stored palette to another and adds a signed amount to each of the three colours,
 *      which stay between 0 and 31. An entry that was not 0 but becomes 0 gets its top bit.
 * Entry: nothing; the arguments stand at the entity's script place. Exit: 0. */
/* @implements 0x0061B12C ff7 func_0061B12C */
int func_0061B12C(void)
{
    u16 local_2C;
    s16 local_28h;
    s16 local_24f;
    s16 local_20g;
    u8 local_1Ch;
    s16 local_18b;
    u8 local_14p;
    s16 local_10a;
    s16 local_Cj;
    s16 local_8h;
    s16 local_4i;

    local_20g = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 9) + 1;
    local_14p = func_0060F6C0(1, 4);
    local_1Ch = func_0060F6C0(2, 5);
    local_8h = (u8)((int (*)(int, int))func_0060F6C0)(3, 6);
    local_18b = (u8)((int (*)(int, int))func_0060F6C0)(4, 7);
    local_4i = func_0060F6C0(5, 8);
    if (local_8h & 0x80) {
        local_8h ^= 0xff;
        local_8h++;
        local_8h = -local_8h;
    }
    if (local_18b & 0x80) {
        local_18b ^= 0xff;
        local_18b++;
        local_18b = -local_18b;
    }
    if (local_4i & 0x80) {
        local_4i ^= 0xff;
        local_4i++;
        local_4i = -local_4i;
    }
    for (local_28h = 0; local_28h < local_20g; local_28h++) {
        local_2C = *(s16 *)((char *)D_00CB12B8 + local_14p * 32 + local_28h * 2);
        local_Cj = (local_2C & 0x1f) + local_4i;
        if (local_Cj > 31) {
            local_Cj = 31;
        }
        if (local_Cj < 0) {
            local_Cj = 0;
        }
        local_24f = (local_2C >> 5 & 0x1f) + local_18b;
        if (local_24f > 31) {
            local_24f = 31;
        }
        if (local_24f < 0) {
            local_24f = 0;
        }
        local_10a = (local_2C >> 10 & 0x1f) + local_8h;
        if (local_10a > 31) {
            local_10a = 31;
        }
        if (local_10a < 0) {
            local_10a = 0;
        }
        *(s16 *)((char *)D_00CB12B8 + local_1Ch * 32 + local_28h * 2) = local_10a * 0x400 | local_24f * 32 | local_Cj | local_2C & 0x8000;
        if (!*(u16 *)((char *)D_00CB12B8 + local_1Ch * 32 + local_28h * 2) && local_2C) {
            *(u16 *)((char *)D_00CB12B8 + local_1Ch * 32 + local_28h * 2) |= 0x8000;
        }
    }
    D_00CB23A8[D_00CB2014] += 10;
    return 0;
}

/* WHAT IT DOES: Opcode that adds a colour to a part of a palette, from a given entry on.
 * HOW: The same as func_0061B12C, but the first entry is an argument too.
 * Entry: nothing; the arguments stand at the entity's script place. Exit: 0. */
/* @implements 0x0061B3E9 ff7 func_0061B3E9 */
int func_0061B3E9(void)
{
    u16 local_30k;
    s16 local_2Ck;
    s16 local_28i;
    s16 local_24g;
    u8 local_20d;
    s16 local_1Ch;
    u8 local_18c;
    s16 local_14p;
    s16 local_10a;
    s16 local_Cj;
    s16 local_8h;
    s16 local_4i;

    local_24g = func_0060F6C0(6, 10) + 1;
    local_18c = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
    local_20d = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 5);
    local_4i = (u8)((int (*)(int, int))func_0060F6C0)(1, 6);
    local_Cj = func_0060F6C0(2, 7);
    local_1Ch = (u8)((int (*)(int, int))func_0060F6C0)(3, 8);
    local_8h = (u8)((int (*)(int, int))func_0060F6C0)(4, 9);
    if (local_Cj & 0x80) {
        local_Cj ^= 0xff;
        local_Cj++;
        local_Cj = -local_Cj;
    }
    if (local_1Ch & 0x80) {
        local_1Ch ^= 0xff;
        local_1Ch++;
        local_1Ch = -local_1Ch;
    }
    if (local_8h & 0x80) {
        local_8h ^= 0xff;
        local_8h++;
        local_8h = -local_8h;
    }
    local_24g += local_4i;
    for (local_2Ck = local_4i; local_2Ck < local_24g; local_2Ck++) {
        local_30k = *(s16 *)((char *)D_00CB12B8 + local_18c * 32 + local_2Ck * 2);
        local_10a = (local_30k & 0x1f) + local_8h;
        if (local_10a > 31) {
            local_10a = 31;
        }
        if (local_10a < 0) {
            local_10a = 0;
        }
        local_28i = (local_30k >> 5 & 0x1f) + local_1Ch;
        if (local_28i > 31) {
            local_28i = 31;
        }
        if (local_28i < 0) {
            local_28i = 0;
        }
        local_14p = (local_30k >> 10 & 0x1f) + local_Cj;
        if (local_14p > 31) {
            local_14p = 31;
        }
        if (local_14p < 0) {
            local_14p = 0;
        }
        *(s16 *)((char *)D_00CB12B8 + local_20d * 32 + local_2Ck * 2) = local_14p * 0x400 | local_28i * 32 | local_10a | local_30k & 0x8000;
        if (!*(u16 *)((char *)D_00CB12B8 + local_20d * 32 + local_2Ck * 2) && local_30k) {
            *(u16 *)((char *)D_00CB12B8 + local_20d * 32 + local_2Ck * 2) |= 0x8000;
        }
    }
    D_00CB23A8[D_00CB2014] += 11;
    return 0;
}

/* WHAT IT DOES: Opcode that multiplies a run of palette entries by a colour.
 * HOW: Copies the entries from one stored palette to another and multiplies each of the three colours by a factor of
 *      which 64 stands for 1. Colours stop at 31, entries that are 0 are left out, and an entry that becomes 0 gets
 *      its top bit.
 * Entry: nothing; the arguments stand at the entity's script place. Exit: 0. */
/* @implements 0x0061B6DB ff7 func_0061B6DB */
int func_0061B6DB(void)
{
    u16 local_2C;
    s16 local_28h;
    u16 local_24f;
    s16 local_20g;
    u8 local_1Ch;
    u16 local_18b;
    u8 local_14p;
    u16 local_10a;
    u16 local_Cj;
    u16 local_8h;
    u16 local_4i;

    local_20g = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 9) + 1;
    local_14p = func_0060F6C0(1, 4);
    local_1Ch = func_0060F6C0(2, 5);
    local_8h = (u8)((int (*)(int, int))func_0060F6C0)(3, 6);
    local_18b = (u8)((int (*)(int, int))func_0060F6C0)(4, 7);
    local_4i = func_0060F6C0(5, 8);
    for (local_28h = 0; local_28h < local_20g; local_28h++) {
        local_2C = *(s16 *)((char *)D_00CB12B8 + local_14p * 32 + local_28h * 2);
        if (!local_2C) {
            continue;
        }
        local_Cj = local_2C * 2 & 0x3f;
        local_Cj = local_4i * local_Cj >> 7;
        local_24f = local_2C >> 4 & 0x3f;
        local_24f = local_18b * local_24f >> 7;
        local_10a = local_2C >> 9 & 0x3f;
        local_10a = local_8h * local_10a >> 7;
        if (local_10a > 31) {
            local_10a = 31;
        }
        if (local_24f > 31) {
            local_24f = 31;
        }
        if (local_Cj > 31) {
            local_Cj = 31;
        }
        *(s16 *)((char *)D_00CB12B8 + local_1Ch * 32 + local_28h * 2) = local_10a * 0x400 | local_24f * 32 | local_Cj | local_2C & 0x8000;
        if (!*(u16 *)((char *)D_00CB12B8 + local_1Ch * 32 + local_28h * 2)) {
            *(u16 *)((char *)D_00CB12B8 + local_1Ch * 32 + local_28h * 2) |= 0x8000;
        }
    }
    D_00CB23A8[D_00CB2014] += 10;
    return 0;
}

/* WHAT IT DOES: Opcode that multiplies a part of a palette by a colour, from a given entry on.
 * HOW: The same as func_0061B6DB, but the first entry is an argument too.
 * Entry: nothing; the arguments stand at the entity's script place. Exit: 0. */
/* @implements 0x0061B93E ff7 func_0061B93E */
int func_0061B93E(void)
{
    u16 local_30k;
    s16 local_2Ck;
    u16 local_28i;
    s16 local_24g;
    u8 local_20d;
    u16 local_1Ch;
    u8 local_18c;
    u16 local_14p;
    u16 local_10a;
    u16 local_Cj;
    u16 local_8h;
    s16 local_4i;

    local_24g = func_0060F6C0(6, 10) + 1;
    local_18c = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
    local_20d = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 5);
    local_4i = (u8)((int (*)(int, int))func_0060F6C0)(1, 6);
    local_Cj = func_0060F6C0(2, 7);
    local_1Ch = (u8)((int (*)(int, int))func_0060F6C0)(3, 8);
    local_8h = (u8)((int (*)(int, int))func_0060F6C0)(4, 9);
    local_24g += local_4i;
    for (local_2Ck = local_4i; local_2Ck < local_24g; local_2Ck++) {
        local_30k = *(s16 *)((char *)D_00CB12B8 + local_18c * 32 + local_2Ck * 2);
        if (!local_30k) {
            continue;
        }
        local_10a = local_30k * 2 & 0x3f;
        local_10a = local_8h * local_10a >> 7;
        local_28i = local_30k >> 4 & 0x3f;
        local_28i = local_1Ch * local_28i >> 7;
        local_14p = local_30k >> 9 & 0x3f;
        local_14p = local_Cj * local_14p >> 7;
        if (local_14p > 31) {
            local_14p = 31;
        }
        if (local_28i > 31) {
            local_28i = 31;
        }
        if (local_10a > 31) {
            local_10a = 31;
        }
        *(s16 *)((char *)D_00CB12B8 + local_20d * 32 + local_2Ck * 2) = local_14p * 0x400 | local_28i * 32 | local_10a | local_30k & 0x8000;
        if (!*(u16 *)((char *)D_00CB12B8 + local_20d * 32 + local_2Ck * 2)) {
            *(u16 *)((char *)D_00CB12B8 + local_20d * 32 + local_2Ck * 2) |= 0x8000;
        }
    }
    D_00CB23A8[D_00CB2014] += 11;
    return 0;
}

/* @draft 0x0061BBD7 ff7 func_0061BBD7 */
void func_0061BBD7(void)
{
    u8 local_8a;
    s16 local_4i;

    local_8a = D_00DB1FCD[0];
    if (local_8a == 255) {
    } else {
        local_4i = D_00CB2048[local_8a];
        if (local_4i == 255) {
        } else if (D_00CB1220[local_4i] != 255) {
            D_00CB1088->f2A = D_00CB1220[local_4i];
        }
    }
}

/* @draft 0x0061BC47 ff7 func_0061BC47 */
int func_0061BC47(void)
{
    int local_8a;
    u8 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00CB2048[local_4i] = D_00CB2014;
    for (local_8a = 0; local_8a < 3; local_8a++) {
        if (D_00DB1FCD[local_8a] == local_4i) {
            if (local_8a) {
                D_00CB2210[D_00CB1220[D_00CB2014]].f62 = 0;
                D_00CB2210[D_00CB1220[D_00CB2014]].f5F = 1;
                D_00CB2210[D_00CB1220[D_00CB2014]].f61 = 1;
            } else {
                D_00CB1088->f2A = D_00CB1220[D_00CB2014];
            }
            D_00CB23A8[D_00CB2014] += 2;
            return 0;
        }
    }
    D_00CB2048[local_4i] = D_00CB2014;
    D_00CB2210[D_00CB1220[D_00CB2014]].f62 = 0;
    D_00CB2210[D_00CB1220[D_00CB2014]].f5F = 1;
    D_00CB2210[D_00CB1220[D_00CB2014]].f61 = 1;
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x0061BE05 ff7 func_0061BE05 */
int func_0061BE05(void)
{
    int local_Cb;
    s16 local_8;
    u8 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    for (local_Cb = 0; local_Cb < 3; local_Cb++) {
        if (D_00DB1FCD[local_Cb] == local_4i) {
            D_00CB23A8[D_00CB2014] += 2;
            func_0061BBD7();
            func_0061C49A(0);
            return 0;
        }
    }
    for (local_Cb = 0; local_Cb < 3; local_Cb++) {
        if (D_00DB1FCD[local_Cb] == 255) {
            D_00DB1FCD[local_Cb] = local_4i;
            if (local_4i != 255) {
                local_8 = local_4i;
                D_00DB23C6 |= 1 << local_8;
            }
            D_00CB23A8[D_00CB2014] += 2;
            func_0061BBD7();
            func_0061C49A(1);
            return 0;
        }
    }
    D_00DB1FCF = local_4i;
    if (local_4i != 255) {
        local_8 = local_4i;
        D_00DB23C6 |= 1 << local_8;
    }
    D_00CB23A8[D_00CB2014] += 2;
    func_0061BBD7();
    func_0061C49A(1);
    return 0;
}

/* @draft 0x0061BFB5 ff7 func_0061BFB5 */
int func_0061BFB5(void)
{
    int local_8a;
    u8 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    for (local_8a = 0; local_8a < 3; local_8a++) {
        if (D_00DB1FCD[local_8a] == local_4i) {
            D_00DB1FCD[local_8a] = 255;
            func_0061C49A(1);
            func_0061BBD7();
            D_00CB23A8[D_00CB2014] += 2;
            return 0;
        }
    }
    func_0061C49A(1);
    func_0061BBD7();
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x0061C083 ff7 func_0061C083 */
int func_0061C083(void)
{
    int local_8a;
    u8 local_4i;

    for (local_8a = 0; local_8a < 3; local_8a++) {
        *(u8 *)((char *)&local_4i + local_8a) = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + local_8a + 1);
    }
    func_0061C1DA((u8 *)(int)&local_4i);
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x0061C100 ff7 func_0061C100 */
int func_0061C100(void)
{
    int local_8a;
    u8 local_4i;

    for (local_8a = 0; local_8a < 3; local_8a++) {
        *(u8 *)((char *)&local_4i + local_8a) = func_0060F6C0(local_8a + 1, local_8a + 3);
    }
    func_0061C1DA((u8 *)(int)&local_4i);
    D_00CB23A8[D_00CB2014] += 6;
    return 0;
}

/* @draft 0x0061C172 ff7 func_0061C172 */
int func_0061C172(void)
{
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        func_0060F9ED(local_4i + 1, local_4i + 3, D_00DB1FCD[local_4i]);
    }
    D_00CB23A8[D_00CB2014] += 6;
    return 0;
}

/* @draft 0x0061C1DA ff7 func_0061C1DA */
void func_0061C1DA(u8 *arg0)
{
    int local_Cb;
    int local_8;
    s16 local_4i;

    for (local_8 = 0; local_8 < 3; local_8++) {
        if (arg0[local_8] == 255) {
            continue;
        }
        for (local_Cb = 0; local_Cb < 3; local_Cb++) {
            if (arg0[local_8] == D_00DB1FCD[local_Cb]) {
                D_00DB1FCD[local_Cb] = 255;
            }
        }
    }
    for (local_8 = 0; local_8 < 3; local_8++) {
        if (D_00DB1FCD[local_8] == 255) {
            continue;
        }
        for (local_Cb = 0; local_Cb < 3; local_Cb++) {
            if (arg0[local_Cb] == 255) {
                arg0[local_Cb] = D_00DB1FCD[local_8];
                local_Cb = 3;
            }
        }
    }
    for (local_8 = 0; local_8 < 3; local_8++) {
        if (arg0[local_8] == 254) {
            arg0[local_8] = 255;
        }
        D_00DB1FCD[local_8] = arg0[local_8];
        if (arg0[local_8] != 255) {
            local_4i = arg0[local_8];
            D_00DB23C6 |= 1 << local_4i;
        }
    }
    func_0061C49A(1);
    func_0061BBD7();
}

/* @draft 0x0061C351 ff7 func_0061C351 */
void func_0061C351(u8 *arg0, u8 *arg1, u8 *arg2, u8 *arg3)
{
    int local_10i;
    int local_Cd;
    int local_8e;
    int local_4i;

    local_10i = 0;
    for (local_Cd = 0; local_Cd < 3; local_Cd++) {
        arg2[local_Cd] = 255;
        arg3[local_Cd] = 255;
    }
    local_Cd = 0;
    for (local_4i = 0; local_4i < 3; local_4i++) {
        for (local_8e = 0; local_8e < 3 && !local_10i; local_8e++) {
            if (arg1[local_4i] == arg0[local_8e]) {
                local_10i = 1;
            }
        }
        if (!local_10i) {
            arg2[local_Cd] = arg1[local_4i];
            local_Cd++;
        }
        local_10i = 0;
    }
    local_Cd = 0;
    for (local_4i = 0; local_4i < 3; local_4i++) {
        for (local_8e = 0; local_8e < 3 && !local_10i; local_8e++) {
            if (arg0[local_4i] == arg1[local_8e]) {
                local_10i = 1;
            }
        }
        if (!local_10i) {
            arg3[local_Cd] = arg0[local_4i];
            local_Cd++;
        }
        local_10i = 0;
    }
}

/* @draft 0x0061C49A ff7 func_0061C49A */
void func_0061C49A(int arg0)
{
    int local_8a;
    int local_4i;

    func_0061C351(&D_00DB1818[0], &D_00DB1FCD[0], (u8 *)(int)&local_8a, (u8 *)(int)&local_4i);
    func_0061C52D(&D_00DB1818[0], (u8 *)(int)&local_4i);
    func_0061C58C(&D_00DB1818[0], (u8 *)(int)&local_8a);
    D_00CB1F38 = 1;
}

/* @draft 0x0061C4E7 ff7 func_0061C4E7 */
void func_0061C4E7(void)
{
    int local_8a;
    int local_4i;

    func_0061C351(&D_00DB1FCD[0], &D_00DB1818[0], (u8 *)(int)&local_8a, (u8 *)(int)&local_4i);
    func_0061C52D(&D_00DB1FCD[0], (u8 *)(int)&local_4i);
    func_0061C58C(&D_00DB1FCD[0], (u8 *)(int)&local_8a);
}

/* @draft 0x0061C52D ff7 func_0061C52D */
void func_0061C52D(u8 *arg0, u8 *arg1)
{
    int local_8a;
    int local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        for (local_8a = 0; local_8a < 3; local_8a++) {
            if (arg1[local_4i] == arg0[local_8a]) {
                arg0[local_8a] = 255;
            }
        }
    }
}

/* @draft 0x0061C58C ff7 func_0061C58C */
void func_0061C58C(u8 *arg0, u8 *arg1)
{
    int local_Cb;
    int local_8;
    int local_4i;

    local_Cb = 0;
    for (local_4i = 0; local_4i < 3; local_4i++) {
        for (local_8 = 0; local_8 < 3 && !local_Cb; local_8++) {
            if (arg0[local_8] == 255) {
                arg0[local_8] = arg1[local_4i];
                local_Cb = 1;
            }
        }
        local_Cb = 0;
    }
}

/* @draft 0x0061C606 ff7 func_0061C606 */
int func_0061C606(void)
{
    int local_8a;
    u8 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    for (local_8a = 0; local_8a < 3; local_8a++) {
        if (D_00DB1FCD[local_8a] == local_4i) {
            D_00CB23A8[D_00CB2014] += 3;
            return 0;
        }
    }
    D_00CB23A8[D_00CB2014] += *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) + 2;
    return 0;
}

/* @draft 0x0061C6CE ff7 func_0061C6CE */
int func_0061C6CE(void)
{
    s16 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    if (D_00DB23C6 & 1 << local_4i) {
        D_00CB23A8[D_00CB2014] += 3;
        return 0;
    }
    D_00CB23A8[D_00CB2014] += *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) + 2;
    return 0;
}

/* @draft 0x0061C782 ff7 func_0061C782 */
int func_0061C782(void)
{
    s16 local_Cb;
    s16 local_8;
    s16 local_4i;

    local_Cb = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    if (local_Cb) {
        D_00DB23C6 |= 1 << local_4i;
    } else {
        D_00DB23C6 &= 1 << local_4i ^ 0xffff;
        for (local_8 = 0; local_8 < 3; local_8++) {
            if (D_00DB1FCD[local_8] == local_4i) {
                D_00DB1FCD[local_8] = 255;
            }
        }
    }
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x0061C877 ff7 func_0061C877 */
int func_0061C877(void)
{
    s16 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00DB23C4 |= 1 << local_4i;
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x0061C8DF ff7 func_0061C8DF */
int func_0061C8DF(void)
{
    s16 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00DB23C4 &= 1 << local_4i ^ 0xffff;
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x0061C94D ff7 func_0061C94D */
int func_0061C94D(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        D_00CB2210[D_00CB1220[D_00CB2014]].f5F = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    }
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x0061C9CC ff7 func_0061C9CC */
int func_0061C9CC(void)
{
    switch (*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 6)) {
    case 0:
        D_00CB1088->f16 = func_0060FCDC(1, 2);
        D_00CB1088->f12 = 0;
        D_00CB1088->f13 = 0;
        D_00CB1088->f14 = 0;
        D_00CB1088->f18 = 0;
        D_00CB1088->f1A = 0;
        D_00CB23A8[D_00CB2014] += 7;
        return 0;
        break;
    default:
        D_00CB1088->f18 = D_00CB1088->f16;
        D_00CB1088->f1A = func_0060FCDC(1, 2);
        D_00CB1088->f12 = func_0060FCDC(2, 4);
        D_00CB1088->f14 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 6);
        D_00CB1088->f13 = 0;
        D_00CB23A8[D_00CB2014] += 7;
        return 1;
    }
}

/* @draft 0x0061CB02 ff7 func_0061CB02 */
int func_0061CB02(void)
{
    s16 local_10i;
    s16 local_Cd;
    s16 local_8e;
    u8 local_4i;

    D_00CB1F9C = D_00CB2014;
    local_4i = D_00DB1FCE;
    if (local_4i != 255) {
        local_8e = func_0061D044(D_00CB2048[local_4i], *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1));
    } else {
        local_8e = 1;
    }
    local_4i = D_00DB1FCF;
    if (local_4i != 255) {
        local_10i = func_0061D044(D_00CB2048[local_4i], *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1));
    } else {
        local_10i = 1;
    }
    if (local_8e && local_10i) {
        for (local_Cd = 0; local_Cd < 3; local_Cd++) {
            local_4i = D_00DB1FCD[local_Cd];
            if (local_4i == 255) {
                continue;
            }
            D_00CB1EE0[D_00CB2048[local_4i]] = 0;
            if (!local_Cd) {
                local_8e = D_00CB2048[local_4i];
                if (local_8e != 255) {
                    D_00CB2210[D_00CB1220[local_8e]].f5F = 0;
                }
            }
        }
        D_00CB1088->f32 = D_00CB1ABC;
        D_00CB1F9C = 255;
        D_00CB23A8[D_00CB2014] += 2;
        return 0;
    }
    D_00CB1088->f32 = 1;
    local_4i = D_00DB1FCD[0];
    if (local_4i != 255) {
        local_8e = D_00CB2048[local_4i];
        if (local_8e != 255) {
            D_00CB1EE0[local_8e] = 1;
            D_00CB2210[D_00CB1220[local_8e]].f63 = 0;
            D_00CB2210[D_00CB1220[local_8e]].f70 = 0;
            D_00CB2210[D_00CB1220[local_8e]].f5F = 1;
        }
    }
    return 1;
}

/* @draft 0x0061CD7C ff7 func_0061CD7C */
int func_0061CD7C(void)
{
    s16 local_10i;
    s16 local_Cd;
    s16 local_8e;
    u8 local_4i;

    D_00CB1F9C = D_00CB2014;
    local_4i = D_00DB1FCE;
    if (local_4i == 255) {
        local_8e = 1;
    } else {
        local_8e = func_0061D2F9(D_00CB2048[local_4i], ((int (*)(int, int))func_0060FCDC)(1, 4), ((int (*)(int, int))func_0060FCDC)(2, 6), ((int (*)(int, int))func_0060F6C0)(3, 8), *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 14));
    }
    local_4i = D_00DB1FCF;
    if (local_4i == 255) {
        local_10i = 1;
    } else {
        local_10i = func_0061D2F9(D_00CB2048[local_4i], ((int (*)(int, int))func_0060FCDC)(4, 9), ((int (*)(int, int))func_0060FCDC)(5, 11), ((int (*)(int, int))func_0060F6C0)(6, 13), *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 14));
    }
    if (local_8e && local_10i) {
        for (local_Cd = 0; local_Cd < 3; local_Cd++) {
            local_4i = D_00DB1FCD[local_Cd];
            if (local_4i == 255) {
                continue;
            }
            D_00CB1EE0[D_00CB2048[local_4i]] = 0;
            if (!local_Cd) {
                local_8e = D_00CB2048[local_4i];
                if (local_8e != 255) {
                    D_00CB2210[D_00CB1220[local_8e]].f5F = 0;
                }
            }
        }
        D_00CB1088->f32 = D_00CB1ABC;
        D_00CB1F9C = 255;
        D_00CB23A8[D_00CB2014] += 15;
        return 0;
    }
    D_00CB1088->f32 = 1;
    local_4i = D_00DB1FCD[0];
    if (local_4i != 255) {
        local_8e = D_00CB2048[local_4i];
        if (local_8e != 255) {
            D_00CB1EE0[local_8e] = 1;
            D_00CB2210[D_00CB1220[local_8e]].f63 = 0;
            D_00CB2210[D_00CB1220[local_8e]].f70 = 0;
            D_00CB2210[D_00CB1220[local_8e]].f5F = 1;
        }
    }
    return 1;
}

/* @draft 0x0061D044 ff7 func_0061D044 */
int func_0061D044(s16 arg0, s16 arg1)
{
    u8 local_30;
    s16 local_2Cj;
    u8 local_28e;
    int local_24p[4];
    int local_14o;
    int local_10m[4];

    local_28e = D_00DB1FCD[0];
    if (local_28e == 255) {
        return 1;
    }
    local_2Cj = D_00CB2048[local_28e];
    if (local_2Cj == 255 || arg0 == 255) {
        return 1;
    }
    switch (D_00CB1EE0[arg0]) {
    case 0:
        func_00649600((S_00649600_8 *)(int)local_10m, D_00CB2210[D_00CB1220[arg0]].f0C >> 12, D_00CB2210[D_00CB1220[arg0]].f10 >> 12, D_00CB2210[D_00CB1220[arg0]].f14 >> 12);
        func_00649600((S_00649600_8 *)(int)local_24p, D_00CB2210[D_00CB1220[local_2Cj]].f0C >> 12, D_00CB2210[D_00CB1220[local_2Cj]].f10 >> 12, D_00CB2210[D_00CB1220[local_2Cj]].f14 >> 12);
        local_30 = func_00636485((S_006377E9_C *)(int)local_10m, (S_006377E9_10 *)(int)local_24p, (int *)(int)&local_14o);
        func_0061DA9C(arg0, D_00CB2210[D_00CB1220[arg0]].f38, local_30);
        D_00CB1EE0[arg0] = 2;
        break;
    case 1:
        if (func_0061D9EA(arg0)) {
            D_00CB2210[D_00CB1220[arg0]].f5F = 1;
            D_00CB2210[D_00CB1220[arg0]].f61 = 1;
            D_00CB2210[D_00CB1220[arg0]].f62 = 0;
            D_00CB1EE0[arg0] = 3;
            return 1;
        }
        break;
    case 2:
        if (func_0061DC7E(arg0)) {
            func_0061D429(arg0, D_00CB2210[D_00CB1220[local_2Cj]].f0C >> 12, D_00CB2210[D_00CB1220[local_2Cj]].f10 >> 12, arg1, 0);
            D_00CB1EE0[arg0] = 1;
        }
        break;
    case 3:
        return 1;
    }
    return 0;
}

/* @draft 0x0061D2F9 ff7 func_0061D2F9 */
int func_0061D2F9(s16 arg0, s16 arg1, s16 arg2, u8 arg3, s16 arg4)
{
    if (arg0 == 255) {
        return 1;
    }
    switch (D_00CB1EE0[arg0]) {
    case 0:
        func_0061D429(arg0, arg1, arg2, arg4, 1);
        D_00CB1EE0[arg0] = 1;
        break;
    case 1:
        if (func_0061D9EA(arg0)) {
            D_00CB2210[D_00CB1220[arg0]].f5F = 0;
            D_00CB2210[D_00CB1220[arg0]].f61 = 0;
            func_0061DA9C(arg0, D_00CB2210[D_00CB1220[arg0]].f38, arg3);
            D_00CB1EE0[arg0] = 2;
        }
        break;
    case 2:
        if (func_0061DC7E(arg0)) {
            D_00CB1EE0[arg0] = 3;
            return 1;
        }
        break;
    case 3:
        return 1;
    }
    return 0;
}

/* @draft 0x0061D429 ff7 func_0061D429 */
void func_0061D429(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4)
{
    s16 local_2Cl;
    u8 local_28;
    int local_24c[4];
    int local_14n;
    int local_10m[4];

    local_28 = D_00DB1FCD[0];
    if (local_28 == 255) {
    } else {
        local_2Cl = D_00CB2048[local_28];
        if (local_2Cl == 255) {
        } else {
            D_00CB2210[D_00CB1220[arg0]].f62 = 1;
            D_00CB2210[D_00CB1220[arg0]].f5F = 1;
            D_00CB2210[D_00CB1220[arg0]].f61 = 1;
            if (arg4) {
                D_00CB2210[D_00CB1220[arg0]].f0C = D_00CB2210[D_00CB1220[local_2Cl]].f0C;
                D_00CB2210[D_00CB1220[arg0]].f10 = D_00CB2210[D_00CB1220[local_2Cl]].f10;
                D_00CB2210[D_00CB1220[arg0]].f14 = D_00CB2210[D_00CB1220[local_2Cl]].f14;
                D_00CB2210[D_00CB1220[arg0]].f78 = D_00CB2210[D_00CB1220[local_2Cl]].f78;
            }
            D_00CB2210[D_00CB1220[arg0]].f6E = 0;
            D_00CB2210[D_00CB1220[arg0]].f37 = 0;
            D_00CB2210[D_00CB1220[arg0]].f7C = arg1 << 12;
            D_00CB2210[D_00CB1220[arg0]].f80 = arg2 << 12;
            D_00CB0C40[D_00CB1220[arg0]] = D_00CB2210[D_00CB1220[arg0]].f76;
            func_00649600((S_00649600_8 *)(int)local_10m, D_00CB2210[D_00CB1220[arg0]].f0C >> 12, D_00CB2210[D_00CB1220[arg0]].f10 >> 12, D_00CB2210[D_00CB1220[arg0]].f14 >> 12);
            func_00649600((S_00649600_8 *)(int)local_24c, arg1, arg2, D_00CB2210[D_00CB1220[arg0]].f14 >> 12);
            func_00636485((S_006377E9_C *)(int)local_10m, (S_006377E9_10 *)(int)local_24c, (int *)(int)&local_14n);
            D_00CB2210[D_00CB1220[arg0]].f76 = local_14n * 256 / arg3;
            if (D_00CB2210[D_00CB1220[arg0]].f76 > 0x600) {
                if (D_00CB2210[D_00CB1220[arg0]].f64 != 2) {
                    D_00CB2210[D_00CB1220[arg0]].f64 = 2;
                    D_00CB2210[D_00CB1220[arg0]].f66 = 16;
                    D_00CB2210[D_00CB1220[arg0]].f68 = 0;
                    if (D_00CF0DE8) {
                        func_00638B1B((S_0063E1EB_m184 *)((int)D_00CF0DE8 + D_00CB1220[arg0] * 400), D_00CB2210[D_00CB1220[arg0]].f64);
                        D_00CB2210[D_00CB1220[arg0]].f6A = D_00CF0DE8[D_00CB1220[arg0]].f178->f08 - 1;
                    }
                }
            } else if (D_00CB2210[D_00CB1220[arg0]].f64 != 1) {
                D_00CB2210[D_00CB1220[arg0]].f64 = 1;
                D_00CB2210[D_00CB1220[arg0]].f66 = 16;
                D_00CB2210[D_00CB1220[arg0]].f68 = 0;
                if (D_00CF0DE8) {
                    func_00638B1B((S_0063E1EB_m184 *)((int)D_00CF0DE8 + D_00CB1220[arg0] * 400), D_00CB2210[D_00CB1220[arg0]].f64);
                    D_00CB2210[D_00CB1220[arg0]].f6A = D_00CF0DE8[D_00CB1220[arg0]].f178->f08 - 1;
                }
            }
            D_00CB2030[D_00CB1220[arg0]] = 1;
            D_00CB2210[D_00CB1220[arg0]].f63 = 1;
            D_00CB2210[D_00CB1220[arg0]].f70 = 0;
        }
    }
}

/* @draft 0x0061D9EA ff7 func_0061D9EA */
int func_0061D9EA(s16 arg0)
{
    if (D_00CB2210[D_00CB1220[arg0]].f70 == 2) {
        D_00CB2210[D_00CB1220[arg0]].f63 = 0;
        D_00CB2210[D_00CB1220[arg0]].f70 = 0;
        D_00CB2030[D_00CB1220[arg0]] = 0;
        D_00CB2210[D_00CB1220[arg0]].f76 = D_00CB0C40[D_00CB1220[arg0]];
        return 1;
    }
    return 0;
}

/* @draft 0x0061DA9C ff7 func_0061DA9C */
void func_0061DA9C(s16 arg0, u8 arg1, u8 arg2)
{
    s16 local_4i;

    if (D_00CB1220[arg0] == 255) {
    } else {
        D_00CB2210[D_00CB1220[arg0]].f3C = arg1;
        D_00CB2210[D_00CB1220[arg0]].f3B = 2;
        D_00CB2210[D_00CB1220[arg0]].f3A = 0;
        D_00CB2210[D_00CB1220[arg0]].f39 = 16;
        D_00CB2210[D_00CB1220[arg0]].f3E = arg2;
        local_4i = D_00CB2210[D_00CB1220[arg0]].f3E - D_00CB2210[D_00CB1220[arg0]].f3C;
        if (local_4i < 0) {
            local_4i ^= 0xffff;
            local_4i++;
        }
        if (local_4i > 128) {
            if (D_00CB2210[D_00CB1220[arg0]].f3E > D_00CB2210[D_00CB1220[arg0]].f3C) {
                D_00CB2210[D_00CB1220[arg0]].f3E += 0xff00;
            } else {
                D_00CB2210[D_00CB1220[arg0]].f3E += 256;
            }
        }
    }
}

/* @draft 0x0061DC7E ff7 func_0061DC7E */
int func_0061DC7E(s16 arg0)
{
    if (D_00CB1220[arg0] == 255) {
        return 1;
    }
    if (D_00CB2210[D_00CB1220[arg0]].f3B == 3) {
        D_00CB2210[D_00CB1220[arg0]].f3B = 0;
        D_00CB2210[D_00CB1220[arg0]].f3A = 0;
        D_00CB2210[D_00CB1220[arg0]].f39 = 0;
        return 1;
    }
    return 0;
}

/* @draft 0x0061DD24 ff7 func_0061DD24 */
int func_0061DD24(void)
{
    D_00CB1088->f4C = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 7);
    switch (D_00CB1088->f4C) {
    case 0:
        break;
    case 1:
    case 5:
    case 7:
    case 9:
        D_00CB1088->f4E = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 8) + 1;
        break;
    case 2:
    case 6:
    case 8:
    case 10:
        D_00CB1088->f4E = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 8);
    }
    D_00CB1088->f50 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 6);
    D_00CB1088->f52 = func_0060F6C0(1, 3);
    D_00CB1088->f54 = func_0060F6C0(2, 4);
    D_00CB1088->f56 = func_0060F6C0(4, 5);
    if ((D_00CB1088->f4C == 1 || D_00CB1088->f4C == 2) && ((D_00CB1088->f52 < 220 && D_00CB1088->f52 > 20) || ((D_00CB1088->f54 < 220 && D_00CB1088->f54 > 20) || (D_00CB1088->f56 < 220 && D_00CB1088->f56 > 20)))) {
        D_00CF11A0 = 1;
    }
    if ((D_00CF0B18 == 332 || D_00CF0B18 == 720) && (D_00CB1088->f4C == 1 && (D_00CB1088->f52 == 255 && (D_00CB1088->f54 == 255 && D_00CB1088->f56 == 255)))) {
        D_00CB1088->f4C = 0;
    }
    if (D_00CF0B18 == 139 && (D_00CB1088->f4C == 2 && (D_00CB1088->f52 == 250 && (D_00CB1088->f54 == 250 && D_00CB1088->f56 == 250)))) {
        D_00CB1088->f4C = 0;
    }
    if (D_00CB1088->f4C == 7 || D_00CB1088->f4C == 8) {
        D_00CF11A4 = 1;
    }
    D_00CB23A8[D_00CB2014] += 9;
    return 0;
}

/* @draft 0x0061E009 ff7 func_0061E009 */
int func_0061E009(void)
{
    D_00CB1088->f4C = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
    D_00CB1088->f5E = func_0060F6C0(1, 4);
    D_00CB1088->f60 = func_0060F6C0(2, 5);
    D_00CB1088->f62 = func_0060F6C0(3, 6);
    D_00CB1088->f4E = 0;
    D_00CB1088->f50 = func_0060FCDC(4, 7);
    D_00CB23A8[D_00CB2014] += 9;
    return 0;
}

/* @draft 0x0061E0CC ff7 func_0061E0CC */
int func_0061E0CC(void)
{
    switch (D_00CB1088->f4C) {
    case 0:
    case 4:
        D_00CB23A8[D_00CB2014]++;
        return 0;
        break;
    case 1:
    case 5:
    case 7:
    case 9:
        if (!D_00CB1088->f4E) {
            D_00CB23A8[D_00CB2014]++;
            return 0;
            break;
        }
        return 1;
        break;
    case 2:
    case 6:
    case 8:
    case 10:
        if (D_00CB1088->f4E >= 255) {
            D_00CB23A8[D_00CB2014]++;
            return 0;
            break;
        }
        return 1;
        break;
    default:
        if (D_00CB1088->f4E == D_00CB1088->f50) {
            D_00CB23A8[D_00CB2014]++;
            return 0;
            break;
        }
        return 1;
    }
}

/* @draft 0x0061E20F ff7 func_0061E20F */
int func_0061E20F(void)
{
    s16 local_Cb;
    s16 local_8;
    s16 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    local_4i |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) * 256;
    local_8 = local_4i / 8;
    local_Cb = local_4i % 8;
    if (*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3)) {
        *(u8 *)((char *)D_00CB1088 + local_8 + 178) |= 1 << local_Cb;
    } else {
        *(u8 *)((char *)D_00CB1088 + local_8 + 178) &= 1 << local_Cb ^ 0xff;
    }
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x0061E336 ff7 func_0061E336 */
int func_0061E336(void)
{
    s16 local_4i;

    local_4i = func_0060F6C0(1, 3);
    local_4i *= 3;
    func_0060F9ED(2, 4, D_00910698[local_4i]);
    func_0060F9ED(3, 5, D_00910699[local_4i]);
    func_0060F9ED(4, 6, D_0091069A[local_4i]);
    D_00CB23A8[D_00CB2014] += 7;
    return 0;
}

/* @draft 0x0061E3C9 ff7 func_0061E3C9 */
int func_0061E3C9(void)
{
    s16 local_4i;

    local_4i = func_0060F6C0(1, 3);
    local_4i *= 3;
    D_00910698[local_4i] = func_0060F6C0(2, 4);
    D_00910699[local_4i] = func_0060F6C0(3, 5);
    D_0091069A[local_4i] = func_0060F6C0(4, 6);
    D_00CB23A8[D_00CB2014] += 7;
    return 0;
}

/* @draft 0x0061E458 ff7 func_0061E458 */
int func_0061E458(void)
{
    ((int (*)(int, int, s16))func_0061028E)(2, 2, D_00CB1088->f64);
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x0061E499 ff7 func_0061E499 */
int func_0061E499(void)
{
    s16 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
    if (local_4i & 1) {
        D_00CB1088->f8A = 1;
        D_00CB1088->f8E = func_0060F6C0(1, 4);
        D_00CB1088->f94 = func_0060F6C0(2, 5);
    } else {
        D_00CB1088->f8A = 0;
    }
    if (local_4i & 2) {
        D_00CB1088->f98 = 1;
        D_00CB1088->f9C = func_0060F6C0(3, 6);
        D_00CB1088->fA2 = func_0060F6C0(4, 7);
    } else {
        D_00CB1088->f98 = 0;
    }
    D_00CB23A8[D_00CB2014] += 8;
    return 0;
}

/* @draft 0x0061E5A9 ff7 func_0061E5A9 */
int func_0061E5A9(void)
{
    s16 local_4i;

    local_4i = func_0060F6C0(2, 4) * 512;
    local_4i |= func_0060FCDC(1, 2);
    func_006C21BA(local_4i);
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x0061E612 ff7 func_0061E612 */
int func_0061E612(void)
{
    s16 local_4i;

    local_4i = func_0060F6C0(2, 4) * 512;
    local_4i |= func_0060FCDC(1, 2);
    func_006C201F(local_4i);
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x0061E67B ff7 func_0061E67B */
int func_0061E67B(void)
{
    u16 local_4i;

    local_4i = func_0060FCDC(1, 2);
    local_4i = func_006C2117(local_4i);
    if (local_4i == 0xffff) {
        local_4i = 0;
    }
    func_0060F9ED(2, 4, local_4i >> 9 & 0x7f);
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode with a second number that chooses one of eleven actions.
 * HOW: 255 and 250 pass 512 numbers with the bits 0xc600 to func_006C201F or func_006C21BA, 249 passes 80 numbers to
 *      func_006C22AA, 254 and 253 call one function, 252, 251 and 245 set one global, 248 and 247 write and read
 *      D_00DB240C, and 246 copies a text into D_00DB1EC4, at one of five places 256 bytes apart. Any other number is
 *      skipped.
 * Entry: nothing; the arguments stand at the entity's script place. Exit: 0. */
/* @implements 0x0061E6FC ff7 func_0061E6FC */
int func_0061E6FC(void)
{
    u16 local_14i;
    u16 local_10d;
    int local_Cf;
    u16 local_8f;
    u8 *local_4i;

    switch ((u32)*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1)) {
    case 255:
        for (local_Cf = 0; local_Cf < 512; local_Cf++) {
            local_8f = local_Cf;
            local_8f |= 0xc600;
            func_006C201F(local_8f);
        }
        D_00CB23A8[D_00CB2014] += 2;
        return 0;
        break;
    case 254:
        func_0060BB0B();
        D_00CB23A8[D_00CB2014] += 2;
        return 0;
        break;
    case 253:
        func_00633879(*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2), *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3));
        D_00CB23A8[D_00CB2014] += 4;
        return 0;
        break;
    case 252:
        D_00CB2218 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
        D_00CB23A8[D_00CB2014] += 3;
        return 0;
        break;
    case 251:
        D_00CB121C = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
        D_00CB23A8[D_00CB2014] += 3;
        return 0;
        break;
    case 250:
        for (local_Cf = 0; local_Cf < 512; local_Cf++) {
            local_8f = local_Cf;
            local_8f |= 0xc600;
            func_006C21BA(local_8f);
        }
        D_00CB23A8[D_00CB2014] += 2;
        return 0;
        break;
    case 249:
        for (local_Cf = 0; local_Cf < 80; local_Cf++) {
            func_006C22AA(local_Cf);
        }
        D_00CB23A8[D_00CB2014] += 2;
        return 0;
        break;
    case 248:
        D_00DB240C = 255 - func_0060F6C0(4, 3);
        D_00CB23A8[D_00CB2014] += 4;
        return 0;
        break;
    case 247:
        func_0060F9ED(4, 3, 255 - D_00DB240C);
        D_00CB23A8[D_00CB2014] += 4;
        return 0;
        break;
    case 246:
        local_4i = func_006C1B78(func_0060F6C0(3, 3));
        local_10d = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 5);
        local_14i = 0;
        switch ((u32)(*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) & 0xf)) {
        case 15:
            local_14i += 256;
        case 13:
            local_14i += 256;
        case 11:
            local_14i += 256;
        case 3:
            local_14i += 256;
        }
        for (local_Cf = 0; local_Cf < local_10d; local_Cf++) {
            *(u8 *)((char *)D_00DB1EC4 + local_14i + local_Cf) = *local_4i;
            local_4i++;
        }
        *(u8 *)((char *)D_00DB1EC4 + local_14i + local_Cf) = 255;
        D_00CB23A8[D_00CB2014] += 6;
        return 0;
        break;
    case 245:
        D_00CB1218 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
        D_00CB23A8[D_00CB2014] += 3;
        return 0;
        break;
    default:
        D_00CB23A8[D_00CB2014] += 2;
        return 0;
    }
}

/* @draft 0x0061EC1C ff7 func_0061EC1C */
int func_0061EC1C(void)
{
    switch (*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2)) {
    case 2:
        D_00CB1088->fA6 = func_0060FCDC(1, 3);
        D_00CB1088->fA8 = func_0060FCDC(2, 5);
        break;
    case 3:
        D_00CB1088->fAA = func_0060FCDC(1, 3);
        D_00CB1088->fAC = func_0060FCDC(2, 5);
    }
    D_00CB23A8[D_00CB2014] += 7;
    return 0;
}

/* @draft 0x0061ECDB ff7 func_0061ECDB */
int func_0061ECDB(void)
{
    switch (*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2)) {
    case 2:
        D_00CB1088->fB0 = func_0060FCDC(1, 3);
        break;
    case 3:
        D_00CB1088->fAE = func_0060FCDC(1, 3);
    }
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x0061ED68 ff7 func_0061ED68 */
int func_0061ED68(void)
{
    int local_8a;
    int local_4i;

    local_8a = func_0060F6C0(1, 3);
    local_8a |= func_0060F6C0(2, 4) * 256;
    local_8a |= func_0060F6C0(3, 5) << 16;
    local_8a |= func_0060F6C0(4, 6) << 24;
    local_4i = func_006C22AA(local_8a);
    if (local_4i == -1) {
        D_00DB21E3 = 0;
    } else {
        D_00DB21E3 = 1;
    }
    D_00CB23A8[D_00CB2014] += 7;
    return 0;
}

/* @draft 0x0061EE24 ff7 func_0061EE24 */
int func_0061EE24(void)
{
    int local_4i;

    local_4i = func_0060F6C0(1, 3);
    local_4i |= func_0060F6C0(2, 4) * 256;
    local_4i |= func_0060F6C0(3, 5) << 16;
    local_4i |= func_0060F6C0(4, 6) << 24;
    func_006C24AD(local_4i, *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 7));
    D_00CB23A8[D_00CB2014] += 8;
    return 0;
}

/* @draft 0x0061EEE4 ff7 func_0061EEE4 */
int func_0061EEE4(void)
{
    int local_8a;
    int local_4i;

    local_8a = func_0060F6C0(1, 4);
    local_8a |= func_0060F6C0(2, 5) * 256;
    local_8a |= func_0060F6C0(3, 6) << 16;
    local_8a |= func_0060F6C0(4, 7) << 24;
    local_4i = func_006C24B4(local_8a, *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 8));
    func_0060F9ED(6, 9, local_4i);
    D_00CB23A8[D_00CB2014] += 10;
    return 0;
}

/* @draft 0x0061EFBA ff7 func_0061EFBA */
int func_0061EFBA(void)
{
    switch (D_00CB1088->f01) {
    case 0:
        D_00CB1088->f01 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
        D_00CB1088->f02 = func_0060F6C0(2, 3);
        D_00CB1088->f26 = 0;
        D_00CB0D68 = 1;
        if (D_00CB1088->f01 == 9 && !D_00CB1088->f02) {
            D_00CB23A8[D_00CB2014] += 4;
        }
        return 1;
        break;
    default:
        if (D_00CB1088->f01 == *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2)) {
            if (D_00CB1088->f26 == 2) {
                D_00CB23A8[D_00CB2014] += 4;
                D_00CB1088->f01 = 0;
                D_00CB1088->f26 = 0;
                func_0061C4E7();
                return 0;
                break;
            }
        } else if (*(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) == 20 && D_00CB1088->f01 == 4) {
            D_00CB1088->f01 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
            D_00CB1088->f26 = 0;
        }
        return 1;
    }
}

/* @draft 0x0061F15A ff7 func_0061F15A */
int func_0061F15A(void)
{
    D_00CB1088->f34 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x0061F1A8 ff7 func_0061F1A8 */
int func_0061F1A8(void)
{
    s16 local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    if (local_4i < 3) {
        local_4i = D_00DB1818[local_4i];
        func_0060F9ED(2, 3, local_4i);
    }
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x0061F220 ff7 func_0061F220 */
int func_0061F220(void)
{
    s16 local_8a;
    s16 local_4i;

    local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    local_4i = (u8)((int (*)(int, int))func_0060F6C0)(1, 3);
    *(u8 *)((char *)D_00CB1290 + local_8a * 8 + local_4i) = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1) & 0xf;
    *(s16 *)((char *)D_00CB1F50 + local_8a * 16 + local_4i * 2) = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode that stores the bank and the address of a variable in two tables.
 * HOW: Keeps the bank in D_00CB1290 and the address, two bytes with the lower first, in D_00CB1F50. Each row
 *      has eight places.
 * Entry: nothing; the arguments stand at the entity's script place. Exit: 0. */
/* @implements 0x0061F2E7 ff7 func_0061F2E7 */
int func_0061F2E7(void)
{
    s16 local_8a;
    s16 local_4i;

    local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    local_4i = (u8)((int (*)(int, int))func_0060F6C0)(1, 3);
    *(u8 *)((char *)D_00CB1290 + local_8a * 8 + local_4i) = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1) & 0xf;
    *(s16 *)((char *)D_00CB1F50 + local_8a * 16 + local_4i * 2) = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
    *(s16 *)((char *)D_00CB1F50 + local_8a * 16 + local_4i * 2) |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 5) * 256;
    D_00CB23A8[D_00CB2014] += 6;
    return 0;
}

/* @draft 0x0061F3FC ff7 func_0061F3FC */
int func_0061F3FC(void)
{
    int local_4i;

    local_4i = func_00661FF8(func_0060FCDC(1, 3));
    local_4i *= func_0060FCDC(2, 5);
    local_4i += func_0060FCDC(3, 7);
    func_0061028E(4, 9, local_4i >> 12);
    D_00CB23A8[D_00CB2014] += 10;
    return 0;
}

/* @draft 0x0061F486 ff7 func_0061F486 */
int func_0061F486(void)
{
    int local_4i;

    local_4i = func_00661FBD(func_0060FCDC(1, 3));
    local_4i *= func_0060FCDC(2, 5);
    local_4i += func_0060FCDC(3, 7);
    func_0061028E(4, 9, local_4i >> 12);
    D_00CB23A8[D_00CB2014] += 10;
    return 0;
}

/* @draft 0x0061F510 ff7 func_0061F510 */
int func_0061F510(void)
{
    int local_8a;
    u8 local_4i;

    for (local_8a = 0; local_8a < 3; local_8a++) {
        *(u8 *)((char *)&local_4i + local_8a) = D_00DB1818[local_8a];
    }
    for (local_8a = 0; local_8a < 3; local_8a++) {
        D_00DB1818[local_8a] = local_8a;
    }
    func_0061F620();
    for (local_8a = 0; local_8a < 3; local_8a++) {
        D_00DB1818[local_8a] = local_8a + 3;
    }
    func_0061F620();
    for (local_8a = 0; local_8a < 3; local_8a++) {
        D_00DB1818[local_8a] = local_8a + 6;
    }
    func_0061F620();
    for (local_8a = 0; local_8a < 3; local_8a++) {
        D_00DB1818[local_8a] = *(u8 *)((char *)&local_4i + local_8a);
    }
    func_0061F620();
    D_00CB23A8[D_00CB2014]++;
    return 0;
}

/* @draft 0x0061F620 ff7 func_0061F620 */
void func_0061F620(void)
{
    int local_Cb;
    int local_8;
    int local_4i;

    func_0061F6A9();
    for (local_8 = 0; local_8 < 3; local_8++) {
        func_006C1C2A(local_8, 0x2710);
        func_006C1D7F(local_8, 0x2710);
        local_Cb = D_00DB1818[local_8];
        if (local_Cb == 255) {
            continue;
        }
        local_4i = D_0090AFE8[local_Cb];
        if (local_4i > 8) {
            continue;
        }
        D_00DB1374[local_4i].f1F = 0;
    }
}

/* @draft 0x0061F6A9 ff7 func_0061F6A9 */
void func_0061F6A9(void)
{
    s16 local_4i;

    for (local_4i = 0; local_4i < 3; local_4i++) {
        if (D_00DB1818[local_4i] == 255) {
            continue;
        }
        func_006BB61B(local_4i);
        func_005CB23C(local_4i);
    }
    func_005CB097();
}

/* @draft 0x0061F703 ff7 func_0061F703 */
int func_0061F703(void)
{
    int local_4i;

    func_0061F6A9();
    for (local_4i = 0; local_4i < 3; local_4i++) {
        func_006C1C2A(local_4i, 0x2710);
        func_006C1D7F(local_4i, 0x2710);
    }
    D_00CB23A8[D_00CB2014]++;
    return 0;
}

/* WHAT IT DOES: Opcode that passes an amount for one character to func_006C1D7F.
 * HOW: Finds the character's place in the party of three. A character who is not there is left out.
 * Entry: nothing; the arguments stand at the entity's script place. Exit: 0. */
/* @implements 0x0061F771 ff7 func_0061F771 */
int func_0061F771(void)
{
    int local_8a;
    int local_4i;

    func_0061F6A9();
    local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    if (D_00DB1FCD[local_8a] != 255) {
        local_8a = D_00DB1FCD[local_8a];
        for (local_4i = 0; local_4i < 3; local_4i++) {
            if (D_00DB1818[local_4i] == local_8a) {
                ((void (*)(int, int))func_006C1D7F)(local_4i, func_0060FCDC(2, 3));
            }
        }
    }
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x0061F82C ff7 func_0061F82C */
int func_0061F82C(void)
{
    int local_8a;
    int local_4i;

    func_0061F6A9();
    local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    if (D_00DB1FCD[local_8a] != 255) {
        local_8a = D_00DB1FCD[local_8a];
        for (local_4i = 0; local_4i < 3; local_4i++) {
            if (D_00DB1818[local_4i] == local_8a) {
                func_006C1CE7(local_4i, func_0060FCDC(2, 3));
            }
        }
    }
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* WHAT IT DOES: Opcode that passes an amount for one character to func_006C1C2A.
 * HOW: Finds the character's place in the party of three. A character who is not there is left out.
 * Entry: nothing; the arguments stand at the entity's script place. Exit: 0. */
/* @implements 0x0061F8E7 ff7 func_0061F8E7 */
int func_0061F8E7(void)
{
    int local_8a;
    int local_4i;

    func_0061F6A9();
    local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    if (D_00DB1FCD[local_8a] != 255) {
        local_8a = D_00DB1FCD[local_8a];
        for (local_4i = 0; local_4i < 3; local_4i++) {
            if (D_00DB1818[local_4i] == local_8a) {
                ((void (*)(int, int))func_006C1C2A)(local_4i, func_0060FCDC(2, 3));
            }
        }
    }
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x0061F9A2 ff7 func_0061F9A2 */
int func_0061F9A2(void)
{
    int local_8a;
    int local_4i;

    func_0061F6A9();
    local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    if (D_00DB1FCD[local_8a] != 255) {
        local_8a = D_00DB1FCD[local_8a];
        for (local_4i = 0; local_4i < 3; local_4i++) {
            if (D_00DB1818[local_4i] == local_8a) {
                func_006C1B92(local_4i, func_0060FCDC(2, 3));
            }
        }
    }
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x0061FA5D ff7 func_0061FA5D */
int func_0061FA5D(void)
{
    int local_4i;

    local_4i = (u16)func_0060FCDC(1, 2);
    local_4i |= (u16)func_0060FCDC(2, 4) << 16;
    func_006C1E79(local_4i);
    D_00CB23A8[D_00CB2014] += 6;
    return 0;
}

/* @draft 0x0061FAC6 ff7 func_0061FAC6 */
int func_0061FAC6(void)
{
    int local_4i;

    local_4i = (u16)func_0060FCDC(1, 2);
    local_4i |= (u16)func_0060FCDC(2, 4) << 16;
    func_006C1E3C(local_4i);
    D_00CB23A8[D_00CB2014] += 6;
    return 0;
}

/* @draft 0x0061FB2F ff7 func_0061FB2F */
int func_0061FB2F(void)
{
    u32 local_4i;

    local_4i = func_006C1EA9();
    func_0061028E(1, 2, local_4i & 0xffff);
    func_0061028E(2, 3, (u16)(local_4i >> 16));
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* @draft 0x0061FB93 ff7 func_0061FB93 */
int func_0061FB93(void)
{
    ((int (*)(int, int, s16))func_0061028E)(1, 2, D_00CF2854->fA4);
    func_0060F9ED(2, 3, D_00CF2854->f9E);
    D_00CB23A8[D_00CB2014] += 4;
    return 0;
}

/* WHAT IT DOES: Opcode that tells the script whether func_0073DCFC or func_00739073 says yes.
 * HOW: Writes 1 to the variable when one of them does, else 0.
 * Entry: nothing; the argument stands at the entity's script place. Exit: 0. */
/* @implements 0x0061FBEF ff7 func_0061FBEF */
int func_0061FBEF(void)
{
    u8 busy;

    if (func_0073DCFC() || func_00739073()) {
        busy = 1;
    } else {
        busy = 0;
    }
    func_0060F9ED(2, 2, busy);
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x0061FC48 ff7 func_0061FC48 */
int func_0061FC48(void)
{
    int local_4i;

    local_4i = func_0060F6C0(1, 3) * 60 * 60;
    local_4i += func_0060F6C0(2, 4) * 60;
    local_4i += func_0060F6C0(4, 5);
    D_00DB1EA4 = local_4i;
    D_00CB23A8[D_00CB2014] += 6;
    return 0;
}

/* @draft 0x0061FCCC ff7 func_0061FCCC */
int func_0061FCCC(void)
{
    int local_4i;

    local_4i = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00CF0C68[local_4i].f1B = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    D_00CF0C68[local_4i].f28 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
    D_00CF0C68[local_4i].f2A = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4);
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x0061FD96 ff7 func_0061FD96 */
int func_0061FD96(void)
{
    int local_8a;
    int local_4i;

    local_8a = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    local_4i = func_0060FCDC(1, 3);
    local_4i |= func_0060FCDC(2, 5) << 16;
    D_00CF0C68[local_8a].f20 = local_4i;
    D_00CF0C68[local_8a].f1D = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 7);
    D_00CB23A8[D_00CB2014] += 8;
    return 0;
}

/* @draft 0x0061FE47 ff7 func_0061FE47 */
int func_0061FE47(void)
{
    D_00CB1088->f3E = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00CB1088->f3D = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x0061FEBD ff7 func_0061FEBD */
int func_0061FEBD(void)
{
    D_00CB1088->f3E = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00CB1088->f3E |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2) * 256;
    D_00CB1088->f3D = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
    D_00CB1088->f3D |= *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 4) * 256;
    D_00CB23A8[D_00CB2014] += 5;
    return 0;
}

/* @draft 0x0061FF9C ff7 func_0061FF9C */
int func_0061FF9C(void)
{
    ((int (*)(int, int, u16))func_0061028E)(2, 2, D_00DAAB72);
    D_00CB23A8[D_00CB2014] += 3;
    return 0;
}

/* @draft 0x0061FFD9 ff7 func_0061FFD9 */
int func_0061FFD9(void)
{
    D_00CB1088->f3C = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x00620027 ff7 func_00620027 */
int func_00620027(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        D_00CB2210[D_00CB1220[D_00CB2014]].f08 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    }
    D_00CB23A8[D_00CB2014] += 2;
    return 0;
}

/* @draft 0x006200A6 ff7 func_006200A6 */
int func_006200A6(void)
{
    u8 local_10i;
    u8 local_Cd;
    s16 local_8e;
    u8 local_4i;

    local_8e = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 1);
    if (D_00CB1220[D_00CB2014] != 255) {
        if (D_00CF0DE8) {
            D_00CF0DE8[D_00CB1220[D_00CB2014]].f21 = *(u8 *)((char *)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 2);
            local_10i = D_00CF0DE8[D_00CB1220[D_00CB2014]].f21;
        }
        D_00CB2210[D_00CB1220[D_00CB2014]].f00 = 1;
        D_00CB2210[D_00CB1220[D_00CB2014]].f02 = 0;
        D_00CB2210[D_00CB1220[D_00CB2014]].f04 = (P_00CB2210_4 *)((int)D_00CB0C98 + D_00CB23A8[D_00CB2014] + 3);
    }
    if (!local_10i) {
        if (D_00CB2210[D_00CB1220[D_00CB2014]].f04->f00 == 1 && (D_00CB2210[D_00CB1220[D_00CB2014]].f04->f01 == 1 && !D_00CB2210[D_00CB1220[D_00CB2014]].f04->f02)) {
            D_00CB2210[D_00CB1220[D_00CB2014]].f08 = 0;
            D_00CB2210[D_00CB1220[D_00CB2014]].f0A = 0;
        } else {
            local_Cd = D_00CB2210[D_00CB1220[D_00CB2014]].f04->f00;
            local_4i = D_00CB2210[D_00CB1220[D_00CB2014]].f04->f01;
            D_00CB2210[D_00CB1220[D_00CB2014]].f08 = 1;
            if (local_Cd >= 1 && (local_Cd <= 2 && (local_4i >= 1 && local_4i <= 2))) {
                D_00CF1738 = local_Cd;
                D_00CF1739 = local_4i;
                D_00CF173A = 0;
                D_00CF173B = D_00CB1220[D_00CB2014];
                func_00649620((S_00649620_8 *)((int)D_00CF0DE8 + D_00CB1220[D_00CB2014] * 400), (S_00649620_C *)&D_00CF1738);
            }
        }
    }
    D_00CB23A8[D_00CB2014] += local_8e;
    return 0;
}

/* @draft 0x006203CB ff7 func_006203CB */
int func_006203CB(void)
{
    if (D_00CB1220[D_00CB2014] != 255) {
        if (D_00CB2210[D_00CB1220[D_00CB2014]].f00 != 1) {
            D_00CB2210[D_00CB1220[D_00CB2014]].f00 = 0;
            D_00CB23A8[D_00CB2014]++;
            return 0;
        }
        return 1;
    }
    D_00CB23A8[D_00CB2014]++;
    return 0;
}

/* @draft 0x00620480 ff7 func_00620480 */
S_00428FFC_mC *func_00620480(char *arg0, char *arg1)
{
    S_00428FFC_mC *local_4i;

    local_4i = (S_00428FFC_mC *)fopen((int)arg0, (int)arg1);
    return local_4i;
}

/* @draft 0x0062049E ff7 func_0062049E */
s16 func_0062049E(S_00428FFC_mC *arg0)
{
    s16 local_4i;

    if (arg0) {
        local_4i = fclose((int)arg0);
    }
    return local_4i;
}

/* @draft 0x006204C0 ff7 func_006204C0 */
void func_006204C0(S_00428FFC_mC *arg0, int arg1, u16 arg2)
{
    fseek((int)arg0, arg1, arg2);
}

/* @draft 0x006204DE ff7 func_006204DE */
int func_006204DE(S_00428FFC_mC *arg0)
{
    return ftell((int)arg0);
}

/* @draft 0x006204EF ff7 func_006204EF */
int func_006204EF(S_00428FFC_mC *arg0)
{
    int local_8a;
    int local_4i;

    local_8a = func_006204DE(arg0);
    func_006204C0(arg0, 0, 2);
    local_4i = func_006204DE(arg0);
    func_006204C0(arg0, local_8a, 0);
    return local_4i;
}

/* @draft 0x0062053C ff7 func_0062053C */
int func_0062053C(S_00428FFC_mC *arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = fread(arg1, 1, 1, (int)arg0);
    local_8a = local_4i != 1;
    return !local_8a;
}

/* @draft 0x00620572 ff7 func_00620572 */
int func_00620572(S_00428FFC_mC *arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = fread(arg1, 1, 2, (int)arg0);
    local_8a = local_4i != 2;
    return !local_8a;
}

/* @draft 0x006205A8 ff7 func_006205A8 */
int func_006205A8(int arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = fread(arg1, 1, 4, arg0);
    local_8a = local_4i != 4;
    return !local_8a;
}

/* @draft 0x006205DE ff7 func_006205DE */
s16 func_006205DE(S_00428FFC_mC *arg0, int arg1, u32 arg2)
{
    int local_8a;
    int local_4i;

    if (arg2 < 0) {
        return 0;
    }
    local_4i = fread(arg1, 1, arg2, (int)arg0);
    local_8a = local_4i != arg2;
    return !local_8a;
}

/* @draft 0x00620623 ff7 func_00620623 */
int func_00620623(S_00428FFC_mC *arg0, char *arg1, int arg2)
{
    int local_8a;
    int local_4i;

    local_4i = fwrite((int)arg1, 1, arg2, (int)arg0);
    local_8a = local_4i != arg2;
    return !local_8a;
}

/* @draft 0x0062065D ff7 func_0062065D */
int func_0062065D(S_00428FFC_mC *arg0, u8 arg1)
{
    int local_8a;
    int local_4i;

    local_4i = fwrite((int)&arg1, 1, 1, (int)arg0);
    local_8a = local_4i != 1;
    return !local_8a;
}

/* @draft 0x00620693 ff7 func_00620693 */
int func_00620693(S_00428FFC_mC *arg0, s16 arg1)
{
    int local_8a;
    int local_4i;

    local_4i = fwrite((int)&arg1, 1, 2, (int)arg0);
    local_8a = local_4i != 2;
    return !local_8a;
}

/* @draft 0x006206C9 ff7 func_006206C9 */
int func_006206C9(S_00428FFC_mC *arg0, int arg1)
{
    int local_8a;
    int local_4i;

    local_4i = fwrite((int)&arg1, 1, 4, (int)arg0);
    local_8a = local_4i != 4;
    return !local_8a;
}
