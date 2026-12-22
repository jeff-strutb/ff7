#include "game.h"

/* @draft 0x0067E2F0 ff7 func_0067E2F0 */
void func_0067E2F0(S_0067E2F0_8 *arg0)
{
    func_0065FBC2(8, (int)arg0);
    arg0->f00 = 0;
    arg0->f04 = 0;
    arg0->f00 |= 0x8000;
}

/* @draft 0x0067E323 ff7 func_0067E323 */
int func_0067E323(int arg0, int arg1, char *arg2)
{
    int local_CCp;
    int local_C8d[50];

    local_CCp = 0;
    if (arg0 & arg1) {
        sprintf((int)local_C8d, (int)D_009042E8, (int)arg2);
        func_006648F0((char *)(int)local_C8d);
        local_CCp = 1;
    } else {
        sprintf((int)local_C8d, (int)D_009042F0, (int)arg2);
        func_006648F0((char *)(int)local_C8d);
    }
    return local_CCp;
}

/* @draft 0x0067E3A4 ff7 func_0067E3A4 */
void func_0067E3A4(int *arg0)
{
    func_0067E323(*arg0, 0x2000, "3DDEVICE");
    func_0067E323(*arg0, 0x4000000, "ALLOCONLOAD");
    func_0067E323(*arg0, 2, "ALPHA");
    func_0067E323(*arg0, 4, "BACKBUFFER");
    func_0067E323(*arg0, 8, "COMPLEX");
    func_0067E323(*arg0, 16, "FLIP");
    func_0067E323(*arg0, 32, "FRONTBUFFER");
    func_0067E323(*arg0, 64, "OFFSCREENPLAIN");
    func_0067E323(*arg0, 0x40000, "OWNDC");
    func_0067E323(*arg0, 256, "PALETTE");
    func_0067E323(*arg0, 512, "PRIMARYSURFACE");
    func_0067E323(*arg0, 0x800, "SYSTEMMEMORY");
    func_0067E323(*arg0, 0x1000, "TEXTURE");
    func_0067E323(*arg0, 0x4000, "VIDEOMEMORY");
    func_0067E323(*arg0, 0x8000, "VISIBLE");
    func_0067E323(*arg0, 0x10000, "WRITEONLY");
    func_0067E323(*arg0, 0x20000, "ZBUFFER");
}

