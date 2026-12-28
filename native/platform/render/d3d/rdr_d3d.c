/* rdr_d3d.c: rdr.h on Windows. Direct3D 12 where the machine has it, else Direct3D 11.
 * FF7_D3D=11 or 12 in the environment asks for one of them only.
 *
 * It keeps a copy of every texture's pixels. A graphics device can vanish while the game runs
 * (a driver update, a driver reset); the renderer is then opened again and the textures are given
 * back under the same ids, so the game never knows. Only pictures made by rdr_grab are lost with
 * the device: they come back black. */
#define WIN32_LEAN_AND_MEAN
#define COBJMACROS
#define CINTERFACE
#include <windows.h>
#include <initguid.h>
#include <dxgi1_5.h>
#include <d3dcompiler.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rdr_d3d.h"

typedef struct shadow {
    uint8_t *px;             /* NULL: a grabbed picture */
    int w, h;
    int live;
} shadow;

static const rdr_backend *s_api;
static int      s_opened;    /* rdr_open succeeded; s_api can still be NULL while a device is awaited */
static void    *s_window;
static int      s_w, s_h, s_vsync, s_want, s_losses;
static shadow  *s_tex;
static uint32_t s_ntex, s_next = 1;

int rdrd_lost;

/* ---- shared by the two renderers ----------------------------------------------------------- */
void rdrd_lose(const char *who, long hr)
{
    if (!rdrd_lost)
        fprintf(stderr, "rdr: %s: the device is lost (0x%08lx)\n", who, (unsigned long)hr);
    rdrd_lost = 1;
}

int rdrd_debug(void)
{
    const char *e = getenv("FF7_D3D_DEBUG");
    return e && *e && *e != '0';
}

void *rdrd_factory(const void *iid)
{
    typedef HRESULT (WINAPI *make_fn)(REFIID, void **);
    static make_fn fn;
    void *f = NULL;
    if (!fn) {
        HMODULE m = LoadLibraryA("dxgi.dll");
        if (m)
            fn = (make_fn)(void *)GetProcAddress(m, "CreateDXGIFactory1");
    }
    return fn && SUCCEEDED(fn((REFIID)iid, &f)) ? f : NULL;
}

int rdrd_tearing(void *factory)
{
    IDXGIFactory5 *f = NULL;
    BOOL yes = FALSE;
    if (!factory || FAILED(IUnknown_QueryInterface((IUnknown *)factory, &IID_IDXGIFactory5, (void **)&f)))
        return 0;
    if (FAILED(IDXGIFactory5_CheckFeatureSupport(f, DXGI_FEATURE_PRESENT_ALLOW_TEARING, &yes, sizeof yes)))
        yes = FALSE;
    IDXGIFactory5_Release(f);
    return yes != FALSE;
}

void *rdrd_compile(const char *entry, const char *target, size_t *n)
{
    return rdrd_compile_source(k_rdr_hlsl,entry,target,n);
}

void *rdrd_compile_source(const char *source, const char *entry, const char *target, size_t *n)
{
    typedef HRESULT (WINAPI *compile_fn)(LPCVOID, SIZE_T, LPCSTR, const D3D_SHADER_MACRO *, ID3DInclude *,
                                         LPCSTR, LPCSTR, UINT, UINT, ID3DBlob **, ID3DBlob **);
    static compile_fn fn;
    ID3DBlob *code = NULL, *err = NULL;
    void *out = NULL;
    HRESULT hr;
    if (!fn) {
        HMODULE m = LoadLibraryA("d3dcompiler_47.dll");
        if (m)
            fn = (compile_fn)(void *)GetProcAddress(m, "D3DCompile");
        if (!fn) {
            fprintf(stderr, "rdr: no d3dcompiler_47.dll\n");
            return NULL;
        }
    }
    hr = fn(source, strlen(source), "rdr_hlsl", NULL, NULL, entry, target,
            D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &code, &err);
    if (FAILED(hr) || !code) {
        fprintf(stderr, "rdr: %s %s: 0x%08lx %s\n", entry, target, (unsigned long)hr,
                err ? (const char *)ID3D10Blob_GetBufferPointer(err) : "");
    } else {
        *n = ID3D10Blob_GetBufferSize(code);
        if ((out = malloc(*n)) != NULL)
            memcpy(out, ID3D10Blob_GetBufferPointer(code), *n);
    }
    if (code)
        ID3D10Blob_Release(code);
    if (err)
        ID3D10Blob_Release(err);
    return out;
}

void rdrd_client(void *hwnd, int *w, int *h)
{
    RECT r;
    *w = *h = 0;
    if (hwnd && !IsIconic((HWND)hwnd) && GetClientRect((HWND)hwnd, &r) && r.right > r.left && r.bottom > r.top) {
        *w = (int)(r.right - r.left);
        *h = (int)(r.bottom - r.top);
    }
}

