#include "game.h"

/* WHAT IT DOES: Sets a pair of drawing feature flags to their start. Nothing calls it.
 * HOW: Clears both words and sets bit 0x8000 of the first, the bit of the depth test.
 * Entry: the pair.
 * Exit: the pair holds the start values. */
/* @implements 0x0067E2F0 ff7 ResetFeatureFlags */
void ResetFeatureFlags(FeatureFlagPair *flags)
{
    ClearMemory(8, (int)flags);
    flags->featureFlags = 0;
    flags->secondWord = 0;
    flags->featureFlags |= 0x8000;
}

/* WHAT IT DOES: Writes a line to the log that tells whether an ability is there.
 * HOW: Tests the bit; the name gets an X in front when the ability is missing.
 * Entry: the abilities, the bit of the one that is asked for and its name.
 * Exit: 1 when the ability is there, 0 otherwise. */
/* @implements 0x0067E323 ff7 LogAbility */
int LogAbility(int abilities, int mask, char *name)
{
    int present;
    int line[50];

    present = 0;
    if (abilities & mask) {
        sprintf((int)line, (int)abilityThereFormat, (int)name);
        LogText((char *)line);
        present = 1;
    } else {
        sprintf((int)line, (int)abilityMissingFormat, (int)name);
        LogText((char *)line);
    }
    return present;
}

/* WHAT IT DOES: Writes the abilities of a surface to the log.
 * HOW: Tests 17 bits one after the other, each with its name.
 * Entry: the address of the abilities.
 * Exit: nothing. */
/* @implements 0x0067E3A4 ff7 LogSurfaceCaps */
void LogSurfaceCaps(int *surfaceCaps)
{
    LogAbility(*surfaceCaps, 0x2000, "3DDEVICE");
    LogAbility(*surfaceCaps, 0x4000000, "ALLOCONLOAD");
    LogAbility(*surfaceCaps, 2, "ALPHA");
    LogAbility(*surfaceCaps, 4, "BACKBUFFER");
    LogAbility(*surfaceCaps, 8, "COMPLEX");
    LogAbility(*surfaceCaps, 16, "FLIP");
    LogAbility(*surfaceCaps, 32, "FRONTBUFFER");
    LogAbility(*surfaceCaps, 64, "OFFSCREENPLAIN");
    LogAbility(*surfaceCaps, 0x40000, "OWNDC");
    LogAbility(*surfaceCaps, 256, "PALETTE");
    LogAbility(*surfaceCaps, 512, "PRIMARYSURFACE");
    LogAbility(*surfaceCaps, 0x800, "SYSTEMMEMORY");
    LogAbility(*surfaceCaps, 0x1000, "TEXTURE");
    LogAbility(*surfaceCaps, 0x4000, "VIDEOMEMORY");
    LogAbility(*surfaceCaps, 0x8000, "VISIBLE");
    LogAbility(*surfaceCaps, 0x10000, "WRITEONLY");
    LogAbility(*surfaceCaps, 0x20000, "ZBUFFER");
}

/* WHAT IT DOES: Writes the abilities of the DirectDraw driver to the log.
 * HOW: Tests each bit of the two words of abilities and the one for palettes, prints the amount
 *      of video memory and then the kinds of surfaces the driver can make.
 * Entry: the abilities as DirectDraw reports them.
 * Exit: nothing. */