/* @draft 0x0067E52F ff7 func_0067E52F */
void func_0067E52F(S_0067E52F_8 *arg0)
{
    int local_C8d[50];

    func_006648F0("DRIVER CAPS\n");
    func_0067E323(arg0->f04, 1, "DDCAPS_3D");
    func_0067E323(arg0->f04, 2, "DDCAPS_ALIGNBOUNDARYDEST");
    func_0067E323(arg0->f04, 8, "DDCAPS_ALIGNBOUNDARYSRC");
    func_0067E323(arg0->f04, 4, "DDCAPS_ALIGNSIZEDEST");
    func_0067E323(arg0->f04, 16, "DDCAPS_ALIGNSIZESRC");
    func_0067E323(arg0->f04, 32, "DDCAPS_ALIGNSTRIDE");
    func_0067E323(arg0->f04, (int)D_00800000, "DDCAPS_ALPHA");
    func_0067E323(arg0->f04, 0x8000000, "DDCAPS_BANKSWITCHED");
    func_0067E323(arg0->f04, 64, "DDCAPS_BLT");
    func_0067E323(arg0->f04, 0x4000000, "DDCAPS_BLTCOLORFILL");
    func_0067E323(arg0->f04, 0x10000000, "DDCAPS_BLTDEPTHFILL");
    func_0067E323(arg0->f04, 256, "DDCAPS_BLTFOURCC");
    func_0067E323(arg0->f04, 128, "DDCAPS_BLTQUEUE");
    func_0067E323(arg0->f04, 512, "DDCAPS_BLTSTRETCH");
    func_0067E323(arg0->f04, -0x80000000, "DDCAPS_CANBLTSYSMEM");
    func_0067E323(arg0->f04, 0x20000000, "DDCAPS_CANCLIP");
    func_0067E323(arg0->f04, 0x40000000, "DDCAPS_CANCLIPSTRETCHED");
    func_0067E323(arg0->f04, 0x400000, "DDCAPS_COLORKEY");
    func_0067E323(arg0->f04, 0x1000000, "DDCAPS_COLORKEYHWASSIST");
    func_0067E323(arg0->f04, 0x400, "DDCAPS_GDI");
    func_0067E323(arg0->f04, 0x2000000, "DDCAPS_NOHARDWARE");
    func_0067E323(arg0->f04, 0x800, "DDCAPS_OVERLAY");
    func_0067E323(arg0->f04, 0x1000, "DDCAPS_OVERLAYCANTCLIP");
    func_0067E323(arg0->f04, 0x2000, "DDCAPS_OVERLAYFOURCC");
    func_0067E323(arg0->f04, 0x4000, "DDCAPS_OVERLAYSTRETCH");
    func_0067E323(arg0->f04, 0x8000, "DDCAPS_PALETTE");
    func_0067E323(arg0->f04, 0x10000, "DDCAPS_PALETTEVSYNC");
    func_0067E323(arg0->f04, 0x20000, "DDCAPS_READSCANLINE");
    func_0067E323(arg0->f04, 0x40000, "DDCAPS_STEREOVIEW");
    func_0067E323(arg0->f04, 0x80000, "DDCAPS_VBI");
    func_0067E323(arg0->f04, 0x100000, "DDCAPS_ZBLTS");
    func_0067E323(arg0->f04, 0x200000, "DDCAPS_ZOVERLAYS");
    func_006648F0("DRIVER CAPS 2\n");
    func_0067E323(arg0->f08, 8, "DDCAPS2_AUTOFLIPOVERLAY");
    func_0067E323(arg0->f08, 16, "DDCAPS2_CANBOBINTERLEAVED");
    func_0067E323(arg0->f08, 32, "DDCAPS2_CANBOBNONINTERLEAVED");
    func_0067E323(arg0->f08, 256, "DDCAPS2_CANDROPZ16BIT");
    func_0067E323(arg0->f08, 0x2000, "DDCAPS2_CANFLIPODDEVEN");
    func_0067E323(arg0->f08, 1, "DDCAPS2_CERTIFIED");
    func_0067E323(arg0->f08, 128, "DDCAPS2_COLORCONTROLPRIMARY");
    func_0067E323(arg0->f08, 64, "DDCAPS2_COLORCONTROLOVERLAY");
    func_0067E323(arg0->f08, 2, "DDCAPS2_NO2DDURING3DSCENE");
    func_0067E323(arg0->f08, 512, "DDCAPS2_NONLOCALVIDMEM");
    func_0067E323(arg0->f08, 0x400, "DDCAPS2_NONLOCALVIDMEMCAPS");
    func_0067E323(arg0->f08, 0x800, "DDCAPS2_NOPAGELOCKREQUIRED");
    func_0067E323(arg0->f08, 4, "DDCAPS2_VIDEOPORT");
    func_0067E323(arg0->f08, 0x1000, "DDCAPS2_WIDESURFACES");
    func_006648F0("DRIVER PALETTE CAPS \n");
    func_0067E323(arg0->f18, 64, "DDPCAPS_ALLOW256");
    sprintf((int)local_C8d, (int)"  VIDEO MEMORY: TOTAL %d FREE %d \n", arg0->f3C, arg0->f40);
    func_006648F0((char *)(int)local_C8d);
    func_006648F0("\n DRIVER SURFACE CAPS\n");
    func_0067E3A4((int *)((int)arg0 + 132));
    func_006648F0(D_0090480C);
}

/* @draft 0x0067EA2A ff7 func_0067EA2A */
int func_0067EA2A(int arg0)
{
    int local_4i;

    local_4i = 1;
    if (func_0067E323(arg0, 1, "D3DPCMPCAPS_NEVER")) {
        local_4i = 0;
    }
    func_0067E323(arg0, 2, "D3DPCMPCAPS_LESS");
    func_0067E323(arg0, 4, "D3DPCMPCAPS_EQUAL");
    func_0067E323(arg0, 8, "D3DPCMPCAPS_LESSEQUAL");
    func_0067E323(arg0, 16, "D3DPCMPCAPS_GREATER");
    func_0067E323(arg0, 32, "D3DPCMPCAPS_NOTEQUAL");
    func_0067E323(arg0, 64, "D3DPCMPCAPS_GREATEREQUAL");
    func_0067E323(arg0, 128, "D3DPCMPCAPS_ALWAYS");
    return local_4i;
}