void rdrd_nap(void)
{
    static LARGE_INTEGER freq, last;
    LARGE_INTEGER now;
    double ms;
    if (!freq.QuadPart)
        QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&now);
    ms = (double)(now.QuadPart - last.QuadPart) * 1000.0 / (double)freq.QuadPart;
    if (ms >= 0 && ms < 16.0)
        Sleep((DWORD)(16.6 - ms));
    QueryPerformanceCounter(&last);
}

int rdrd_scissor(int x0, int y0, int x1, int y1, int w, int h, int32_t out[4])
{
    out[0] = x0 < 0 ? 0 : x0;
    out[1] = y0 < 0 ? 0 : y0;
    out[2] = x1 > w ? w : x1;
    out[3] = y1 > h ? h : y1;
    return out[2] > out[0] && out[3] > out[1];
}

void rdrd_consts(const rdr_state *s, rdrd_const *c)
{
    int i;
    memset(c, 0, sizeof *c);
    /* a little above the reference value, so that an alpha equal to it fails the test even when the
     * interpolated vertex alpha comes out a last bit over 1 */
    c->alpha_ref = s->alpha_test ? (float)s->alpha_ref + 1.0f / 1024 : -1.0f;
    if (s->fog) {
        c->fog = 1;
        for (i = 0; i < 3; i++)
            c->fog_rgb[i] = (float)s->fog_rgb[i] / 255.0f;
    }
    c->film = s->film;
    c->film_size[0] = s->film_w;
    c->film_size[1] = s->film_h;
    memcpy(c->film_at, s->film_at, sizeof c->film_at);
}

int rdrd_whole(int prim, int n)
{
    return prim == RDR_TRIANGLES ? n - n % 3 : prim == RDR_LINES ? n - n % 2 : n;
}

float rdrd_factor(int blend)
{
    return blend == RDR_BLEND_QUARTER ? 0.25f : 0.5f;
}

int rdrd_part(const uint8_t **rgba, int *x, int *y, int *w, int *h, int stride, int tw, int th)
{
    if (*x < 0) {
        *rgba += (ptrdiff_t)-*x * 4;
        *w += *x;
        *x = 0;
    }
    if (*y < 0) {
        *rgba += (ptrdiff_t)-*y * stride;
        *h += *y;
        *y = 0;
    }
    if (*w > tw - *x)
        *w = tw - *x;
    if (*h > th - *y)
        *h = th - *y;
    return *w > 0 && *h > 0;
}

/* ---- the choice ---------------------------------------------------------------------------- */
static int choose(void)
{
    int w = s_w, h = s_h;
    s_api = NULL;
    if (s_want != 11) {
        rdrd_lost = 0;
        if (rdr_d3d12_backend.open(s_window, w, h, s_vsync))
            s_api = &rdr_d3d12_backend;
    }
    if (!s_api && s_want != 12) {
        rdrd_lost = 0;
        if (rdr_d3d11_backend.open(s_window, w, h, s_vsync))
            s_api = &rdr_d3d11_backend;
    }
    return s_api != NULL;
}

/* the device was lost: another one, with every texture given back */
static void recover(void)
{
    static unsigned tries;
    uint32_t i;
    if (s_api) {
        tries = 0;
        s_api->target(&s_w, &s_h);
        s_api->close();
        s_api = NULL;
        if (++s_losses == 3 && s_want == 0) {
            fprintf(stderr, "rdr: lost three times: Direct3D 11 from now on\n");
            s_want = 11;
        }
    }
    if (tries++ % 30)                        /* a driver being replaced takes a while: twice a second */
        return;
    if (!choose()) {
        rdrd_lost = 1;
        return;
    }
    rdrd_lost = 0;
    for (i = 1; i < s_ntex; i++) {
        shadow *t = &s_tex[i];
        uint8_t *black = NULL;
        if (!t->live)
            continue;
        if (!t->px) {
            size_t k, n = (size_t)t->w * (size_t)t->h;
            if (!(black = (uint8_t *)calloc(n, 4)))
                continue;
            for (k = 0; k < n; k++)
                black[k * 4 + 3] = 255;
        }
        s_api->texture(i, t->px ? t->px : black, t->w, t->h);
        free(black);
    }
    fprintf(stderr, "rdr: %s again\n", s_api->name);
}

int rdr_open(void *window, int w, int h, int vsync)
{
    const char *e = getenv("FF7_D3D");
    if (s_opened)
        rdr_close();
    s_window = window;
    s_w = w > 0 ? w : 1;
    s_h = h > 0 ? h : 1;
    s_vsync = vsync != 0;
    s_want = e && !strcmp(e, "11") ? 11 : e && !strcmp(e, "12") ? 12 : 0;
    s_losses = 0;
    if (!choose()) {
        fprintf(stderr, "rdr: no Direct3D %s\n", s_want == 11 ? "11" : s_want == 12 ? "12" : "12 or 11");
        return 0;
    }
    s_opened = 1;
    return 1;
}

