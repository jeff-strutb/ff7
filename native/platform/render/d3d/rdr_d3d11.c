/* rdr_d3d11.c: the renderer on Direct3D 11, for a machine without Direct3D 12.
 *
 * The same picture as rdr_d3d12.c from the same shaders. Direct3D 11 keeps the order of the
 * commands and the life of what they use by itself, so this file is only state and buffers:
 * vertices and indices go round two dynamic buffers that grow, each part written once before the
 * driver is asked for fresh memory. Draws one after another with the same state become one. */
#define WIN32_LEAN_AND_MEAN
#define COBJMACROS
#define CINTERFACE
#include <windows.h>
#include <initguid.h>
#include <d3d11.h>
#include <dxgi1_5.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rdr_d3d.h"

#define NB        2                              /* the swapchain's buffers */
#define LATENCY   1                              /* frames waiting for the display, at most */
#define FMT       DXGI_FORMAT_R8G8B8A8_UNORM

#define REL(p) do { if (p) { IUnknown_Release((IUnknown *)(p)); (p) = NULL; } } while (0)
#define RES(p) ((ID3D11Resource *)(p))

typedef struct dtex { ID3D11Texture2D *tex; ID3D11ShaderResourceView *srv; int w, h; } dtex;

/* a dynamic buffer filled from the start to the end, then renamed by the driver */
typedef struct ring { ID3D11Buffer *b; UINT cap, pos, bind; } ring;

/* all that a draw needs bound: draws equal in this are one draw */
typedef struct key {
    ID3D11ShaderResourceView *srv;
    int32_t    indexed, prim;
    int32_t    blend, cull, test, write, wire, smp;
    int32_t    sc[4];
    rdrd_const k;
} key;

static ID3D11Device        *s_dev;
static ID3D11DeviceContext *s_ctx;
static D3D_FEATURE_LEVEL    s_level;

static IDXGISwapChain      *s_swap;
static ID3D11Texture2D     *s_bb;
static UINT                 s_swap_flags;
static int                  s_swap_w, s_swap_h, s_vsync, s_tearing, s_flip;
static void                *s_hwnd;

static int s_w, s_h;                             /* the target: the window's pixels */
static ID3D11Texture2D        *s_col, *s_dep, *s_read;
static ID3D11RenderTargetView *s_rtv;
static ID3D11DepthStencilView *s_dsv;
static int s_frame;                              /* between begin and present */
static int s_have;                               /* the target holds the frame last presented */
static int s_keep, s_kept;                       /* pictures are read: each frame also kept in s_read */

static ID3D11VertexShader *s_vs;
static ID3D11PixelShader  *s_ps;
static ID3D11InputLayout  *s_layout;
static ID3D11Buffer       *s_cb;
static ID3D11RasterizerState   *s_rast[3][2];
static ID3D11DepthStencilState *s_depth[2][2];
static ID3D11BlendState        *s_blend[RDRD_BLENDS];
static ID3D11SamplerState      *s_smp[4];

static dtex    *s_tex;                           /* 0: white, for draws without a texture */
static uint32_t s_ntex;

static ring s_vtx = { NULL, 0, 0, D3D11_BIND_VERTEX_BUFFER }, s_idx = { NULL, 0, 0, D3D11_BIND_INDEX_BUFFER };
static key  s_batch, s_bound;                    /* the draw being gathered; what the device has */
static UINT s_first, s_count;                    /* its vertices or indices */

static int check(void)
{
    HRESULT hr = ID3D11Device_GetDeviceRemovedReason(s_dev);
    if (FAILED(hr))
        rdrd_lose("Direct3D 11", hr);
    return !rdrd_lost;
}

/* ---- the draws ----------------------------------------------------------------------------- */
static void bound_forget(void)
{
    memset(&s_bound, 0xFF, sizeof s_bound);
    s_bound.srv = NULL;
}