/* @draft 0x0067EAE2 ff7 func_0067EAE2 */
void func_0067EAE2(S_0067EAE2_8 *arg0, S_0067EAE2_C *arg1)
{
    func_006648F0(" MISC:\n");
    func_0067E323(arg0->f04, 1, "D3DPMISCCAPS_MASKPLANES");
    if (func_0067E323(arg0->f04, 2, "D3DPMISCCAPS_MASKZ")) {
        arg1->f00 |= 0x10000;
    }
    func_0067E323(arg0->f04, 4, "D3DPMISCCAPS_LINEPATTERNREP");
    func_0067E323(arg0->f04, 8, "D3DPMISCCAPS_CONFORMANT");
    if (func_0067E323(arg0->f04, 16, "D3DPMISCCAPS_CULLNONE")) {
        arg1->f00 |= 0x4000;
    }
    if (func_0067E323(arg0->f04, 32, "D3DPMISCCAPS_CULLCW") && func_0067E323(arg0->f04, 64, "D3DPMISCCAPS_CULLCCW")) {
        arg1->f00 |= 0x2000;
    }
    func_006648F0(" RASTER:\n");
    if (func_0067E323(arg0->f08, 1, "D3DPRASTERCAPS_DITHER")) {
        arg1->f00 |= 0x200;
    }
    func_0067E323(arg0->f08, 2, "D3DPRASTERCAPS_ROP2");
    func_0067E323(arg0->f08, 4, "D3DPRASTERCAPS_XOR");
    func_0067E323(arg0->f08, 8, "D3DPRASTERCAPS_PAT");
    func_0067E323(arg0->f08, 16, "D3DPRASTERCAPS_ZTEST");
    func_0067E323(arg0->f08, 32, "D3DPRASTERCAPS_SUBPIXEL");
    func_0067E323(arg0->f08, 64, "D3DPRASTERCAPS_SUBPIXELX");
    func_0067E323(arg0->f08, 128, "D3DPRASTERCAPS_FOGVERTEX");
    func_0067E323(arg0->f08, 256, "D3DPRASTERCAPS_FOGTABLE");
    func_0067E323(arg0->f08, 512, "D3DPRASTERCAPS_STIPPLE");
    func_0067E323(arg0->f08, 0x400, "D3DPRASTERCAPS_ANTIALIASSORTDEPENDENT");
    func_0067E323(arg0->f08, 0x800, "D3DPRASTERCAPS_ANTIALIASSORTINDEPENDENT");
    func_0067E323(arg0->f08, 0x1000, "D3DPRASTERCAPS_ANTIALIASEDGES");
    func_0067E323(arg0->f08, 0x2000, "D3DPRASTERCAPS_MIPMAPLODBIAS");
    func_0067E323(arg0->f08, 0x4000, "D3DPRASTERCAPS_ZBIAS");
    func_0067E323(arg0->f08, 0x8000, "D3DPRASTERCAPS_ZBUFFERLESSHSR");
    func_0067E323(arg0->f08, 0x10000, "D3DPRASTERCAPS_FOGRANGE");
    func_0067E323(arg0->f08, 0x20000, "D3DPRASTERCAPS_ANISOTROPY");
    func_006648F0(" Z COMPARE:\n");
    func_0067EA2A(arg0->f0C);
    func_006648F0(" SOURCE BLEND:\n");
    func_0067E323(arg0->f10, 1, "D3DPBLENDCAPS_ZERO");
    func_0067E323(arg0->f10, 2, "D3DPBLENDCAPS_ONE");
    func_0067E323(arg0->f10, 4, "D3DPBLENDCAPS_SRCCOLOR");
    func_0067E323(arg0->f10, 8, "D3DPBLENDCAPS_INVSRCCOLOR");
    func_0067E323(arg0->f10, 16, "D3DPBLENDCAPS_SRCALPHA");
    func_0067E323(arg0->f10, 32, "D3DPBLENDCAPS_INVSRCALPHA");
    func_0067E323(arg0->f10, 64, "D3DPBLENDCAPS_DESTALPHA");
    func_0067E323(arg0->f10, 128, "D3DPBLENDCAPS_INVDESTALPHA");
    func_0067E323(arg0->f10, 256, "D3DPBLENDCAPS_DESTCOLOR");
    func_0067E323(arg0->f10, 512, "D3DPBLENDCAPS_INVDESTCOLOR");
    func_0067E323(arg0->f10, 0x400, "D3DPBLENDCAPS_SRCALPHASAT");
    func_0067E323(arg0->f10, 0x800, "D3DPBLENDCAPS_BOTHSRCALPHA");
    func_0067E323(arg0->f10, 0x1000, "D3DPBLENDCAPS_BOTHINVSRCALPHA");
    func_006648F0(" DESTINATION BLEND:\n");
    func_0067E323(arg0->f14, 1, "D3DPBLENDCAPS_ZERO");
    func_0067E323(arg0->f14, 2, "D3DPBLENDCAPS_ONE");
    func_0067E323(arg0->f14, 4, "D3DPBLENDCAPS_SRCCOLOR");
    func_0067E323(arg0->f14, 8, "D3DPBLENDCAPS_INVSRCCOLOR");
    func_0067E323(arg0->f14, 16, "D3DPBLENDCAPS_SRCALPHA");
    func_0067E323(arg0->f14, 32, "D3DPBLENDCAPS_INVSRCALPHA");
    func_0067E323(arg0->f14, 64, "D3DPBLENDCAPS_DESTALPHA");
    func_0067E323(arg0->f14, 128, "D3DPBLENDCAPS_INVDESTALPHA");
    func_0067E323(arg0->f14, 256, "D3DPBLENDCAPS_DESTCOLOR");
    func_0067E323(arg0->f14, 512, "D3DPBLENDCAPS_INVDESTCOLOR");
    func_0067E323(arg0->f14, 0x400, "D3DPBLENDCAPS_SRCALPHASAT");
    func_0067E323(arg0->f14, 0x800, "D3DPBLENDCAPS_BOTHSRCALPHA");
    func_0067E323(arg0->f14, 0x1000, "D3DPBLENDCAPS_BOTHINVSRCALPHA");
    func_006648F0(" ALPHA COMPARE:\n");
    if (func_0067EA2A(arg0->f18)) {
        arg1->f00 |= 0x800;
    }
    func_006648F0(" SHADING CAPS:\n");
    func_0067E323(arg0->f1C, 1, "D3DPSHADECAPS_COLORFLATMONO");
    func_0067E323(arg0->f1C, 2, "D3DPSHADECAPS_COLORFLATRGB");
    func_0067E323(arg0->f1C, 4, "D3DPSHADECAPS_COLORGOURAUDMONO");
    func_0067E323(arg0->f1C, 8, "D3DPSHADECAPS_COLORGOURAUDRGB");
    func_0067E323(arg0->f1C, 16, "D3DPSHADECAPS_COLORPHONGMONO");
    func_0067E323(arg0->f1C, 32, "D3DPSHADECAPS_COLORPHONGRGB");
    func_0067E323(arg0->f1C, 64, "D3DPSHADECAPS_SPECULARFLATMONO");
    func_0067E323(arg0->f1C, 128, "D3DPSHADECAPS_SPECULARFLATRGB");
    func_0067E323(arg0->f1C, 256, "D3DPSHADECAPS_SPECULARGOURAUDMONO");
    func_0067E323(arg0->f1C, 512, "D3DPSHADECAPS_SPECULARGOURAUDRGB");
    func_0067E323(arg0->f1C, 0x400, "D3DPSHADECAPS_SPECULARPHONGMONO");
    func_0067E323(arg0->f1C, 0x800, "D3DPSHADECAPS_SPECULARPHONGRGB");
    if (func_0067E323(arg0->f1C, 0x1000, "D3DPSHADECAPS_ALPHAFLATBLEND")) {
        arg1->f00 |= 0x400;
        arg1->f04 |= 1;
    }
    if (func_0067E323(arg0->f1C, 0x2000, "D3DPSHADECAPS_ALPHAFLATSTIPPLED")) {
        arg1->f00 |= 0x400;
        arg1->f04 |= 4;
    }
    if (func_0067E323(arg0->f1C, 0x4000, "D3DPSHADECAPS_ALPHAGOURAUDBLEND")) {
        arg1->f00 |= 0x400;
        arg1->f04 |= 2;
    }
    if (func_0067E323(arg0->f1C, 0x8000, "D3DPSHADECAPS_ALPHAGOURAUDSTIPPLED")) {
        arg1->f00 |= 0x400;
        arg1->f04 |= 4;
    }
    func_0067E323(arg0->f1C, 0x10000, "D3DPSHADECAPS_ALPHAPHONGBLEND");
    func_0067E323(arg0->f1C, 0x20000, "D3DPSHADECAPS_ALPHAPHONGSTIPPLED");
    func_0067E323(arg0->f1C, 0x40000, "D3DPSHADECAPS_FOGFLAT");
    func_0067E323(arg0->f1C, 0x80000, "D3DPSHADECAPS_FOGGOURAUD");
    func_0067E323(arg0->f1C, 0x100000, "D3DPSHADECAPS_FOGPHONG");
    func_006648F0(" TEXTURE CAPS:\n");
    if (func_0067E323(arg0->f20, 1, "D3DPTEXTURECAPS_PERSPECTIVE")) {
        arg1->f00 |= 8;
    }
    func_0067E323(arg0->f20, 2, "D3DPTEXTURECAPS_POW2");
    if (func_0067E323(arg0->f20, 4, "D3DPTEXTURECAPS_ALPHA")) {
        arg1->f00 |= 0x10;
    }
    func_0067E323(arg0->f20, 8, "D3DPTEXTURECAPS_TRANSPARENCY");
    func_0067E323(arg0->f20, 16, "D3DPTEXTURECAPS_BORDER");
    func_0067E323(arg0->f20, 32, "D3DPTEXTURECAPS_SQUAREONLY");
    func_006648F0(" TEXTURE FILTER:\n");
    func_0067E323(arg0->f24, 1, "D3DPTFILTERCAPS_NEAREST");
    if (func_0067E323(arg0->f24, 2, "D3DPTFILTERCAPS_LINEAR")) {
        arg1->f00 |= 4;
    }
    func_0067E323(arg0->f24, 4, "D3DPTFILTERCAPS_MIPNEAREST");
    func_0067E323(arg0->f24, 8, "D3DPTFILTERCAPS_MIPLINEAR");
    func_0067E323(arg0->f24, 16, "D3DPTFILTERCAPS_LINEARMIPNEAREST");
    func_0067E323(arg0->f24, 32, "D3DPTFILTERCAPS_LINEARMIPLINEAR");
    func_006648F0(" TEXTURE BLEND:\n");
    func_0067E323(arg0->f28, 1, "D3DPTBLENDCAPS_DECAL");
    func_0067E323(arg0->f28, 2, "D3DPTBLENDCAPS_MODULATE");
    func_0067E323(arg0->f28, 4, "D3DPTBLENDCAPS_DECALALPHA");
    func_0067E323(arg0->f28, 8, "D3DPTBLENDCAPS_MODULATEALPHA");
    func_0067E323(arg0->f28, 16, "D3DPTBLENDCAPS_DECALMASK");
    func_0067E323(arg0->f28, 32, "D3DPTBLENDCAPS_MODULATEMASK");
    func_0067E323(arg0->f28, 64, "D3DPTBLENDCAPS_COPY");
    func_0067E323(arg0->f28, 128, "D3DPTBLENDCAPS_ADD");
    func_006648F0(" TEXTURE ADDRESS:\n");
    func_0067E323(arg0->f2C, 4, "D3DPTADDRESSCAPS_CLAMP");
    func_0067E323(arg0->f2C, 2, "D3DPTADDRESSCAPS_MIRROR");
    func_0067E323(arg0->f2C, 1, "D3DPTADDRESSCAPS_WRAP");
    func_0067E323(arg0->f2C, 8, "D3DPTADDRESSCAPS_BORDER");
    func_0067E323(arg0->f2C, 16, "D3DPTADDRESSCAPS_INDEPENDENTUV");
}

