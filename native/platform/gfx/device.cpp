/* device.cpp: the application record's start and end, the driver table, the present and the messages,
 * in place of directx.cpp, dx_driver.cpp, dx_view.cpp and dx_dbg.cpp. The window is main.c's. */
#include <string.h>

#include "records.h"

static char s_file[] = "C:\\lib\\src\\graphics\\directx.cpp";

/* ---- the application record -------------------------------------------------------------------- */

void SetGraphicsState(GraphicsState *arg0) { currentGraphicsState = arg0; }

GraphicsState *GetGraphicsState(void) { return currentGraphicsState; }

/* a new one, with what the original starts from: 640 x 480, 16 bits, a card that draws in 3D */
GraphicsState *NewDefaultGraphicsState(void)
{
    GraphicsState *g = (GraphicsState *)AllocateClearedMemory(1, 0xa90, s_file, 55);
    if (!g)
        return 0;
    g->debugOutput = 1;
    g->logEnabled = 1;
    g->clockFrequency = MeasureClockRate(AT(ClockReading *, REF(g) + 56));
    g->viewAngle = 90.0f;
    g->nearPlane = 0x40a00000;                        /* 5.0, the near plane */
    g->farPlane = 2000.0f;
    g->flipOn = 1;
    g->helperRoutines = REF(dllHelperRoutines);
    g->screenWidth = 640;
    g->screenHeight = 480;
    g->viewportWidth = 640;
    g->viewportHeight = 480;
    g->viewportRight = 639;
    g->viewportBottom = 479;
    g->screenBits = 16;
    g->fullScreen = 1;
    g->usePrimaryDevice = 1;
    g->surfaceCount = 2;
    g->use3dDevice = 1;
    g->useSoftware3d = 1;
    g->useZBuffer = 1;
    g->useRgbColourModel = 1;
    g->matrixStackDepth = 32;
    g->windowTitle = REF("DEFAULT");
    g->windowClassName = REF("DEFAULT CLASS");
    g->endProgram = REF(RequestProgramEnd);
    return g;
}

void FreeGraphicsState(void)
{
    GraphicsState *g = GetGraphicsState();
    if (g) {
        CloseLogFile(g->logFile);
        FreeMemory(REF(g), s_file, 143);
        SetGraphicsState(0);
    }
}

void RequestProgramEnd(refarg<GraphicsState> arg0_in)
{
    GraphicsState *arg0 = arg0_in;
    if (arg0)
        arg0->endRequested = 1;
}

/* The window is there already: what the original's window code told the game, and the game's start. */
int CreateGameWindow(int arg0, GraphicsState *arg1)
{
    arg1->window = 1;
    arg1->desktopWidth = 640;
    arg1->desktopHeight = 480;
    arg1->desktopBits = 16;
    *AT(int *, REF(arg1) + 0x18) = 640;
    *AT(int *, REF(arg1) + 0x1C) = 480;
    if (!arg1->screenBits)
        arg1->screenBits = 16;
    if (arg1->startProgram) {
        if (!AT(int (*)(int), arg1->startProgram)(REF(arg1)))
            return 0;
        if (arg1->enterMode)
            AT(int (*)(int), arg1->enterMode)(REF(arg1));
    }
    return 1;
}

/* a message with a title; 1 is the answer OK */
int ShowGraphicsMessage(GraphicsState *arg0, char *arg1, char *arg2, int arg3)
{
    ff7_log("%s: %s", arg2, arg1);
    return arg0 ? 1 : 2;
}

/* surfaces are never lost here */
int RestoreLostSurfaces(GraphicsState *arg0) { return 1; }

/* A surface of the screen; only whether there is one is asked now. */
int *GetScreenSurface(int arg0) { return 0; }

int GetSoftwarePicture(SoftwarePictureInfo *arg0, GraphicsState *arg1) { return 0; }

/* the driver's work memory: a page start inside the block that the caller gives */
void SetSoftwareWorkMemory(int arg0, GraphicsState *arg1)
{
    ClearMemory(0xac30, arg0);
    arg1->rendererMemory = (arg0 + 0x1000) & ~0xfff;
}