/* @implements 0x0067E52F ff7 LogDriverCaps */
void LogDriverCaps(DirectDrawCaps *caps)
{
    int line[50];

    LogText("DRIVER CAPS\n");
    LogAbility(caps->abilities, 1, "DDCAPS_3D");
    LogAbility(caps->abilities, 2, "DDCAPS_ALIGNBOUNDARYDEST");
    LogAbility(caps->abilities, 8, "DDCAPS_ALIGNBOUNDARYSRC");
    LogAbility(caps->abilities, 4, "DDCAPS_ALIGNSIZEDEST");
    LogAbility(caps->abilities, 16, "DDCAPS_ALIGNSIZESRC");
    LogAbility(caps->abilities, 32, "DDCAPS_ALIGNSTRIDE");
    LogAbility(caps->abilities, 0x800000, "DDCAPS_ALPHA");
    LogAbility(caps->abilities, 0x8000000, "DDCAPS_BANKSWITCHED");
    LogAbility(caps->abilities, 64, "DDCAPS_BLT");
    LogAbility(caps->abilities, 0x4000000, "DDCAPS_BLTCOLORFILL");
    LogAbility(caps->abilities, 0x10000000, "DDCAPS_BLTDEPTHFILL");
    LogAbility(caps->abilities, 256, "DDCAPS_BLTFOURCC");
    LogAbility(caps->abilities, 128, "DDCAPS_BLTQUEUE");
    LogAbility(caps->abilities, 512, "DDCAPS_BLTSTRETCH");
    LogAbility(caps->abilities, -0x80000000, "DDCAPS_CANBLTSYSMEM");
    LogAbility(caps->abilities, 0x20000000, "DDCAPS_CANCLIP");
    LogAbility(caps->abilities, 0x40000000, "DDCAPS_CANCLIPSTRETCHED");
    LogAbility(caps->abilities, 0x400000, "DDCAPS_COLORKEY");
    LogAbility(caps->abilities, 0x1000000, "DDCAPS_COLORKEYHWASSIST");
    LogAbility(caps->abilities, 0x400, "DDCAPS_GDI");
    LogAbility(caps->abilities, 0x2000000, "DDCAPS_NOHARDWARE");
    LogAbility(caps->abilities, 0x800, "DDCAPS_OVERLAY");
    LogAbility(caps->abilities, 0x1000, "DDCAPS_OVERLAYCANTCLIP");
    LogAbility(caps->abilities, 0x2000, "DDCAPS_OVERLAYFOURCC");
    LogAbility(caps->abilities, 0x4000, "DDCAPS_OVERLAYSTRETCH");
    LogAbility(caps->abilities, 0x8000, "DDCAPS_PALETTE");
    LogAbility(caps->abilities, 0x10000, "DDCAPS_PALETTEVSYNC");
    LogAbility(caps->abilities, 0x20000, "DDCAPS_READSCANLINE");
    LogAbility(caps->abilities, 0x40000, "DDCAPS_STEREOVIEW");
    LogAbility(caps->abilities, 0x80000, "DDCAPS_VBI");
    LogAbility(caps->abilities, 0x100000, "DDCAPS_ZBLTS");
    LogAbility(caps->abilities, 0x200000, "DDCAPS_ZOVERLAYS");
    LogText("DRIVER CAPS 2\n");
    LogAbility(caps->moreAbilities, 8, "DDCAPS2_AUTOFLIPOVERLAY");
    LogAbility(caps->moreAbilities, 16, "DDCAPS2_CANBOBINTERLEAVED");
    LogAbility(caps->moreAbilities, 32, "DDCAPS2_CANBOBNONINTERLEAVED");
    LogAbility(caps->moreAbilities, 256, "DDCAPS2_CANDROPZ16BIT");
    LogAbility(caps->moreAbilities, 0x2000, "DDCAPS2_CANFLIPODDEVEN");
    LogAbility(caps->moreAbilities, 1, "DDCAPS2_CERTIFIED");
    LogAbility(caps->moreAbilities, 128, "DDCAPS2_COLORCONTROLPRIMARY");
    LogAbility(caps->moreAbilities, 64, "DDCAPS2_COLORCONTROLOVERLAY");
    LogAbility(caps->moreAbilities, 2, "DDCAPS2_NO2DDURING3DSCENE");
    LogAbility(caps->moreAbilities, 512, "DDCAPS2_NONLOCALVIDMEM");
    LogAbility(caps->moreAbilities, 0x400, "DDCAPS2_NONLOCALVIDMEMCAPS");
    LogAbility(caps->moreAbilities, 0x800, "DDCAPS2_NOPAGELOCKREQUIRED");
    LogAbility(caps->moreAbilities, 4, "DDCAPS2_VIDEOPORT");
    LogAbility(caps->moreAbilities, 0x1000, "DDCAPS2_WIDESURFACES");
    LogText("DRIVER PALETTE CAPS \n");
    LogAbility(caps->paletteCaps, 64, "DDPCAPS_ALLOW256");
    sprintf((int)line, (int)"  VIDEO MEMORY: TOTAL %d FREE %d \n", caps->totalVideoMemory, caps->freeVideoMemory);
    LogText((char *)line);
    LogText("\n DRIVER SURFACE CAPS\n");
    LogSurfaceCaps((int *)((int)caps + 132));
    LogText(capsEmptyLine);
}

/* WHAT IT DOES: Writes to the log which comparisons a device can do for depth or alpha.
 * HOW: Tests eight bits. The one for never decides about the answer.
 * Entry: the abilities.
 * Exit: 0 when the device knows the comparison never, 1 otherwise. */