/* @draft 0x0067F569 ff7 func_0067F569 */
void func_0067F569(int arg0, S_0067F569_C *arg1, S_0067EAE2_C *arg2, S_0067EAE2_C *arg3)
{
    int local_D8p;
    int local_D4k;
    int local_D0k;
    int local_CCi;
    int local_C8d[50];

    local_CCi = func_0066668C(func_00675C8B());
    func_006666B0(arg0, func_00675C8B());
    if (arg1) {
        local_D4k = 0;
        local_D0k = 0;
        func_006648F0("D3D DEVICE \n");
        if (arg1->f04 & 1) {
            switch (arg1->f08) {
            case 1:
                func_006648F0("  MONO COLOR MODEL \n");
                break;
            case 2:
                func_006648F0("  RGB COLOR MODEL \n");
                break;
            default:
                sprintf((int)local_C8d, (int)"  UNKNOWN COLOR MODEL: %d \n", arg1->f08);
                func_006648F0((char *)(int)local_C8d);
            }
        }
        if (arg1->f04 & 2) {
            func_0067E323(arg1->f0C, 1, "D3DDEVCAPS_FLOATTLVERTEX");
            func_0067E323(arg1->f0C, 2, "D3DDEVCAPS_SORTINCREASINGZ");
            func_0067E323(arg1->f0C, 4, "D3DDEVCAPS_SORTDECREASINGZ");
            func_0067E323(arg1->f0C, 8, "D3DDEVCAPS_SORTEXACT");
            func_0067E323(arg1->f0C, 16, "D3DDEVCAPS_EXECUTESYSTEMMEMORY");
            func_0067E323(arg1->f0C, 32, "D3DDEVCAPS_EXECUTEVIDEOMEMORY");
            func_0067E323(arg1->f0C, 64, "D3DDEVCAPS_TLVERTEXSYSTEMMEMORY");
            func_0067E323(arg1->f0C, 128, "D3DDEVCAPS_TLVERTEXVIDEOMEMORY");
            func_0067E323(arg1->f0C, 256, "D3DDEVCAPS_TEXTURESYSTEMMEMORY");
            func_0067E323(arg1->f0C, 512, "D3DDEVCAPS_TEXTUREVIDEOMEMORY");
            func_0067E323(arg1->f0C, 0x400, "D3DDEVCAPS_DRAWPRIMTLVERTEX");
            func_0067E323(arg1->f0C, 0x800, "D3DDEVCAPS_CANRENDERAFTERFLIP");
            func_0067E323(arg1->f0C, 0x1000, "D3DDEVCAPS_TEXTURENONLOCALVIDMEM");
        }
        if (arg1->f04 & 4) {
            func_006648F0("TRANSFORM:\n");
            func_0067E323(arg1->f14, 1, "D3DTRANSFORMCAPS_CLIP");
        }
        local_D8p = 0;
        if (arg1->f04 & 0x10 && arg1->f18) {
            local_D8p = 1;
        }
        sprintf((int)local_C8d, (int)"  CLIP 3D %d \n", local_D8p);
        func_006648F0((char *)(int)local_C8d);
        if (arg1->f04 & 8) {
            func_006648F0("LIGHTING:\n");
            switch (arg1->f24) {
            case 1:
                func_006648F0("  RGB COLOR MODEL \n");
                break;
            case 2:
                func_006648F0("  MONO COLOR MODEL \n");
                break;
            default:
                sprintf((int)local_C8d, (int)"  UNKNOWN COLOR MODEL: %d \n", arg1->f24);
                func_006648F0((char *)(int)local_C8d);
            }
            func_0067E323(arg1->f20, 1, "D3DLIGHTCAPS_POINT");
            func_0067E323(arg1->f20, 2, "D3DLIGHTCAPS_SPOT");
            func_0067E323(arg1->f20, 4, "D3DLIGHTCAPS_DIRECTIONAL");
            func_0067E323(arg1->f20, 8, "D3DLIGHTCAPS_PARALLELPOINT");
            sprintf((int)local_C8d, (int)"  MAXIMUM LIGHTS %d \n", arg1->f28);
            func_006648F0((char *)(int)local_C8d);
        }
        if (arg1->f04 & 0x20) {
            func_006648F0("LINE:\n");
            func_0067EAE2((S_0067EAE2_8 *)((int)arg1 + 100), arg3);
        }
        if (arg1->f04 & 0x40) {
            func_006648F0("TRIANGLE:\n");
            func_0067EAE2((S_0067EAE2_8 *)((int)arg1 + 100), arg2);
        }
        local_D4k = arg1->fA4;
        local_D0k = arg1->fA8;
        sprintf((int)local_C8d, (int)D_009056C8, local_D4k, local_D0k);
        func_006648F0((char *)(int)local_C8d);
        sprintf((int)local_C8d, (int)D_009056E0, func_006773F2(arg1->f9C), func_006773F2(arg1->fA0));
        func_006648F0((char *)(int)local_C8d);
    }
    func_006666B0(local_CCi, func_00675C8B());
}