/* There is this one driver, whichever the settings name. */
int ChooseGraphicsDriver(GraphicsDriverChoice *arg0, GraphicsState *arg1)
{
    if (!arg1)
        return 0;
    arg1->driverKind = 0;
    *AT(Block36 *, REF(arg1) + 0xa68) = *(Block36 *)arg0;
    return 1;
}

/* ---- the table ------------------------------------------------------------------------------------ */

int StartDirect3dDriver(void) { return 1; }

void EndDirect3dDriver(void) {}

/* Nothing of the game reads or writes the screen's pixels: a lock finds none. */
LockedSurface *LockDirect3dSurface(int arg0) { return 0; }

int UnlockDirect3dSurface(int arg0) { return 0; }

/* closes a counting period of the frame counter once it is over */
static void count_frames(GraphicsState *g)
{
    FRAME {
        SLOT int now[2];
        SLOT int passed[2];
    } L;
    ReadClockCounter(REF(L.now));
    SubtractClockTime(REF(L.now), REF(g) + 80, REF(L.passed));
    if (ClockTimeToDouble(AT(ClockReading *, REF(L.passed))) >= g->clockFrequency) {
        *AT(double *, REF(g) + 72) = *AT(double *, REF(g) + 64);
        *AT(double *, REF(g) + 64) = 0.0;
        ReadClockCounter(REF(g) + 80);
    }
}

/* f10 */
void FlipDirect3dScreen(refarg<GraphicsState> arg0_in)
{
    GraphicsState *arg0 = arg0_in;
    gfx_present();
    count_frames(arg0);
}

DriverTable *CreateDirect3dDriver(GraphicsState *arg0)
{
    DriverTable *t = AT(DriverTable *, REF(NewDriverTable()));
    if (!t)
        return 0;
    t->startDriver = REF(StartDirect3dDriver);
    t->endDriver = REF(EndDirect3dDriver);
    t->lockSurface = REF_ANSWER(LockDirect3dSurface);
    t->unlockSurface = REF(UnlockDirect3dSurface);
    t->flip = REF(FlipDirect3dScreen);
    t->clear = REF(ClearDirect3dScreen);
    t->clearAll = REF(ClearDirect3dAll);
    t->setViewport = REF(SetDirect3dViewport);
    t->setBackground = REF(SetDirect3dBackground);
    t->preparePolygonSet = REF(AllocateDrawBatches);
    t->loadGroup = REF(BuildDrawBatch);
    t->setMatrix = REF(SetDirect3dMatrix);
    t->unloadTexture = REF(UnloadDirect3dTexture);
    t->loadTexture = REF_ANSWER(LoadDirect3dTexture);
    t->paletteChanged = REF(UploadPalette);
    t->writePalette = REF(StorePaletteColours);
    t->getBlendSettings = REF_ANSWER(FindSupportedBlendMode);
    t->lightPolygonSet = REF(LightVertexColours);
    t->setRenderFeature = REF(SetDirect3dFeature);
    t->bindRenderState = REF(ApplyDirect3dRenderState);
    t->usePlainState = REF(ApplyPlainDeviceState);
    t->useTexturedState = REF(ApplyTexturedDeviceState);
    t->useBlendState = REF(ApplyBlendState);
    t->drawPolygonSet = REF(DrawPolygonSetInScene);
    t->drawDeferred = REF(DrawDeferredByBatch);
    t->drawSprite = REF(DrawSpriteInScene);
    t->startPass = REF(StartDirect3dPass);
    t->beginScene = REF(BeginDirect3dScene);
    t->endScene = REF(EndDirect3dScene);
    t->drawSortedItem = REF(DrawSortedDirect3dItem);
    t->startFlat2d = REF(StartFlatSprites);
    t->startSmooth2d = REF(StartFlatSprites);
    t->startTextured2d = REF(StartTexturedSprites);
    t->startPaletted2d = REF(StartOnePaletteSprites);
    t->startManyPalettes2d = REF(StartManyPaletteSprites);
    t->drawFlat2d = REF(DrawScreenBlock);
    t->drawSmooth2d = REF(DrawScreenBlock);
    t->drawTextured2d = REF(DrawScreenBlock);
    t->drawPaletted2d = REF(DrawScreenBlockByPalette);
    t->startFlat3d = REF(StartFlatSprites3d);
    t->startSmooth3d = REF(StartFlatSprites3d);
    t->startTextured3d = REF(StartTexturedSprites3d);
    t->startPaletted3d = REF(StartOnePaletteSprites3d);
    t->startManyPalettes3d = REF(StartManyPaletteSprites3d);
    t->drawFlat3d = REF(DrawSpaceBlock);
    t->drawSmooth3d = REF(DrawSpaceBlock);
    t->drawTextured3d = REF(DrawSpaceBlock);
    t->drawPaletted3d = REF(DrawSpaceBlockByPalette);
    t->startFlatLines = REF(StartLines);
    t->startSmoothLines = REF(StartLines);
    t->drawFlatLines = REF(DrawLineBlock);
    t->drawSmoothLines = REF(DrawLineBlock);
    t->drawLayer = REF(DrawWholeLayer);
    return t;
}