/* the gathered draw to the device, setting only what is not set already */
static void batch_flush(void)
{
    const key *b = &s_batch;
    UINT n = s_count;
    s_count = 0;
    if (!n)
        return;
    if (s_bound.prim != b->prim)
        ID3D11DeviceContext_IASetPrimitiveTopology(s_ctx,
            b->prim == RDR_TRIANGLES ? D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST :
            b->prim == RDR_LINES ? D3D11_PRIMITIVE_TOPOLOGY_LINELIST : D3D11_PRIMITIVE_TOPOLOGY_POINTLIST);
    if (s_bound.blend != b->blend) {
        float f[4];
        f[0] = f[1] = f[2] = f[3] = rdrd_factor(b->blend);
        ID3D11DeviceContext_OMSetBlendState(s_ctx, s_blend[b->blend], f, 0xFFFFFFFFu);
    }
    if (s_bound.test != b->test || s_bound.write != b->write)
        ID3D11DeviceContext_OMSetDepthStencilState(s_ctx, s_depth[b->test][b->write], 0);
    if (s_bound.cull != b->cull || s_bound.wire != b->wire)
        ID3D11DeviceContext_RSSetState(s_ctx, s_rast[b->cull][b->wire]);
    if (s_bound.smp != b->smp)
        ID3D11DeviceContext_PSSetSamplers(s_ctx, 0, 1, &s_smp[b->smp]);
    if (s_bound.srv != b->srv)
        ID3D11DeviceContext_PSSetShaderResources(s_ctx, 0, 1, (ID3D11ShaderResourceView *const *)&b->srv);
    if (memcmp(s_bound.sc, b->sc, sizeof b->sc)) {
        D3D11_RECT r;
        r.left = b->sc[0];
        r.top = b->sc[1];
        r.right = b->sc[2];
        r.bottom = b->sc[3];
        ID3D11DeviceContext_RSSetScissorRects(s_ctx, 1, &r);
    }
    if (memcmp(&s_bound.k, &b->k, sizeof b->k)) {
        D3D11_MAPPED_SUBRESOURCE m;
        if (FAILED(ID3D11DeviceContext_Map(s_ctx, RES(s_cb), 0, D3D11_MAP_WRITE_DISCARD, 0, &m))) {
            check();
            return;
        }
        memcpy(m.pData, &b->k, sizeof b->k);
        ID3D11DeviceContext_Unmap(s_ctx, RES(s_cb), 0);
    }
    s_bound = *b;
    if (b->indexed)
        ID3D11DeviceContext_DrawIndexed(s_ctx, n, s_first, 0);
    else
        ID3D11DeviceContext_Draw(s_ctx, n, s_first);
}

static void ring_bind(ring *r)
{
    if (r->bind == D3D11_BIND_VERTEX_BUFFER) {
        UINT stride = sizeof(rdr_vertex), off = 0;
        ID3D11DeviceContext_IASetVertexBuffers(s_ctx, 0, 1, &r->b, &stride, &off);
    } else {
        ID3D11DeviceContext_IASetIndexBuffer(s_ctx, r->b, DXGI_FORMAT_R32_UINT, 0);
    }
}

/* n bytes of a ring to write, unmapped with ring_done; *at is their offset */
static void *ring_take(ring *r, size_t n, UINT *at)
{
    D3D11_MAPPED_SUBRESOURCE m;
    if (n > 0x40000000u)
        return NULL;
    if (n > r->cap || !r->b) {
        D3D11_BUFFER_DESC d;
        UINT cap = r->cap ? r->cap : r->bind == D3D11_BIND_VERTEX_BUFFER ? 4u << 20 : 1u << 20;
        while (cap < n)
            cap *= 2;
        batch_flush();
        REL(r->b);
        r->cap = r->pos = 0;
        memset(&d, 0, sizeof d);
        d.ByteWidth = cap;
        d.Usage = D3D11_USAGE_DYNAMIC;
        d.BindFlags = r->bind;
        d.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        if (FAILED(ID3D11Device_CreateBuffer(s_dev, &d, NULL, &r->b))) {
            r->b = NULL;
            check();
            return NULL;
        }
        r->cap = cap;
        ring_bind(r);
    }
    if (r->pos + n > r->cap) {
        batch_flush();
        r->pos = 0;
    }
    if (FAILED(ID3D11DeviceContext_Map(s_ctx, RES(r->b), 0,
                                       r->pos ? D3D11_MAP_WRITE_NO_OVERWRITE : D3D11_MAP_WRITE_DISCARD, 0, &m))) {
        check();
        return NULL;
    }
    *at = r->pos;
    r->pos += (UINT)n;
    return (uint8_t *)m.pData + *at;
}

static void ring_done(ring *r)
{
    ID3D11DeviceContext_Unmap(s_ctx, RES(r->b), 0);
}

/* a draw under k, joined to the one before when it can be */
static void put(key *k, const rdr_vertex *v, int nv, const uint32_t *index, int n)
{
    UINT voff, ioff, first;
    void *m;
    int i;
    k->indexed = index != NULL;
    if (!(m = ring_take(&s_vtx, (size_t)nv * sizeof *v, &voff)))
        return;
    memcpy(m, v, (size_t)nv * sizeof *v);
    ring_done(&s_vtx);
    first = voff / (UINT)sizeof *v;
    if (index) {
        /* indices count from the buffer's start, so that draws can be joined */
        uint32_t *im = (uint32_t *)ring_take(&s_idx, (size_t)n * 4, &ioff);
        if (!im)
            return;
        for (i = 0; i < n; i++)
            im[i] = index[i] + first;
        ring_done(&s_idx);
        first = ioff / 4;
    }
    if (s_count && first == s_first + s_count && !memcmp(k, &s_batch, sizeof *k)) {
        s_count += (UINT)n;
        return;
    }
    batch_flush();
    s_batch = *k;
    s_first = first;
    s_count = (UINT)n;
}