/* WHAT IT DOES: Gives the address of a 16 bit pixel.
 * HOW: Hand-written assembly in the original. With the software renderer in use the rows are 4096
 *      bytes apart in its own buffer; otherwise base and row length come from the graphics state.
 * Entry: column, row and the graphics state.
 * Exit: the address of the pixel. */
/* @draft 0x0067FA10 ff7 func_0067FA10 */
int func_0067FA10(int x, int y, int graphics)
{
    S_0040AA70_m8 *g;
    int address;

    g = (S_0040AA70_m8 *)graphics;
    if (*(int *)((char *)g->f930 + 16)) {
        address = *(int *)((char *)g->f930 + 44) + (y << 12) + x * 2;
    } else {
        address = (int)g->f7A8 + y * (int)g->f7A4 + x * 2;
    }
    return address;
}

/* WHAT IT DOES: Sets a 16 bit pixel.
 * HOW: Hand-written assembly in the original.
 * Entry: column, row, colour and the graphics state with base and row length of the picture.
 * Exit: nothing; the pixel is written. */
/* @draft 0x0067FA74 ff7 func_0067FA74 */
void func_0067FA74(int x, int y, int color, int graphics)
{
    S_0040AA70_m8 *g;

    g = (S_0040AA70_m8 *)graphics;
    *(u16 *)((int)g->f7A8 + y * (int)g->f7A4 + x * 2) = (u16)color;
}

