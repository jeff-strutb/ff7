/* surfaces.cpp: what the modes had of their own between them and DirectDraw. */
#include "records.h"
#include "rdr.h"

/* the text of coaster.cpp over its picture, for its makers */
void WriteCoasterText(int arg0, int arg1, int arg2, CoasterTextScreen *arg3)
{
}

/* keys of the battle's makers: the frame limit off or changed, text over the picture */
void OnBattleKey(int arg0, int arg1)
{
}

/* ---- the field ---- */

/* The screen's format, in which the field once made its pictures: 5, 6 and 5 bits. */
int ReadScreenPixelFormat(GraphicsState *arg0)
{
    screenIs565 = 1;
    screenRedMask = 0xF800;
    screenGreenMask = 0x7E0;
    screenBlueMask = 0x1F;
    return 1;
}

void TakeFieldSurfaces(GraphicsState *arg0)
{
    fieldUsesHardware = 1;
}

int OpenFieldGraphics(void)
{
    GraphicsState *g = GetGraphicsState();
    if (!OpenGraphics(g))
        return 0;
    TakeFieldSurfaces(g);
    return 1;
}

void FieldGraphicsStub(void)
{
}

int FlipFieldScreen(void)
{
    FlipScreen(GetGraphicsState());
    return 1;
}

MemoryBlock *AllocFieldPicture(int arg0, int arg1)
{
    static char file[] = "C:\\FF7\\field\\src\\ad_ddraw.cpp";
    return AllocateMemory(arg0 * arg1 * 2, file, 920);
}

/* ---- the war at Fort Condor ---- */

/* The help picture, which the original copied to the surface it was drawing on: a part of a picture of 16-bit
 * pixels, shown as it is. Both rectangles are left, top, right, bottom. */
void CopyHelpToSurface(int *, MemoryBlock *arg1, GraphicsPaletteOrRect *arg2, GraphicsPaletteOrRect *arg3, int arg4)
{
    static uint32_t s_texture;
    static unsigned char s_rgba[640 * 480 * 4];
    const u16 *from = (const u16 *)arg1;
    const int *s = as<int>(arg2), *t = as<int>(arg3);
    int w = condorViewWidth, h = s[3] - s[1], x, y;
    if (!from || w <= 0 || h <= 0 || w > 640 || h > 480)
        return;
    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++) {
            int c = from[(s[1] + y) * arg4 + s[0] + x], r = c >> 11, g = c >> 5 & 63, b = c & 31;
            unsigned char *d = s_rgba + (y * w + x) * 4;
            d[0] = (unsigned char)(r << 3 | r >> 2);
            d[1] = (unsigned char)(g << 2 | g >> 4);
            d[2] = (unsigned char)(b << 3 | b >> 2);
            d[3] = 255;
        }
    s_texture = rdr_texture(s_texture, s_rgba, w, h);
    gfx_picture(s_texture, (float)t[0], (float)t[1], (float)(t[0] + w), (float)(t[1] + h), 1, 1);
}

/* What else asks for a surface's pixels nothing calls, and no surface has any here. */
int LockCondorSurface(int *, int *, int *) { return 0; }
int UnlockCondorSurface(int *) { return 1; }

void TakeCondorSurfaces(GraphicsState *arg0)
{
}

int OpenCondorGraphics(void)
{
    return OpenGraphics(GetGraphicsState());
}

void CloseCondorGraphics(void)
{
}

int ReadCondorPixelFormat(GraphicsState *arg0)
{
    condorPixelLayout = 0;
    condorRedMask = 0xF800;
    condorGreenMask = 0x7E0;
    condorBlueMask = 0x1F;
    return 1;
}

MemoryBlock *AllocateCondorPicture(int arg0, int arg1)
{
    static char file[] = "C:\\FF7\\condor\\cd_ddraw.cpp";
    return AllocateMemory(arg0 * arg1 * 2, file, 225);
}

/* ---- the chocobo races ---- */

void KeepRaceSurfaces(GraphicsState *arg0)
{
}

int OpenRaceGraphics(void)
{
    return OpenGraphics(GetGraphicsState());
}

void CloseRaceGraphics(void)
{
}

int ReadScreenPixelLayout(GraphicsState *arg0)
{
    raceScreen555 = 0;
    raceRedShift = 0xF800;
    raceGreenShift = 0x7E0;
    raceBlueShift = 0x1F;
    return 1;
}