/* ---- the start and the end ----------------------------------------------------------------------------- */

/* a list of matrices for the game to use up in one frame */
static PointerStack *matrices(int n)
{
    PointerStack *l = MakePointerStack(n);
    int i;
    if (l)
        for (i = 0; i < l->capacity; i++)
            l->items[i] = REF(NewMatrix());
    return l;
}

static void free_matrices(PointerStack *l)
{
    int i;
    if (!l)
        return;
    for (i = 0; i < l->capacity; i++)
        FreeMatrix(l->items[i]);
    FreePointerStack(l);
}

/* what the game's own part of the library keeps in the record */
static void make_lists(GraphicsState *g)
{
    int i;
    g->layer = (TextureImage *)MakeLinkedList(REF(LayerItemCallback));
    g->featureStates = CreateFeatureStates(g);
    CreateBlendStates(g);
    CreatePassStartSets(g);
    g->drawStats = NewDrawStats();
    g->clearedDrawStats = REF(NewDrawStats());
    ClearMemory(252, g->clearedDrawStats);
    g->textureFiles = (int *)MakeObjectRegistry((void *)ReleaseFileEntry);
    if (g->matrixStackDepth > 0) {
        g->matrixStack = matrices(g->matrixStackDepth);
        g->spareMatrixStack = matrices(g->matrixStackDepth);
    }
    g->cameraMatrix = NewMatrix();
    g->depthSortList = NewDepthSortList(0x800, 0x10000, 512);
    g->instancePool = REF(NewInstancePool(512));
    g->spriteKit = REF(NewSpriteKit(50, 256, 50, 256, g));
    g->psxMatrixStack = MakePointerStack(20);
    if (g->psxMatrixStack)
        for (i = 0; i < g->psxMatrixStack->capacity; i++) {
            g->psxMatrixStack->items[i] = REF(AllocateClearedMemory(1, 30, s_file, 0x590));
            if (g->psxMatrixStack->items[i])
                PsxSetIdentityMatrix(AT(PsxTurnMatrix *, g->psxMatrixStack->items[i]));
        }
    ReadClockCounter(REF(g) + 80);
    g->deferredDrawings = (DeferredList *)NewDeferredList(100);
}

static void free_lists(GraphicsState *g)
{
    int i;
    FreeDeferredList(g->deferredDrawings);
    FreeDepthSortList(g->depthSortList);
    FreeBlendStates(g);
    FreeFeatureStates(g->featureStates, REF(g));
    g->featureStates = 0;
    FreePassStartSets(g);
    FreeDrawStats(AT(DrawStats *, g->clearedDrawStats));
    g->clearedDrawStats = 0;
    FreeDrawStats(g->drawStats);
    g->drawStats = 0;
    if (g->psxMatrixStack) {
        for (i = 0; i < g->psxMatrixStack->capacity; i++)
            FreeMemory(g->psxMatrixStack->items[i], s_file, 0x902);
        FreePointerStack(g->psxMatrixStack);
    }
    free_matrices(g->spareMatrixStack);
    free_matrices(g->matrixStack);
    FreeMatrix(REF(g->cameraMatrix));
    FreeInstancePool(g->instancePool);
    g->instancePool = 0;
    FreeSpriteKit(as<int>(g->spriteKit));
    g->spriteKit = 0;
    FreeObjectRegistry(g->textureFiles);
    g->textureFiles = 0;
    FreeLinkedListAt(AT(GraphicsState *, REF(g) + 744));
}