/* @implements 0x0067EA2A ff7 LogCompareCaps */
int LogCompareCaps(int compareCaps)
{
    int comparesUsefully;

    comparesUsefully = 1;
    if (LogAbility(compareCaps, 1, "D3DPCMPCAPS_NEVER")) {
        comparesUsefully = 0;
    }
    LogAbility(compareCaps, 2, "D3DPCMPCAPS_LESS");
    LogAbility(compareCaps, 4, "D3DPCMPCAPS_EQUAL");
    LogAbility(compareCaps, 8, "D3DPCMPCAPS_LESSEQUAL");
    LogAbility(compareCaps, 16, "D3DPCMPCAPS_GREATER");
    LogAbility(compareCaps, 32, "D3DPCMPCAPS_NOTEQUAL");
    LogAbility(compareCaps, 64, "D3DPCMPCAPS_GREATEREQUAL");
    LogAbility(compareCaps, 128, "D3DPCMPCAPS_ALWAYS");
    return comparesUsefully;
}

/* WHAT IT DOES: Writes the abilities of a device for one kind of primitive to the log and
 *      gathers those the renderer asks for.
 * HOW: Goes through the groups in order: other abilities, raster, depth comparison, source and
 *      target factors of blending, alpha comparison, shading, textures, filters, texture
 *      blending and texture addresses. Nine feature flags are set from them: depth writing
 *      0x10000, no culling 0x4000, both ways of culling 0x2000, dithering 0x200, alpha
 *      comparison 0x800, blending 0x400, perspective 8, alpha in textures 0x10, linear filter
 *      4. The alpha test counts as there when the comparison never is missing. Smooth and flat
 *      blending and blending by a pattern are noted apart.
 * Entry: the abilities for lines or triangles, and the flags to add to.
 * Exit: the flags of the abilities that were found are set. */