/* ---- textures ------------------------------------------------------------------------------ */
static int tex_make(dtex *t, const uint8_t *rgba, int w, int h)
{
    D3D11_TEXTURE2D_DESC d;
    D3D11_SUBRESOURCE_DATA sd;
    HRESULT hr;
    memset(t, 0, sizeof *t);
    memset(&d, 0, sizeof d);
    d.Width = (UINT)w;
    d.Height = (UINT)h;
    d.MipLevels = 1;
    d.ArraySize = 1;
    d.Format = FMT;
    d.SampleDesc.Count = 1;
    d.Usage = D3D11_USAGE_DEFAULT;
    d.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    memset(&sd, 0, sizeof sd);
    sd.pSysMem = rgba;
    sd.SysMemPitch = (UINT)w * 4;
    hr = ID3D11Device_CreateTexture2D(s_dev, &d, rgba ? &sd : NULL, &t->tex);
    if (SUCCEEDED(hr))
        hr = ID3D11Device_CreateShaderResourceView(s_dev, RES(t->tex), NULL, &t->srv);
    if (FAILED(hr)) {
        fprintf(stderr, "rdr: a texture of %dx%d failed (0x%08lx)\n", w, h, (unsigned long)hr);
        REL(t->tex);
        t->srv = NULL;
        check();
        return 0;
    }
    t->w = w;
    t->h = h;
    return 1;
}

static void tex_drop(dtex *t)
{
    if (s_bound.srv == t->srv)                   /* a new view could be given the same address */
        s_bound.srv = NULL;
    REL(t->srv);
    REL(t->tex);
    memset(t, 0, sizeof *t);
}

/* the table's entry for id, or for a free id when it is 0; NULL: no room */
static dtex *tex_slot(uint32_t *id)
{
    uint32_t i = *id;
    if (!i)
        for (i = 1; i < s_ntex && s_tex[i].tex; i++)
            ;
    if (i >= RDRD_ID_MAX)
        return NULL;
    if (i >= s_ntex) {
        uint32_t n = s_ntex ? s_ntex : 256;
        dtex *t;
        while (n <= i)
            n *= 2;
        if (!(t = (dtex *)realloc(s_tex, n * sizeof *t)))
            return NULL;
        memset(t + s_ntex, 0, (n - s_ntex) * sizeof *t);
        s_tex = t;
        s_ntex = n;
    }
    *id = i;
    return &s_tex[i];
}

static void tex_upload(dtex *t, const uint8_t *px, int x, int y, int w, int h, int stride)
{
    D3D11_BOX b;
    b.left = (UINT)x;
    b.top = (UINT)y;
    b.front = 0;
    b.right = (UINT)(x + w);
    b.bottom = (UINT)(y + h);
    b.back = 1;
    ID3D11DeviceContext_UpdateSubresource(s_ctx, RES(t->tex), 0, &b, px, (UINT)stride, 0);
}

static uint32_t d11_texture(uint32_t id, const uint8_t *rgba, int w, int h)
{
    dtex *t, fresh;
    if (!s_dev || rdrd_lost || w <= 0 || h <= 0)
        return 0;
    batch_flush();
    if (!(t = tex_slot(&id)))
        return 0;
    if (t->tex && t->w == w && t->h == h) {
        tex_upload(t, rgba, 0, 0, w, h, w * 4);
        return id;
    }
    if (!tex_make(&fresh, rgba, w, h))
        return 0;
    tex_drop(t);
    *t = fresh;
    return id;
}

static void d11_texture_part(uint32_t id, const uint8_t *rgba, int x, int y, int w, int h, int stride)
{
    if (!s_dev || rdrd_lost || !id || id >= s_ntex || !s_tex[id].tex)
        return;
    if (!rdrd_part(&rgba, &x, &y, &w, &h, stride, s_tex[id].w, s_tex[id].h))
        return;
    batch_flush();
    if (stride >= w * 4) {
        tex_upload(&s_tex[id], rgba, x, y, w, h, stride);
    } else {                                     /* rows upside down or overlapping: one at a time */
        int j;
        for (j = 0; j < h; j++)
            tex_upload(&s_tex[id], rgba + (ptrdiff_t)j * stride, x, y + j, w, 1, w * 4);
    }
}

static void d11_texture_free(uint32_t id)
{
    if (!s_dev || !id || id >= s_ntex)
        return;
    batch_flush();
    tex_drop(&s_tex[id]);
}