/* @draft 0x0067FAA1 ff7 func_0067FAA1 */
void func_0067FAA1(int arg0, S_0067FAA1_C *arg1, int arg2)
{
    S_0067FAA1_mC *local_Cb;
    S_0067FAA1_m8 *local_8;
    S_0067FAA1_m4 *local_4i;

    local_Cb = arg1->f00;
    local_8 = arg1->f04;
    local_4i = arg1->f08;
    if (0) {
        func_0067FA74(local_Cb->f2C, local_Cb->f34, arg0, arg2);
        func_0067FA74(local_8->f2C, local_8->f34, arg0, arg2);
        func_0067FA74(local_4i->f2C, local_4i->f34, arg0, arg2);
    }
}

/* @draft 0x0067FB25 ff7 func_0067FB25 */
void func_0067FB25(int arg0, S_0067FB25_C *arg1, S_0040AA70_m8 *arg2)
{
    S_006AEDD1_10 *local_Cb;
    S_006AEDD1_10 *local_8;
    S_006AEDD1_10 *local_4i;

    local_Cb = arg1->f00;
    local_8 = arg1->f04;
    local_4i = arg1->f08;
    if (local_Cb->f20 && (local_8->f20 && 0)) {
        func_006A3BD7((int)local_Cb->f2C, (int)local_Cb->f34, (int)local_8->f2C, (int)local_8->f34, arg0, arg2);
    } else {
        func_006A3946(local_Cb->f2C, local_Cb->f34, local_8->f2C, local_8->f34, arg0, arg2);
    }
    if (local_8->f20 && (local_4i->f20 && 0)) {
        func_006A3BD7((int)local_8->f2C, (int)local_8->f34, (int)local_4i->f2C, (int)local_4i->f34, arg0, arg2);
    } else {
        func_006A3946(local_8->f2C, local_8->f34, local_4i->f2C, local_4i->f34, arg0, arg2);
    }
    if (local_Cb->f20 && (local_4i->f20 && 0)) {
        func_006A3BD7((int)local_Cb->f2C, (int)local_Cb->f34, (int)local_4i->f2C, (int)local_4i->f34, arg0, arg2);
    } else {
        func_006A3946(local_Cb->f2C, local_Cb->f34, local_4i->f2C, local_4i->f34, arg0, arg2);
    }
}