/* @implements 0x0067EAE2 ff7 LogPrimitiveCaps */
void LogPrimitiveCaps(PrimitiveCaps *caps, FoundFeatureFlags *flags)
{
    LogText(" MISC:\n");
    LogAbility(caps->miscCaps, 1, "D3DPMISCCAPS_MASKPLANES");
    if (LogAbility(caps->miscCaps, 2, "D3DPMISCCAPS_MASKZ")) {
        flags->featureFlags |= 0x10000;
    }
    LogAbility(caps->miscCaps, 4, "D3DPMISCCAPS_LINEPATTERNREP");
    LogAbility(caps->miscCaps, 8, "D3DPMISCCAPS_CONFORMANT");
    if (LogAbility(caps->miscCaps, 16, "D3DPMISCCAPS_CULLNONE")) {
        flags->featureFlags |= 0x4000;
    }
    if (LogAbility(caps->miscCaps, 32, "D3DPMISCCAPS_CULLCW") && LogAbility(caps->miscCaps, 64, "D3DPMISCCAPS_CULLCCW")) {
        flags->featureFlags |= 0x2000;
    }
    LogText(" RASTER:\n");
    if (LogAbility(caps->rasterCaps, 1, "D3DPRASTERCAPS_DITHER")) {
        flags->featureFlags |= 0x200;
    }
    LogAbility(caps->rasterCaps, 2, "D3DPRASTERCAPS_ROP2");
    LogAbility(caps->rasterCaps, 4, "D3DPRASTERCAPS_XOR");
    LogAbility(caps->rasterCaps, 8, "D3DPRASTERCAPS_PAT");
    LogAbility(caps->rasterCaps, 16, "D3DPRASTERCAPS_ZTEST");
    LogAbility(caps->rasterCaps, 32, "D3DPRASTERCAPS_SUBPIXEL");
    LogAbility(caps->rasterCaps, 64, "D3DPRASTERCAPS_SUBPIXELX");
    LogAbility(caps->rasterCaps, 128, "D3DPRASTERCAPS_FOGVERTEX");
    LogAbility(caps->rasterCaps, 256, "D3DPRASTERCAPS_FOGTABLE");
    LogAbility(caps->rasterCaps, 512, "D3DPRASTERCAPS_STIPPLE");
    LogAbility(caps->rasterCaps, 0x400, "D3DPRASTERCAPS_ANTIALIASSORTDEPENDENT");
    LogAbility(caps->rasterCaps, 0x800, "D3DPRASTERCAPS_ANTIALIASSORTINDEPENDENT");
    LogAbility(caps->rasterCaps, 0x1000, "D3DPRASTERCAPS_ANTIALIASEDGES");
    LogAbility(caps->rasterCaps, 0x2000, "D3DPRASTERCAPS_MIPMAPLODBIAS");
    LogAbility(caps->rasterCaps, 0x4000, "D3DPRASTERCAPS_ZBIAS");
    LogAbility(caps->rasterCaps, 0x8000, "D3DPRASTERCAPS_ZBUFFERLESSHSR");
    LogAbility(caps->rasterCaps, 0x10000, "D3DPRASTERCAPS_FOGRANGE");
    LogAbility(caps->rasterCaps, 0x20000, "D3DPRASTERCAPS_ANISOTROPY");
    LogText(" Z COMPARE:\n");
    LogCompareCaps(caps->depthCompareCaps);
    LogText(" SOURCE BLEND:\n");
    LogAbility(caps->sourceBlendCaps, 1, "D3DPBLENDCAPS_ZERO");
    LogAbility(caps->sourceBlendCaps, 2, "D3DPBLENDCAPS_ONE");
    LogAbility(caps->sourceBlendCaps, 4, "D3DPBLENDCAPS_SRCCOLOR");
    LogAbility(caps->sourceBlendCaps, 8, "D3DPBLENDCAPS_INVSRCCOLOR");
    LogAbility(caps->sourceBlendCaps, 16, "D3DPBLENDCAPS_SRCALPHA");
    LogAbility(caps->sourceBlendCaps, 32, "D3DPBLENDCAPS_INVSRCALPHA");
    LogAbility(caps->sourceBlendCaps, 64, "D3DPBLENDCAPS_DESTALPHA");
    LogAbility(caps->sourceBlendCaps, 128, "D3DPBLENDCAPS_INVDESTALPHA");
    LogAbility(caps->sourceBlendCaps, 256, "D3DPBLENDCAPS_DESTCOLOR");
    LogAbility(caps->sourceBlendCaps, 512, "D3DPBLENDCAPS_INVDESTCOLOR");
    LogAbility(caps->sourceBlendCaps, 0x400, "D3DPBLENDCAPS_SRCALPHASAT");
    LogAbility(caps->sourceBlendCaps, 0x800, "D3DPBLENDCAPS_BOTHSRCALPHA");
    LogAbility(caps->sourceBlendCaps, 0x1000, "D3DPBLENDCAPS_BOTHINVSRCALPHA");
    LogText(" DESTINATION BLEND:\n");
    LogAbility(caps->targetBlendCaps, 1, "D3DPBLENDCAPS_ZERO");
    LogAbility(caps->targetBlendCaps, 2, "D3DPBLENDCAPS_ONE");
    LogAbility(caps->targetBlendCaps, 4, "D3DPBLENDCAPS_SRCCOLOR");
    LogAbility(caps->targetBlendCaps, 8, "D3DPBLENDCAPS_INVSRCCOLOR");
    LogAbility(caps->targetBlendCaps, 16, "D3DPBLENDCAPS_SRCALPHA");
    LogAbility(caps->targetBlendCaps, 32, "D3DPBLENDCAPS_INVSRCALPHA");
    LogAbility(caps->targetBlendCaps, 64, "D3DPBLENDCAPS_DESTALPHA");
    LogAbility(caps->targetBlendCaps, 128, "D3DPBLENDCAPS_INVDESTALPHA");
    LogAbility(caps->targetBlendCaps, 256, "D3DPBLENDCAPS_DESTCOLOR");
    LogAbility(caps->targetBlendCaps, 512, "D3DPBLENDCAPS_INVDESTCOLOR");
    LogAbility(caps->targetBlendCaps, 0x400, "D3DPBLENDCAPS_SRCALPHASAT");
    LogAbility(caps->targetBlendCaps, 0x800, "D3DPBLENDCAPS_BOTHSRCALPHA");
    LogAbility(caps->targetBlendCaps, 0x1000, "D3DPBLENDCAPS_BOTHINVSRCALPHA");
    LogText(" ALPHA COMPARE:\n");
    if (LogCompareCaps(caps->alphaCompareCaps)) {
        flags->featureFlags |= 0x800;
    }
    LogText(" SHADING CAPS:\n");
    LogAbility(caps->shadeCaps, 1, "D3DPSHADECAPS_COLORFLATMONO");
    LogAbility(caps->shadeCaps, 2, "D3DPSHADECAPS_COLORFLATRGB");
    LogAbility(caps->shadeCaps, 4, "D3DPSHADECAPS_COLORGOURAUDMONO");
    LogAbility(caps->shadeCaps, 8, "D3DPSHADECAPS_COLORGOURAUDRGB");
    LogAbility(caps->shadeCaps, 16, "D3DPSHADECAPS_COLORPHONGMONO");
    LogAbility(caps->shadeCaps, 32, "D3DPSHADECAPS_COLORPHONGRGB");
    LogAbility(caps->shadeCaps, 64, "D3DPSHADECAPS_SPECULARFLATMONO");
    LogAbility(caps->shadeCaps, 128, "D3DPSHADECAPS_SPECULARFLATRGB");
    LogAbility(caps->shadeCaps, 256, "D3DPSHADECAPS_SPECULARGOURAUDMONO");
    LogAbility(caps->shadeCaps, 512, "D3DPSHADECAPS_SPECULARGOURAUDRGB");
    LogAbility(caps->shadeCaps, 0x400, "D3DPSHADECAPS_SPECULARPHONGMONO");
    LogAbility(caps->shadeCaps, 0x800, "D3DPSHADECAPS_SPECULARPHONGRGB");
    if (LogAbility(caps->shadeCaps, 0x1000, "D3DPSHADECAPS_ALPHAFLATBLEND")) {
        flags->featureFlags |= 0x400;
        flags->blendKinds |= 1;
    }
    if (LogAbility(caps->shadeCaps, 0x2000, "D3DPSHADECAPS_ALPHAFLATSTIPPLED")) {
        flags->featureFlags |= 0x400;
        flags->blendKinds |= 4;
    }
    if (LogAbility(caps->shadeCaps, 0x4000, "D3DPSHADECAPS_ALPHAGOURAUDBLEND")) {
        flags->featureFlags |= 0x400;
        flags->blendKinds |= 2;
    }
    if (LogAbility(caps->shadeCaps, 0x8000, "D3DPSHADECAPS_ALPHAGOURAUDSTIPPLED")) {
        flags->featureFlags |= 0x400;
        flags->blendKinds |= 4;
    }
    LogAbility(caps->shadeCaps, 0x10000, "D3DPSHADECAPS_ALPHAPHONGBLEND");
    LogAbility(caps->shadeCaps, 0x20000, "D3DPSHADECAPS_ALPHAPHONGSTIPPLED");
    LogAbility(caps->shadeCaps, 0x40000, "D3DPSHADECAPS_FOGFLAT");
    LogAbility(caps->shadeCaps, 0x80000, "D3DPSHADECAPS_FOGGOURAUD");
    LogAbility(caps->shadeCaps, 0x100000, "D3DPSHADECAPS_FOGPHONG");
    LogText(" TEXTURE CAPS:\n");
    if (LogAbility(caps->textureCaps, 1, "D3DPTEXTURECAPS_PERSPECTIVE")) {
        flags->featureFlags |= 8;
    }
    LogAbility(caps->textureCaps, 2, "D3DPTEXTURECAPS_POW2");
    if (LogAbility(caps->textureCaps, 4, "D3DPTEXTURECAPS_ALPHA")) {
        flags->featureFlags |= 0x10;
    }
    LogAbility(caps->textureCaps, 8, "D3DPTEXTURECAPS_TRANSPARENCY");
    LogAbility(caps->textureCaps, 16, "D3DPTEXTURECAPS_BORDER");
    LogAbility(caps->textureCaps, 32, "D3DPTEXTURECAPS_SQUAREONLY");
    LogText(" TEXTURE FILTER:\n");
    LogAbility(caps->filterCaps, 1, "D3DPTFILTERCAPS_NEAREST");
    if (LogAbility(caps->filterCaps, 2, "D3DPTFILTERCAPS_LINEAR")) {
        flags->featureFlags |= 4;
    }
    LogAbility(caps->filterCaps, 4, "D3DPTFILTERCAPS_MIPNEAREST");
    LogAbility(caps->filterCaps, 8, "D3DPTFILTERCAPS_MIPLINEAR");
    LogAbility(caps->filterCaps, 16, "D3DPTFILTERCAPS_LINEARMIPNEAREST");
    LogAbility(caps->filterCaps, 32, "D3DPTFILTERCAPS_LINEARMIPLINEAR");
    LogText(" TEXTURE BLEND:\n");
    LogAbility(caps->textureBlendCaps, 1, "D3DPTBLENDCAPS_DECAL");
    LogAbility(caps->textureBlendCaps, 2, "D3DPTBLENDCAPS_MODULATE");
    LogAbility(caps->textureBlendCaps, 4, "D3DPTBLENDCAPS_DECALALPHA");
    LogAbility(caps->textureBlendCaps, 8, "D3DPTBLENDCAPS_MODULATEALPHA");
    LogAbility(caps->textureBlendCaps, 16, "D3DPTBLENDCAPS_DECALMASK");
    LogAbility(caps->textureBlendCaps, 32, "D3DPTBLENDCAPS_MODULATEMASK");
    LogAbility(caps->textureBlendCaps, 64, "D3DPTBLENDCAPS_COPY");
    LogAbility(caps->textureBlendCaps, 128, "D3DPTBLENDCAPS_ADD");
    LogText(" TEXTURE ADDRESS:\n");
    LogAbility(caps->addressCaps, 4, "D3DPTADDRESSCAPS_CLAMP");
    LogAbility(caps->addressCaps, 2, "D3DPTADDRESSCAPS_MIRROR");
    LogAbility(caps->addressCaps, 1, "D3DPTADDRESSCAPS_WRAP");
    LogAbility(caps->addressCaps, 8, "D3DPTADDRESSCAPS_BORDER");
    LogAbility(caps->addressCaps, 16, "D3DPTADDRESSCAPS_INDEPENDENTUV");
}