/* ---- fixed state --------------------------------------------------------------------------- */
static int blend_make(int blend)
{
    D3D11_BLEND_DESC d;
    D3D11_RENDER_TARGET_BLEND_DESC *b = &d.RenderTarget[0];
    memset(&d, 0, sizeof d);
    b->RenderTargetWriteMask = blend == RDRD_BLEND_NOCOLOUR ? 0 :
        D3D11_COLOR_WRITE_ENABLE_RED | D3D11_COLOR_WRITE_ENABLE_GREEN | D3D11_COLOR_WRITE_ENABLE_BLUE;
    b->BlendEnable = blend != RDR_BLEND_NONE && blend != RDRD_BLEND_NOCOLOUR;
    b->SrcBlend = D3D11_BLEND_ONE;
    b->DestBlend = D3D11_BLEND_ZERO;
    b->BlendOp = D3D11_BLEND_OP_ADD;
    b->SrcBlendAlpha = D3D11_BLEND_ZERO;
    b->DestBlendAlpha = D3D11_BLEND_ONE;
    b->BlendOpAlpha = D3D11_BLEND_OP_ADD;
    switch (blend) {
    case RDR_BLEND_AVERAGE:                      /* the factor is 0.5 (rdrd_factor) */
        b->SrcBlend = D3D11_BLEND_BLEND_FACTOR;
        b->DestBlend = D3D11_BLEND_BLEND_FACTOR;
        break;
    case RDR_BLEND_ADD:
        b->DestBlend = D3D11_BLEND_ONE;
        break;
    case RDR_BLEND_SUBTRACT:                     /* target - source */
        b->DestBlend = D3D11_BLEND_ONE;
        b->BlendOp = D3D11_BLEND_OP_REV_SUBTRACT;
        break;
    case RDR_BLEND_QUARTER:                      /* the factor is 0.25 */
        b->SrcBlend = D3D11_BLEND_BLEND_FACTOR;
        b->DestBlend = D3D11_BLEND_ONE;
        break;
    case RDR_BLEND_ALPHA:
        b->SrcBlend = D3D11_BLEND_SRC_ALPHA;
        b->DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
        break;
    default:
        break;
    }
    return SUCCEEDED(ID3D11Device_CreateBlendState(s_dev, &d, &s_blend[blend]));
}

static int state_make(void)
{
    static const D3D11_INPUT_ELEMENT_DESC el[4] = {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, offsetof(rdr_vertex, x), D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, offsetof(rdr_vertex, u), D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, offsetof(rdr_vertex, rgba), D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "FOG", 0, DXGI_FORMAT_R32_FLOAT, 0, offsetof(rdr_vertex, fog), D3D11_INPUT_PER_VERTEX_DATA, 0 },
    };
    D3D11_BUFFER_DESC bd;
    int sm5 = s_level >= D3D_FEATURE_LEVEL_11_0, ok, i, j;
    size_t n = 0;
    void *code = rdrd_compile("vs_main", sm5 ? "vs_5_0" : "vs_4_0", &n);
    if (!code)
        return 0;
    ok = SUCCEEDED(ID3D11Device_CreateVertexShader(s_dev, code, n, NULL, &s_vs)) &&
         SUCCEEDED(ID3D11Device_CreateInputLayout(s_dev, el, 4, code, n, &s_layout));
    free(code);
    if (!ok || !(code = rdrd_compile("ps_main", sm5 ? "ps_5_0" : "ps_4_0", &n)))
        return 0;
    ok = SUCCEEDED(ID3D11Device_CreatePixelShader(s_dev, code, n, NULL, &s_ps));
    free(code);
    if (!ok)
        return 0;
    memset(&bd, 0, sizeof bd);
    bd.ByteWidth = sizeof(rdrd_const);
    bd.Usage = D3D11_USAGE_DYNAMIC;
    bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    if (FAILED(ID3D11Device_CreateBuffer(s_dev, &bd, NULL, &s_cb)))
        return 0;
    for (i = 0; i < RDRD_BLENDS; i++)
        if (!blend_make(i))
            return 0;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 2; j++) {
            D3D11_RASTERIZER_DESC d;
            memset(&d, 0, sizeof d);
            d.FillMode = j ? D3D11_FILL_WIREFRAME : D3D11_FILL_SOLID;
            d.CullMode = i == RDR_CULL_FRONT ? D3D11_CULL_FRONT : i == RDR_CULL_BACK ? D3D11_CULL_BACK : D3D11_CULL_NONE;
            d.FrontCounterClockwise = FALSE;     /* front: clockwise on the screen */
            d.DepthClipEnable = TRUE;
            d.ScissorEnable = TRUE;
            if (FAILED(ID3D11Device_CreateRasterizerState(s_dev, &d, &s_rast[i][j])))
                return 0;
        }
    for (i = 0; i < 2; i++)
        for (j = 0; j < 2; j++) {
            D3D11_DEPTH_STENCIL_DESC d;
            memset(&d, 0, sizeof d);
            d.DepthEnable = i || j;              /* depth can be written without being tested */
            d.DepthWriteMask = j ? D3D11_DEPTH_WRITE_MASK_ALL : D3D11_DEPTH_WRITE_MASK_ZERO;
            d.DepthFunc = i ? D3D11_COMPARISON_LESS_EQUAL : D3D11_COMPARISON_ALWAYS;
            if (FAILED(ID3D11Device_CreateDepthStencilState(s_dev, &d, &s_depth[i][j])))
                return 0;
        }
    for (i = 0; i < 4; i++) {                    /* linear * 2 + clamp */
        D3D11_SAMPLER_DESC d;
        memset(&d, 0, sizeof d);
        d.Filter = i & 2 ? D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT : D3D11_FILTER_MIN_MAG_MIP_POINT;
        d.AddressU = d.AddressV = d.AddressW = i & 1 ? D3D11_TEXTURE_ADDRESS_CLAMP : D3D11_TEXTURE_ADDRESS_WRAP;
        d.MaxAnisotropy = 1;
        d.ComparisonFunc = D3D11_COMPARISON_NEVER;
        d.MaxLOD = D3D11_FLOAT32_MAX;
        if (FAILED(ID3D11Device_CreateSamplerState(s_dev, &d, &s_smp[i])))
            return 0;
    }
    ID3D11DeviceContext_IASetInputLayout(s_ctx, s_layout);
    ID3D11DeviceContext_VSSetShader(s_ctx, s_vs, NULL, 0);
    ID3D11DeviceContext_PSSetShader(s_ctx, s_ps, NULL, 0);
    ID3D11DeviceContext_PSSetConstantBuffers(s_ctx, 0, 1, &s_cb);
    bound_forget();
    return 1;
}