/* black pictures, so that nothing old is shown */
static void go_black(GraphicsState *g)
{
    FRAME { SLOT float c[4]; } L;
    L.c[0] = L.c[1] = L.c[2] = 0;
    L.c[3] = 1;
    SetBackgroundColour(REF(L.c), g);
    ClearScreen(g);
    FlipScreen(g);
}

/* the device: 1 when it is ready */
int OpenGraphics(GraphicsState *arg0)
{
    if (!arg0)
        return 0;
    arg0->driverKind = 0;
    arg0->driverParts = 3;
    arg0->driverTable = REF(CreateDirect3dDriver(arg0));
    if (!arg0->driverTable)
        return 0;
    gfx_dev_open();

    /* A card of the time that can do everything the game knows how to use, but for the texture blend
     * that it would draw shadows with in another way (bit 1). */
    arg0->use3dDevice = 1;
    arg0->useDirect3d2 = 1;
    arg0->useSoftware3d = 0;  /* Allow the game's per-draw texture filtering requests. */
    arg0->useZBuffer = 1;
    arg0->triangleAlphaCaps = 1 | 4;
    *AT(int *, REF(arg0) + 0x398) = ~0;        /* its two lists of texture blends: all */
    *AT(int *, REF(arg0) + 0x39c) = ~0;
    SetPixelFormatMasks(16, 0xF800, 0x7E0, 0x1F, 0, AT(TextureImage *, REF(arg0) + 0x79c));
    *AT(int *, REF(arg0) + 0x79c) = 640;
    *AT(int *, REF(arg0) + 0x7a0) = 480;
    *AT(int *, REF(arg0) + 0x7a4) = 1280;

    memset(&gfx_st, 0, sizeof gfx_st);
    gfx_st.cull = GFX_CULL_CCW;
    gfx_st.ztest = gfx_st.zwrite = 1;
    gfx_st.src = GFX_ONE;
    gfx_st.dst = GFX_ZERO;

    arg0->graphicsReady = 1;
    FillColourTables(AT(int *, arg0->rendererMemory + 0x9000), AT(int *, arg0->rendererMemory + 0x9410), AT(int *, arg0->rendererMemory + 0x9820),
                  AT(TextureImage *, REF(arg0) + 0x79c));
    arg0->redPixels = AT(int *, arg0->rendererMemory + 0x9008);
    arg0->greenPixels = AT(int *, arg0->rendererMemory + 0x9418);
    arg0->bluePixels = AT(int *, arg0->rendererMemory + 0x9828);
    SetViewport(0, 0, arg0->screenWidth, arg0->screenHeight, arg0);
    go_black(arg0);
    make_lists(arg0);
    return 1;
}

void CloseGraphics(GraphicsState *arg0)
{
    if (!arg0 || !arg0->graphicsReady)
        return;
    go_black(arg0);
    free_lists(arg0);
    FreeMemory(REF(arg0->driverFileName), s_file, 0xa1b);
    FreeDriverTable(as<DriverTable>(arg0->driverTable));
    arg0->driverTable = 0;
    arg0->graphicsReady = 0;
    gfx_dev_close();
}

/* ---- messages ------------------------------------------------------------------------------------------------ */

/* The game's own log files (APP.LOG and the file list) are the platform's log. */
LogFile *OpenLogFile(void *)
{
    return AT(LogFile *, ff7_calloc(1, 24));
}

void CloseLogFile(LogFile *arg0)
{
    ff7_free(arg0);
}

void WriteLogFile(int arg0, LogFile *arg1)
{
    LogText(AT(char *, arg0));
}

void LogText(char *arg0)
{
    size_t n = arg0 ? strlen(arg0) : 0;
    while (n && (arg0[n - 1] == '\n' || arg0[n - 1] == ' '))
        n--;
    if (n)
        ff7_log("%.*s", (int)n, arg0);
}

/* a line with a colour in the screen's format */
void DrawUnclippedLine(int arg0, int arg1, int arg2, int arg3, int arg4, GraphicsState *arg5)
{
    unsigned r = arg4 >> 11 & 31, g = arg4 >> 5 & 63, b = arg4 & 31;
    gfx_line((float)arg0, (float)arg1, (float)arg2, (float)arg3,
             (r * 255 / 31) << 16 | (g * 255 / 63) << 8 | b * 255 / 31);
}