/* WHAT IT DOES: Writes the abilities of a Direct3D device to the log and gathers those the
 *      renderer asks for.
 * HOW: Turns the log on or off as asked and puts it back at the end. The parts that are filled
 *      in are logged: colour model, device, transformation, clipping, light, lines and
 *      triangles. The part for lines reads the abilities of triangles too, not its own. At the
 *      end come the largest batch and number of vertices and the best depths for picture and
 *      depth buffer.
 * Entry: 1 to write to the log, the abilities, and the flags for triangles and for lines.
 * Exit: the flags are set, also when nothing is logged. */
/* @implements 0x0067F569 ff7 LogDirect3dCaps */
void LogDirect3dCaps(int logged, TextureOrDeviceCaps *caps, FoundFeatureFlags *triangleFlags, FoundFeatureFlags *lineFlags)
{
    int clipping;
    int largestBatch;
    int theMostVertices;
    int theOldLog;
    int line[50];

    theOldLog = GetLogEnabled(GetGraphicsState());
    SetLogEnabled(logged, GetGraphicsState());
    if (caps) {
        largestBatch = 0;
        theMostVertices = 0;
        LogText("D3D DEVICE \n");
        if (caps->flagsOrTexture & 1) {
            switch ((int)caps->deviceSurface) {
            case 1:
                LogText("  MONO COLOR MODEL \n");
                break;
            case 2:
                LogText("  RGB COLOR MODEL \n");
                break;
            default:
                sprintf((int)line, (int)"  UNKNOWN COLOR MODEL: %d \n", (int)caps->deviceSurface);
                LogText((char *)line);
            }
        }
        if (caps->flagsOrTexture & 2) {
            LogAbility(caps->widthOrCaps, 1, "D3DDEVCAPS_FLOATTLVERTEX");
            LogAbility(caps->widthOrCaps, 2, "D3DDEVCAPS_SORTINCREASINGZ");
            LogAbility(caps->widthOrCaps, 4, "D3DDEVCAPS_SORTDECREASINGZ");
            LogAbility(caps->widthOrCaps, 8, "D3DDEVCAPS_SORTEXACT");
            LogAbility(caps->widthOrCaps, 16, "D3DDEVCAPS_EXECUTESYSTEMMEMORY");
            LogAbility(caps->widthOrCaps, 32, "D3DDEVCAPS_EXECUTEVIDEOMEMORY");
            LogAbility(caps->widthOrCaps, 64, "D3DDEVCAPS_TLVERTEXSYSTEMMEMORY");
            LogAbility(caps->widthOrCaps, 128, "D3DDEVCAPS_TLVERTEXVIDEOMEMORY");
            LogAbility(caps->widthOrCaps, 256, "D3DDEVCAPS_TEXTURESYSTEMMEMORY");
            LogAbility(caps->widthOrCaps, 512, "D3DDEVCAPS_TEXTUREVIDEOMEMORY");
            LogAbility(caps->widthOrCaps, 0x400, "D3DDEVCAPS_DRAWPRIMTLVERTEX");
            LogAbility(caps->widthOrCaps, 0x800, "D3DDEVCAPS_CANRENDERAFTERFLIP");
            LogAbility(caps->widthOrCaps, 0x1000, "D3DDEVCAPS_TEXTURENONLOCALVIDMEM");
        }
        if (caps->flagsOrTexture & 4) {
            LogText("TRANSFORM:\n");
            LogAbility(caps->greenMaskOrCaps, 1, "D3DTRANSFORMCAPS_CLIP");
        }
        clipping = 0;
        if (caps->flagsOrTexture & 0x10 && caps->blueMaskOrClips) {
            clipping = 1;
        }
        sprintf((int)line, (int)"  CLIP 3D %d \n", clipping);
        LogText((char *)line);
        if (caps->flagsOrTexture & 8) {
            LogText("LIGHTING:\n");
            switch (caps->lightModel) {
            case 1:
                LogText("  RGB COLOR MODEL \n");
                break;
            case 2:
                LogText("  MONO COLOR MODEL \n");
                break;
            default:
                sprintf((int)line, (int)"  UNKNOWN COLOR MODEL: %d \n", caps->lightModel);
                LogText((char *)line);
            }
            LogAbility(caps->lightCaps, 1, "D3DLIGHTCAPS_POINT");
            LogAbility(caps->lightCaps, 2, "D3DLIGHTCAPS_SPOT");
            LogAbility(caps->lightCaps, 4, "D3DLIGHTCAPS_DIRECTIONAL");
            LogAbility(caps->lightCaps, 8, "D3DLIGHTCAPS_PARALLELPOINT");
            sprintf((int)line, (int)"  MAXIMUM LIGHTS %d \n", caps->maxLights);
            LogText((char *)line);
        }
        if (caps->flagsOrTexture & 0x20) {
            LogText("LINE:\n");
            LogPrimitiveCaps((PrimitiveCaps *)((int)caps + 100), lineFlags);
        }
        if (caps->flagsOrTexture & 0x40) {
            LogText("TRIANGLE:\n");
            LogPrimitiveCaps((PrimitiveCaps *)((int)caps + 100), triangleFlags);
        }
        largestBatch = caps->maxBatchSize;
        theMostVertices = caps->maxVertexCount;
        sprintf((int)line, (int)capsLimitsFormat, largestBatch, theMostVertices);
        LogText((char *)line);
        sprintf((int)line, (int)capsDepthsFormat, FindZBufferDepth(caps->pictureDepths), FindZBufferDepth(caps->zBufferDepths));
        LogText((char *)line);
    }
    SetLogEnabled(theOldLog, GetGraphicsState());
}