/* ---- the target ---------------------------------------------------------------------------- */
static void target_free(void)
{
    if (s_ctx)
        ID3D11DeviceContext_OMSetRenderTargets(s_ctx, 0, NULL, NULL);
    REL(s_rtv);
    REL(s_dsv);
    REL(s_col);
    REL(s_dep);
    REL(s_read);
    s_have = s_kept = 0;
}

static int read_copy(void)
{
    if (!s_read) {
        D3D11_TEXTURE2D_DESC d;
        ID3D11Texture2D_GetDesc(s_col, &d);
        d.Usage = D3D11_USAGE_STAGING;
        d.BindFlags = 0;
        d.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        if (FAILED(ID3D11Device_CreateTexture2D(s_dev, &d, NULL, &s_read))) {
            s_read = NULL;
            check();
            return 0;
        }
    }
    ID3D11DeviceContext_CopyResource(s_ctx, RES(s_read), RES(s_col));
    return s_kept = 1;
}

static int target_make(int w, int h)
{
    static const float black[4] = { 0, 0, 0, 1 };
    D3D11_TEXTURE2D_DESC d;
    D3D11_VIEWPORT v;
    HRESULT hr;
    target_free();
    memset(&d, 0, sizeof d);
    d.Width = (UINT)w;
    d.Height = (UINT)h;
    d.MipLevels = 1;
    d.ArraySize = 1;
    d.Format = FMT;
    d.SampleDesc.Count = 1;
    d.Usage = D3D11_USAGE_DEFAULT;
    d.BindFlags = D3D11_BIND_RENDER_TARGET;
    hr = ID3D11Device_CreateTexture2D(s_dev, &d, NULL, &s_col);
    if (SUCCEEDED(hr))
        hr = ID3D11Device_CreateRenderTargetView(s_dev, RES(s_col), NULL, &s_rtv);
    d.Format = DXGI_FORMAT_D32_FLOAT;
    d.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    if (SUCCEEDED(hr))
        hr = ID3D11Device_CreateTexture2D(s_dev, &d, NULL, &s_dep);
    if (SUCCEEDED(hr))
        hr = ID3D11Device_CreateDepthStencilView(s_dev, RES(s_dep), NULL, &s_dsv);
    if (FAILED(hr)) {
        target_free();
        rdrd_lose("Direct3D 11 target", hr);     /* a new start is the only way on */
        return 0;
    }
    ID3D11DeviceContext_ClearRenderTargetView(s_ctx, s_rtv, black);
    ID3D11DeviceContext_ClearDepthStencilView(s_ctx, s_dsv, D3D11_CLEAR_DEPTH, 1.0f, 0);
    ID3D11DeviceContext_OMSetRenderTargets(s_ctx, 1, &s_rtv, s_dsv);
    v.TopLeftX = v.TopLeftY = 0;
    v.Width = (float)w;
    v.Height = (float)h;
    v.MinDepth = 0;
    v.MaxDepth = 1;
    ID3D11DeviceContext_RSSetViewports(s_ctx, 1, &v);
    s_w = w;
    s_h = h;
    return 1;
}

/* ---- the swapchain ------------------------------------------------------------------------- */
static void swap_free(void)
{
    REL(s_bb);
    REL(s_swap);
}

static int swap_buffer(int w, int h)
{
    if (FAILED(IDXGISwapChain_GetBuffer(s_swap, 0, &IID_ID3D11Texture2D, (void **)&s_bb)))
        return 0;
    s_swap_w = w;
    s_swap_h = h;
    return 1;
}