void rdr_close(void)
{
    uint32_t i;
    if (s_api)
        s_api->close();
    s_api = NULL;
    s_opened = 0;
    rdrd_lost = 0;
    for (i = 0; i < s_ntex; i++)
        free(s_tex[i].px);
    free(s_tex);
    s_tex = NULL;
    s_ntex = 0;
    s_next = 1;
}

const char *rdr_name(void)
{
    return s_api ? s_api->name : "Direct3D";
}

void rdr_target(int *w, int *h)
{
    if (s_api) {
        s_api->target(w, h);
    } else {
        *w = s_w;
        *h = s_h;
    }
}

/* ---- textures ------------------------------------------------------------------------------ */
/* id's shadow, or a free one's when id is 0; NULL: no room */
static shadow *slot(uint32_t *id)
{
    uint32_t i = *id;
    if (!i) {
        for (i = s_next; i < s_ntex && s_tex[i].live; i++)
            ;
    }
    if (i >= RDRD_ID_MAX)
        return NULL;
    if (i >= s_ntex) {
        uint32_t n = s_ntex ? s_ntex : 256;
        shadow *t;
        while (n <= i)
            n *= 2;
        if (!(t = (shadow *)realloc(s_tex, n * sizeof *t)))
            return NULL;
        memset(t + s_ntex, 0, (n - s_ntex) * sizeof *t);
        s_tex = t;
        s_ntex = n;
    }
    if (!*id)
        s_next = i + 1;
    *id = i;
    return &s_tex[i];
}

uint32_t rdr_texture(uint32_t id, const uint8_t *rgba, int w, int h)
{
    shadow *t;
    size_t n;
    if (!s_opened || !rgba || w <= 0 || h <= 0 || !(t = slot(&id)))
        return 0;
    if (s_api && !rdrd_lost && !s_api->texture(id, rgba, w, h) && !rdrd_lost)
        return 0;
    n = (size_t)w * (size_t)h * 4;
    if (!t->px || t->w != w || t->h != h) {
        free(t->px);
        t->px = (uint8_t *)malloc(n);
    }
    if (t->px)
        memcpy(t->px, rgba, n);
    t->w = w;
    t->h = h;
    t->live = 1;
    return id;
}

void rdr_texture_part(uint32_t id, const uint8_t *rgba, int x, int y, int w, int h, int stride)
{
    shadow *t;
    int j;
    if (!id || id >= s_ntex || !s_tex[id].live || !rgba)
        return;
    t = &s_tex[id];
    if (!stride)
        stride = w * 4;
    if (!rdrd_part(&rgba, &x, &y, &w, &h, stride, t->w, t->h))
        return;
    if (s_api)
        s_api->texture_part(id, rgba, x, y, w, h, stride);
    for (j = 0; t->px && j < h; j++)
        memcpy(t->px + ((size_t)(y + j) * (size_t)t->w + (size_t)x) * 4, rgba + (ptrdiff_t)j * stride, (size_t)w * 4);
}

void rdr_texture_free(uint32_t id)
{
    if (!id || id >= s_ntex || !s_tex[id].live)
        return;
    if (s_api)
        s_api->texture_free(id);
    free(s_tex[id].px);
    memset(&s_tex[id], 0, sizeof s_tex[id]);
    if (id < s_next)
        s_next = id;
}

uint32_t rdr_grab(uint32_t id)
{
    shadow *t;
    int w, h;
    if (!s_opened || !(t = slot(&id)))
        return 0;
    rdr_target(&w, &h);
    if (s_api && !rdrd_lost && !s_api->grab(id) && !rdrd_lost)
        return 0;
    free(t->px);
    t->px = NULL;
    t->w = w;
    t->h = h;
    t->live = 1;
    return id;
}

/* ---- the frame ----------------------------------------------------------------------------- */
void rdr_begin(void)
{
    if (s_opened && (rdrd_lost || !s_api))
        recover();
    if (s_api)
        s_api->begin();
}

void rdr_clear(const float rgba[4], int colour, int depth, const int32_t scissor[4])
{
    if (s_api)
        s_api->clear(rgba, colour, depth, scissor);
}

void rdr_draw(const rdr_state *s, int prim, const rdr_vertex *v, int nv, const uint32_t *index, int n)
{
    if (s_api)
        s_api->draw(s, prim, v, nv, index, n);
}

void rdr_present(void)
{
    if (s_api)
        s_api->present();
    else if (s_opened)
        rdrd_nap();
    if (s_opened && rdrd_lost && s_api)
        recover();
}

void rdr_wait(void)
{
    if (s_api && !rdrd_lost)
        s_api->wait();
}

void rdr_looked(void) {}
int rdr_shown(uint64_t *ago, uint64_t *age) { *ago = *age = 0; return 0; }

int rdr_read(uint8_t *rgba, int w, int h)
{
    return s_api && rgba ? s_api->read(rgba, w, h) : 0;
}