/* WHAT IT DOES: Gives the address of a pixel of 16 bits on the locked picture.
 * HOW: Hand-written assembly in the original. With the software renderer drawing in memory the
 *      rows are 4096 bytes apart in its own buffer; otherwise base and row length come from the
 *      graphics record.
 * Entry: column, row and the graphics record.
 * Exit: the address of the pixel. */
/* @behaves 0x0067FA10 ff7 GetPixelAddress */
int GetPixelAddress(int x, int y, int graphics)
{
    GraphicsState *g;
    int address;

    g = (GraphicsState *)graphics;
    if (*(int *)((char *)g->softwareRenderer + 16)) {
        address = *(int *)((char *)g->softwareRenderer + 44) + (y << 12) + x * 2;
    } else {
        address = g->surfacePixels + y * g->surfacePitch + x * 2;
    }
    return address;
}

/* WHAT IT DOES: Sets a pixel of 16 bits on the locked picture.
 * HOW: Hand-written assembly in the original. Base and row length come from the graphics
 *      record.
 * Entry: column, row, colour and the graphics record.
 * Exit: the pixel is written. */
/* @behaves 0x0067FA74 ff7 SetPixel */
void SetPixel(int x, int y, int color, int graphics)
{
    GraphicsState *g;

    g = (GraphicsState *)graphics;
    *(u16 *)(g->surfacePixels + y * g->surfacePitch + x * 2) = (u16)color;
}