static int swap_make(int w, int h)
{
    IDXGIDevice1 *xd = NULL;
    IDXGIAdapter *ad = NULL;
    IDXGIFactory *f = NULL;
    IDXGIFactory2 *f2 = NULL;
    HRESULT hr;
    s_flip = 0;
    s_swap_flags = 0;
    hr = ID3D11Device_QueryInterface(s_dev, &IID_IDXGIDevice1, (void **)&xd);
    if (SUCCEEDED(hr)) {
        IDXGIDevice1_SetMaximumFrameLatency(xd, LATENCY);
        hr = IDXGIDevice1_GetAdapter(xd, &ad);
    }
    if (SUCCEEDED(hr))
        hr = IDXGIAdapter_GetParent(ad, &IID_IDXGIFactory, (void **)&f);
    if (FAILED(hr))
        goto out;
    s_tearing = rdrd_tearing(f);
    if (SUCCEEDED(IDXGIFactory_QueryInterface(f, &IID_IDXGIFactory2, (void **)&f2))) {
        static const DXGI_SWAP_EFFECT flip[2] = { DXGI_SWAP_EFFECT_FLIP_DISCARD, DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL };
        int i;
        for (i = 0; i < 2 && !s_swap; i++) {     /* the second: Windows 8 */
            DXGI_SWAP_CHAIN_DESC1 d;
            IDXGISwapChain1 *sc = NULL;
            memset(&d, 0, sizeof d);
            d.Width = (UINT)w;
            d.Height = (UINT)h;
            d.Format = FMT;
            d.SampleDesc.Count = 1;
            d.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
            d.BufferCount = NB;
            d.SwapEffect = flip[i];
            d.AlphaMode = DXGI_ALPHA_MODE_IGNORE;
            d.Flags = s_tearing ? DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING : 0;
            hr = IDXGIFactory2_CreateSwapChainForHwnd(f2, (IUnknown *)s_dev, (HWND)s_hwnd, &d, NULL, NULL, &sc);
            if (SUCCEEDED(hr)) {
                s_swap = (IDXGISwapChain *)sc;
                s_flip = 1;
                s_swap_flags = d.Flags;
            }
        }
    }
    if (!s_swap) {                               /* Windows 7: copied to the window, not flipped */
        DXGI_SWAP_CHAIN_DESC d;
        memset(&d, 0, sizeof d);
        d.BufferDesc.Width = (UINT)w;
        d.BufferDesc.Height = (UINT)h;
        d.BufferDesc.Format = FMT;
        d.SampleDesc.Count = 1;
        d.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        d.BufferCount = 1;
        d.OutputWindow = (HWND)s_hwnd;
        d.Windowed = TRUE;
        d.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
        hr = IDXGIFactory_CreateSwapChain(f, (IUnknown *)s_dev, &d, &s_swap);
        s_tearing = 0;
    }
    if (SUCCEEDED(hr)) {
        /* full screen is the host's: a window without a frame over the monitor */
        IDXGIFactory_MakeWindowAssociation(f, (HWND)s_hwnd, DXGI_MWA_NO_ALT_ENTER | DXGI_MWA_NO_WINDOW_CHANGES);
        if (!swap_buffer(w, h))
            hr = E_FAIL;
    }
out:
    REL(f2);
    REL(f);
    REL(ad);
    REL(xd);
    if (FAILED(hr)) {
        fprintf(stderr, "rdr: no Direct3D 11 swapchain (0x%08lx)\n", (unsigned long)hr);
        swap_free();
        return 0;
    }
    return 1;
}

/* the swapchain and the target at the window's size, between two frames */
static void follow(void)
{
    int w, h;
    if (s_frame || !s_hwnd || rdrd_lost)
        return;
    rdrd_client(s_hwnd, &w, &h);
    if (!w || !h)                                /* minimised: as it was */
        return;
    if (s_swap && (w != s_swap_w || h != s_swap_h)) {
        HRESULT hr;
        batch_flush();
        REL(s_bb);
        hr = IDXGISwapChain_ResizeBuffers(s_swap, 0, (UINT)w, (UINT)h, DXGI_FORMAT_UNKNOWN, s_swap_flags);
        if (FAILED(hr) || !swap_buffer(w, h)) {
            fprintf(stderr, "rdr: the swapchain's resize to %dx%d failed (0x%08lx)\n", w, h, (unsigned long)hr);
            swap_free();
            ID3D11DeviceContext_Flush(s_ctx);    /* gone now: a window takes one flip swapchain */
            if (!check())
                return;
        }
    }
    if (!s_swap && !swap_make(w, h)) {
        rdrd_lose("Direct3D 11 swapchain", 0);
        return;
    }
    if (w != s_w || h != s_h) {
        batch_flush();
        target_make(w, h);
    }
}