/* @draft 0x0067FC9F ff7 func_0067FC9F */
void func_0067FC9F(S_0067FC9F_8 *arg0, S_0040AA70_m8 *arg1)
{
    int local_1Ck;
    int local_18f;
    int local_14d;
    int local_10c;
    int local_Ch;
    S_0067FC9F_m8 *local_8g;
    S_0067FC9F_m8 *local_4i;

    for (local_Ch = 0; local_Ch < arg0->f0C; local_Ch++) {
        local_14d = *(int *)((char *)arg0 + local_Ch * 36 + 20);
        local_10c = *(int *)((char *)arg0 + local_Ch * 36 + 24);
        local_4i = (S_0067FC9F_m8 *)*(int *)((char *)arg0 + local_14d * 4);
        local_8g = (S_0067FC9F_m8 *)*(int *)((char *)arg0 + local_10c * 4);
        func_006A3946(local_4i->f2C, local_4i->f34, local_8g->f2C, local_8g->f34, D_009056F8[local_Ch], arg1);
    }
    for (local_Ch = 0; local_Ch < arg0->f10; local_Ch++) {
        local_1Ck = *(int *)((char *)arg0 + local_Ch * 36 + 92);
        local_18f = *(int *)((char *)arg0 + local_Ch * 36 + 96);
        local_4i = (S_0067FC9F_m8 *)*(int *)((char *)arg0 + local_1Ck * 4);
        local_8g = (S_0067FC9F_m8 *)*(int *)((char *)arg0 + local_18f * 4);
        func_006A3946(local_4i->f2C, local_4i->f34, local_8g->f2C, local_8g->f34, D_009056F8[local_Ch], arg1);
    }
}