/* WHAT IT DOES: Would set a pixel at each corner of a triangle, to look for faults. The drawing
 *      is switched off.
 * HOW: Reads the three corners and does nothing with them. Nothing calls it.
 * Entry: the colour, the triangle and the graphics record.
 * Exit: nothing. */
/* @implements 0x0067FAA1 ff7 DrawTriangleCorners */
void DrawTriangleCorners(int colour, CornerMarkTriangle *triangle, int state)
{
    MarkedFirstCorner *firstCorner;
    MarkedSecondCorner *thisSecondCorner;
    MarkedThirdCorner *thirdCorner;

    firstCorner = triangle->firstCorner;
    thisSecondCorner = triangle->secondCorner;
    thirdCorner = triangle->thirdCorner;
    if (0) {
        SetPixel(firstCorner->pixelX, firstCorner->pixelY, colour, state);
        SetPixel(thisSecondCorner->pixelX, thisSecondCorner->pixelY, colour, state);
        SetPixel(thirdCorner->pixelX, thirdCorner->pixelY, colour, state);
    }
}

/* WHAT IT DOES: Draws the three edges of a triangle in one colour.
 * HOW: Every edge goes through the routine that clips lines; the way without clipping, for
 *      corners that both lie inside, is switched off.
 * Entry: the colour, the triangle and the graphics record.
 * Exit: nothing. */