/* ---- start and end ------------------------------------------------------------------------- */
static int device_make(void)
{
    static const D3D_FEATURE_LEVEL levels[3] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0 };
    static const D3D_DRIVER_TYPE types[2] = { D3D_DRIVER_TYPE_HARDWARE, D3D_DRIVER_TYPE_WARP };
    static PFN_D3D11_CREATE_DEVICE create;
    IDXGIDevice *xd = NULL;
    IDXGIAdapter *ad = NULL;
    DXGI_ADAPTER_DESC desc;
    HRESULT hr = E_FAIL;
    int i;
    if (!create) {
        HMODULE dll = LoadLibraryA("d3d11.dll");
        if (dll)
            create = (PFN_D3D11_CREATE_DEVICE)(void *)GetProcAddress(dll, "D3D11CreateDevice");
        if (!create)
            return 0;
    }
    for (i = 0; i < 4 && FAILED(hr); i++) {      /* the card, then the processor; each with the debug layer first when asked */
        UINT flags = i & 1 ? 0 : D3D11_CREATE_DEVICE_DEBUG;
        if (flags && !rdrd_debug())
            continue;
        hr = create(NULL, types[i / 2], NULL, flags, levels, 3, D3D11_SDK_VERSION, &s_dev, &s_level, &s_ctx);
    }
    if (FAILED(hr)) {
        fprintf(stderr, "rdr: no Direct3D 11 device (0x%08lx)\n", (unsigned long)hr);
        s_dev = NULL;
        s_ctx = NULL;
        return 0;
    }
    memset(&desc, 0, sizeof desc);
    if (SUCCEEDED(ID3D11Device_QueryInterface(s_dev, &IID_IDXGIDevice, (void **)&xd)) &&
        SUCCEEDED(IDXGIDevice_GetAdapter(xd, &ad)))
        IDXGIAdapter_GetDesc(ad, &desc);
    REL(ad);
    REL(xd);
    fprintf(stderr, "rdr: Direct3D 11 (level %d.%d) on %ls\n", (int)s_level >> 12, ((int)s_level >> 8) & 15, desc.Description);
    return 1;
}

static void d11_close(void)
{
    uint32_t t;
    int i, j;
    if (!s_dev)
        return;
    s_count = 0;
    if (s_ctx)
        ID3D11DeviceContext_ClearState(s_ctx);
    target_free();
    swap_free();
    for (t = 0; t < s_ntex; t++) {
        REL(s_tex[t].srv);
        REL(s_tex[t].tex);
    }
    free(s_tex);
    s_tex = NULL;
    s_ntex = 0;
    REL(s_vtx.b);
    REL(s_idx.b);
    s_vtx.cap = s_vtx.pos = s_idx.cap = s_idx.pos = 0;
    REL(s_vs);
    REL(s_ps);
    REL(s_layout);
    REL(s_cb);
    for (i = 0; i < 3; i++)
        for (j = 0; j < 2; j++)
            REL(s_rast[i][j]);
    for (i = 0; i < 2; i++)
        for (j = 0; j < 2; j++)
            REL(s_depth[i][j]);
    for (i = 0; i < RDRD_BLENDS; i++)
        REL(s_blend[i]);
    for (i = 0; i < 4; i++)
        REL(s_smp[i]);
    if (s_ctx)
        ID3D11DeviceContext_Flush(s_ctx);        /* what was let go of really goes: the window is free again */
    REL(s_ctx);
    REL(s_dev);
    s_frame = s_have = s_keep = 0;
}

static int d11_open(void *window, int w, int h, int vsync)
{
    static const uint8_t white[4] = { 255, 255, 255, 255 };
    uint32_t last = 1;
    int cw, ch;
    d11_close();
    s_hwnd = window;
    s_vsync = vsync;
    rdrd_client(window, &cw, &ch);
    if (cw && ch) {
        w = cw;
        h = ch;
    }
    if (w <= 0 || h <= 0)
        w = h = 1;
    if (device_make() && state_make() && target_make(w, h) && (!window || swap_make(w, h)) &&
        tex_slot(&last) && tex_make(&s_tex[0], white, 1, 1))
        return 1;
    d11_close();
    return 0;
}

/* ---- the frame ----------------------------------------------------------------------------- */
static void d11_target(int *w, int *h)
{
    follow();
    *w = s_w;
    *h = s_h;
}

static void d11_begin(void)
{
    if (!s_dev)
        return;
    follow();
    s_frame = 1;
}

static void d11_clear(const float rgba[4], int colour, int depth, const int32_t scissor[4])
{
    key k;
    rdr_vertex q[6];
    int i, j;
    if (!s_dev || !s_rtv || rdrd_lost || (!colour && !depth))
        return;
    memset(&k, 0, sizeof k);
    if (scissor && !rdrd_scissor(scissor[0], scissor[1], scissor[2], scissor[3], s_w, s_h, k.sc))
        return;
    if (colour)
        s_have = 0;
    if (!scissor || (k.sc[2] - k.sc[0] == s_w && k.sc[3] - k.sc[1] == s_h)) {
        float c[4];
        memcpy(c, rgba, sizeof c);
        c[3] = 1.0f;                             /* the target stays opaque */
        batch_flush();
        if (colour)
            ID3D11DeviceContext_ClearRenderTargetView(s_ctx, s_rtv, c);
        if (depth)
            ID3D11DeviceContext_ClearDepthStencilView(s_ctx, s_dsv, D3D11_CLEAR_DEPTH, 1.0f, 0);
        return;
    }
    /* Direct3D 11 clears whole targets only: a part is a rectangle at the far end, drawn */
    k.srv = s_tex[0].srv;
    k.prim = RDR_TRIANGLES;
    k.blend = colour ? RDR_BLEND_NONE : RDRD_BLEND_NOCOLOUR;
    k.write = depth != 0;
    k.k.alpha_ref = -1.0f;
    memset(q, 0, sizeof q);
    for (i = 0; i < 6; i++) {
        q[i].x = i == 1 || i == 3 || i == 4 ? 1.0f : -1.0f;
        q[i].y = i == 2 || i == 4 || i == 5 ? -1.0f : 1.0f;
        q[i].z = q[i].w = q[i].fog = 1.0f;
        for (j = 0; j < 3 && colour; j++) {
            float c = rgba[j] < 0 ? 0 : rgba[j] > 1 ? 1 : rgba[j];
            q[i].rgba[j] = (uint8_t)(c * 255.0f + 0.5f);
        }
        q[i].rgba[3] = 255;
    }
    put(&k, q, 6, NULL, 6);
}