/* WHAT IT DOES: Copies a rectangle of 16 bit pixels.
 * HOW: Hand-written assembly in the original. Copies two pixels at a time; an odd last column is
 *      left out, and at least one pair and one row are copied.
 * Entry: size in pixels, then column, row, row length in bytes and base of the source, then the
 *      same four of the destination.
 * Exit: nothing; the destination is written. */
/* @draft 0x0067FDC3 ff7 func_0067FDC3 */
void func_0067FDC3(int width, int height, int sourceX, int sourceY, int sourcePitch, int source, int x, int y, int pitch, int target)
{
    int *from;
    int *to;
    int count;

    source += sourceY * sourcePitch + sourceX * 2;
    target += y * pitch + x * 2;
    do {
        from = (int *)source;
        to = (int *)target;
        count = (int)((u32)width >> 1);
        do {
            *to = *from;
            from++;
            to++;
            count--;
        } while (count > 0);
        source += sourcePitch;
        target += pitch;
        height--;
    } while (height > 0);
}

/* WHAT IT DOES: Copies a rectangle of 16 bit pixels at twice its size.
 * HOW: Hand-written assembly in the original. Every pixel is stored twice in a row and in the row
 *      below. At least one pixel and one row are copied.
 * Entry: size of the source in pixels, then column, row, row length in bytes and base of the
 *      source, then the same four of the destination.
 * Exit: nothing; the destination is written. */
/* @draft 0x0067FE29 ff7 func_0067FE29 */
void func_0067FE29(int width, int height, int sourceX, int sourceY, int sourcePitch, int source, int x, int y, int pitch, int target)
{
    u16 *from;
    u32 *to;
    u32 *below;
    u32 pair;
    int count;

    source += sourceY * sourcePitch + sourceX * 2;
    target += y * pitch + x * 2;
    do {
        from = (u16 *)source;
        to = (u32 *)target;
        below = (u32 *)(target + pitch);
        count = width;
        do {
            pair = *from;
            pair |= pair << 16;
            from++;
            *to = pair;
            to++;
            *below = pair;
            below++;
            count--;
        } while (count > 0);
        source += sourcePitch;
        target += pitch * 2;
        height--;
    } while (height > 0);
}