/* @implements 0x0067FB25 ff7 DrawTriangleOutline */
void DrawTriangleOutline(int colour, ScreenTriangle *triangle, GraphicsState *state)
{
    SoftScreenVertex *cornerOne;
    SoftScreenVertex *cornerTwo;
    SoftScreenVertex *oneThirdCorner;

    cornerOne = triangle->firstCorner;
    cornerTwo = triangle->secondCorner;
    oneThirdCorner = triangle->thirdCorner;
    if (cornerOne->visible && (cornerTwo->visible && 0)) {
        DrawUnclippedLine(cornerOne->pixelX, cornerOne->pixelY, cornerTwo->pixelX, cornerTwo->pixelY, colour, state);
    } else {
        DrawClippedLine(cornerOne->pixelX, cornerOne->pixelY, cornerTwo->pixelX, cornerTwo->pixelY, colour, state);
    }
    if (cornerTwo->visible && (oneThirdCorner->visible && 0)) {
        DrawUnclippedLine(cornerTwo->pixelX, cornerTwo->pixelY, oneThirdCorner->pixelX, oneThirdCorner->pixelY, colour, state);
    } else {
        DrawClippedLine(cornerTwo->pixelX, cornerTwo->pixelY, oneThirdCorner->pixelX, oneThirdCorner->pixelY, colour, state);
    }
    if (cornerOne->visible && (oneThirdCorner->visible && 0)) {
        DrawUnclippedLine(cornerOne->pixelX, cornerOne->pixelY, oneThirdCorner->pixelX, oneThirdCorner->pixelY, colour, state);
    } else {
        DrawClippedLine(cornerOne->pixelX, cornerOne->pixelY, oneThirdCorner->pixelX, oneThirdCorner->pixelY, colour, state);
    }
}

/* WHAT IT DOES: Draws the edges of a triangle that was split for filling, to look for faults.
 *      Nothing calls it.
 * HOW: Goes through the edges of the one side, then those of the other. Each edge names its two
 *      corners by number, and its colour comes from a table by its place on the side.
 * Entry: the split triangle and the graphics record.
 * Exit: nothing. */
/* @implements 0x0067FC9F ff7 DrawTriangleSides */
void DrawTriangleSides(SplitTriangle *triangle, GraphicsState *state)
{
    int otherStartValue;
    int endNumber;
    int fromNumber;
    int secondNumber;
    int edge;
    SplitTriangleCorner *ownToCorner;
    SplitTriangleCorner *startCorner;

    for (edge = 0; edge < triangle->firstSideEdges; edge++) {
        fromNumber = *(int *)((char *)triangle + edge * 36 + 20);
        secondNumber = *(int *)((char *)triangle + edge * 36 + 24);
        startCorner = (SplitTriangleCorner *)*(int *)((char *)triangle + fromNumber * 4);
        ownToCorner = (SplitTriangleCorner *)*(int *)((char *)triangle + secondNumber * 4);
        DrawClippedLine(startCorner->pixelX, startCorner->pixelY, ownToCorner->pixelX, ownToCorner->pixelY, triangleSideColours[edge], state);
    }
    for (edge = 0; edge < triangle->secondSideEdges; edge++) {
        otherStartValue = *(int *)((char *)triangle + edge * 36 + 92);
        endNumber = *(int *)((char *)triangle + edge * 36 + 96);
        startCorner = (SplitTriangleCorner *)*(int *)((char *)triangle + otherStartValue * 4);
        ownToCorner = (SplitTriangleCorner *)*(int *)((char *)triangle + endNumber * 4);
        DrawClippedLine(startCorner->pixelX, startCorner->pixelY, ownToCorner->pixelX, ownToCorner->pixelY, triangleSideColours[edge], state);
    }
}

/* WHAT IT DOES: Copies a rectangle of pixels from one picture to another.
 * HOW: Hand-written assembly in the original. Copies two pixels of 16 bits at a time; an odd
 *      last column is left out, and at least one pair and one row are copied.
 * Entry: size in pixels, then column, row, row length in bytes and base of the source, then the
 *        same four of the target.
 * Exit: the target is written. */
/* @behaves 0x0067FDC3 ff7 CopyPixelRect */
void CopyPixelRect(int width, int height, int sourceX, int sourceY, int sourcePitch, int source, int x, int y, int pitch, int target)
{
    int *from;
    int *to;
    int count;

    source += sourceY * sourcePitch + sourceX * 2;
    target += y * pitch + x * 2;
    do {
        from = (int *)source;
        to = (int *)target;
        count = (u32)width >> 1;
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

/* WHAT IT DOES: Copies a rectangle of pixels at twice its size.
 * HOW: Hand-written assembly in the original. Every pixel of 16 bits is stored twice in a row
 *      and in the row below. At least one pixel and one row are copied.
 * Entry: size of the source in pixels, then column, row, row length in bytes and base of the
 *        source, then the same four of the target.
 * Exit: the target is written. */
/* @behaves 0x0067FE29 ff7 CopyPixelRectDoubled */
void CopyPixelRectDoubled(int width, int height, int sourceX, int sourceY, int sourcePitch, int source, int x, int y, int pitch, int target)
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