static void d11_draw(const rdr_state *s, int prim, const rdr_vertex *v, int nv, const uint32_t *index, int n)
{
    key k;
    if (!s_dev || !s_rtv || rdrd_lost || !v || (unsigned)prim > RDR_POINTS || (n = rdrd_whole(prim, n)) <= 0)
        return;
    if (!index)
        nv = n;
    if (nv <= 0)
        return;
    memset(&k, 0, sizeof k);                     /* the padding too: keys are compared as bytes */
    if (!rdrd_scissor(s->sx0, s->sy0, s->sx1, s->sy1, s_w, s_h, k.sc))
        return;
    k.srv = s_tex[s->texture < s_ntex && s_tex[s->texture].srv ? s->texture : 0].srv;
    k.prim = prim;
    k.blend = s->blend <= RDR_BLEND_ALPHA ? s->blend : RDR_BLEND_NONE;
    k.cull = s->cull <= RDR_CULL_BACK ? s->cull : RDR_CULL_NONE;
    k.test = s->depth_test != 0;
    k.write = s->depth_write != 0;
    k.wire = s->wireframe != 0;
    k.smp = (s->linear != 0) * 2 + (s->clamp != 0);
    rdrd_consts(s, &k.k);
    s_have = 0;
    put(&k, v, nv, index, n);
}

static uint32_t d11_grab(uint32_t id)
{
    dtex *t, fresh;
    if (!s_dev || !s_col || rdrd_lost)
        return 0;
    batch_flush();
    if (!(t = tex_slot(&id)))
        return 0;
    if (!t->tex || t->w != s_w || t->h != s_h) {
        if (!tex_make(&fresh, NULL, s_w, s_h))
            return 0;
        tex_drop(t);
        *t = fresh;
    }
    ID3D11DeviceContext_CopyResource(s_ctx, RES(t->tex), RES(s_col));
    return id;
}

/* (its present waits, once the frame is on its way) */
static void d11_wait(void) {}

static void d11_present(void)
{
    int w, h, show;
    HRESULT hr = S_OK;
    if (!s_dev)
        return;
    batch_flush();
    rdrd_client(s_hwnd, &w, &h);
    show = !rdrd_lost && s_col && s_bb && w && h && s_swap_w == s_w && s_swap_h == s_h;
    s_frame = 0;
    if (s_keep && !rdrd_lost && s_col)
        read_copy();
    if (show) {
        ID3D11DeviceContext_CopyResource(s_ctx, RES(s_bb), RES(s_col));
        hr = IDXGISwapChain_Present(s_swap, s_vsync ? 1 : 0, !s_vsync && s_tearing ? DXGI_PRESENT_ALLOW_TEARING : 0);
        if (FAILED(hr))
            rdrd_lose("Direct3D 11 present", hr);
        if (s_flip)                              /* a flip can take the bindings of the output away */
            ID3D11DeviceContext_OMSetRenderTargets(s_ctx, 1, &s_rtv, s_dsv);
    } else {
        ID3D11DeviceContext_Flush(s_ctx);
    }
    check();
    s_have = !rdrd_lost && s_col;
    if (s_hwnd && s_vsync && (!show || hr == DXGI_STATUS_OCCLUDED))
        rdrd_nap();
}

/* The first read of all wants the target untouched since the present. From then on every frame is
 * kept, and one can be read while the next is drawn. */
static int d11_read(uint8_t *rgba, int w, int h)
{
    D3D11_MAPPED_SUBRESOURCE m;
    int j;
    if (!s_dev || rdrd_lost || w != s_w || h != s_h)
        return 0;
    s_keep = 1;
    if (!s_kept && (!s_have || !read_copy()))
        return 0;
    if (FAILED(ID3D11DeviceContext_Map(s_ctx, RES(s_read), 0, D3D11_MAP_READ, 0, &m))) {
        check();
        return 0;
    }
    for (j = 0; j < h; j++)
        memcpy(rgba + (size_t)j * (size_t)w * 4, (const uint8_t *)m.pData + (size_t)j * m.RowPitch, (size_t)w * 4);
    ID3D11DeviceContext_Unmap(s_ctx, RES(s_read), 0);
    return 1;
}

const rdr_backend rdr_d3d11_backend = {
    "Direct3D 11",
    d11_open, d11_close, d11_target,
    d11_texture, d11_texture_part, d11_texture_free,
    d11_begin, d11_clear, d11_draw, d11_grab, d11_present, d11_wait, d11_read,
};
