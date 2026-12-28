/* rdr_d3d12.c: the renderer on Direct3D 12, what Windows uses where the machine has it.
 *
 * Everything goes onto one command list in the order the game asks for it: draws, clears, a
 * texture's new pixels, a copy of the picture so far. So a texture changed in the middle of a
 * frame is the old one for the draws before and the new one for those after, with no other care.
 *
 * Two lists are in flight. Each has its own command allocator and its own upload memory for
 * vertices, indices and pixels, which grow as needed and are used again once the fence says that
 * the GPU is past that list. A texture or a descriptor let go of waits for the same fence.
 * A list can be sent before the frame ends (much loaded at once, the GPU to be waited for): the
 * target keeps its picture and depth, and the next list sets its state anew.
 *
 * Draws one after another with the same state become one. */
#define WIN32_LEAN_AND_MEAN
#define COBJMACROS
#define CINTERFACE
#include <windows.h>
#include <initguid.h>
#include <d3d12.h>
#include <d3d12sdklayers.h>
#include <dxgi1_5.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rdr_d3d.h"

#define NF        2                              /* command lists in flight */
#define NB        3                              /* the swapchain's buffers */
#define LATENCY   1                              /* frames waiting for the display, at most */
#define PX_SPLIT  ((size_t)128 << 20)            /* pixels uploaded before a list is sent early */
#define IDLE_MAX  600                            /* lists after which unused upload memory goes */
#define FMT       DXGI_FORMAT_R8G8B8A8_UNORM

#define REL(p) do { if (p) { IUnknown_Release((IUnknown *)(p)); (p) = NULL; } } while (0)

/* upload memory: a list of buffers that stay mapped */
typedef struct chunk {
    ID3D12Resource *res;
    uint8_t *map;
    D3D12_GPU_VIRTUAL_ADDRESS va;
    size_t cap, used;
    int idle;
} chunk;
typedef struct arena { chunk **ch; int n, cap, cur; size_t total, piece; } arena;
enum { A_VTX, A_IDX, A_PX, A_COUNT };

typedef struct slot {
    ID3D12CommandAllocator *alloc;
    arena  a[A_COUNT];
    UINT64 fence;                                /* signalled when the GPU is done with the list */
} slot;

typedef struct dtex { ID3D12Resource *res; int desc, w, h; D3D12_RESOURCE_STATES state; } dtex;
typedef struct dead { IUnknown *p; int desc; UINT64 fence; } dead;

/* all that a draw needs bound: draws equal in this are one draw */
typedef struct key {
    ID3D12PipelineState *pso;
    chunk     *vtx, *idx;                        /* idx NULL: not indexed */
    int32_t    desc, smp, prim;
    float      factor;
    int32_t    sc[4];
    rdrd_const k;
} key;

static PFN_D3D12_SERIALIZE_ROOT_SIGNATURE s_serialize;

static ID3D12Device       *s_dev;
static ID3D12CommandQueue *s_queue;
static ID3D12GraphicsCommandList *s_cl;
static ID3D12Fence        *s_fence;
static HANDLE              s_event;
static UINT64              s_fence_val;          /* the last value signalled */
static slot                s_slots[NF];
static int                 s_slot, s_list;       /* the list being made; whether it is open */

static IDXGIFactory4      *s_factory;
static IDXGISwapChain3    *s_swap;
static ID3D12Resource     *s_bb[NB];
static HANDLE              s_wait;               /* the display is ready for another frame */
static UINT                s_swap_flags;
static int                 s_swap_w, s_swap_h, s_vsync, s_tearing;
static void               *s_hwnd;

static ID3D12DescriptorHeap *s_srv_heap, *s_smp_heap, *s_rtv_heap, *s_dsv_heap;
static D3D12_CPU_DESCRIPTOR_HANDLE s_srv_cpu, s_rtv, s_dsv;
static D3D12_GPU_DESCRIPTOR_HANDLE s_srv_gpu, s_smp_gpu;
static UINT s_srv_inc, s_smp_inc;
static int *s_free, s_nfree, s_ndesc;            /* the free descriptors, and how many there are */

static ID3D12RootSignature *s_root;
static ID3D12PipelineState *s_pso[RDRD_BLENDS][3][2][2][2][3];
static void  *s_vs, *s_ps;
static size_t s_vs_n, s_ps_n;

static int s_w, s_h;                             /* the target: the window's pixels */
static ID3D12Resource *s_col, *s_dep, *s_read;
static UINT64 s_read_size;
static int s_fresh;                              /* the target is new: cleared before it is drawn */
static int s_frame;                              /* between begin and present */
static int s_have;                               /* the target holds the frame last presented */
static int s_touched;                            /* the open list changes its colour */
static ID3D12CommandAllocator *s_read_alloc;     /* d12_read's own list, sent before the open one */
static ID3D12GraphicsCommandList *s_read_cl;
static ID3D12Fence *s_read_fence;                /* its own: s_fence's next value is the open list's */
static UINT64 s_read_val;

static dtex    *s_tex;                           /* 0: white, for draws without a texture */
static uint32_t s_ntex;

static dead *s_dead;
static int   s_ndead, s_capdead;

static key  s_batch, s_bound;                    /* the draw being gathered; what the list has */
static UINT s_first, s_count;                    /* its vertices or indices */

static void batch_flush(void);

/* ---- the fence ----------------------------------------------------------------------------- */
static int check(void)
{
    HRESULT hr = ID3D12Device_GetDeviceRemovedReason(s_dev);
    if (FAILED(hr))
        rdrd_lose("Direct3D 12", hr);
    return !rdrd_lost;
}

static void wait_on(ID3D12Fence *f, UINT64 v)
{
    while (v && ID3D12Fence_GetCompletedValue(f) < v) {
        if (FAILED(ID3D12Fence_SetEventOnCompletion(f, v, s_event)))
            break;
        if (WaitForSingleObject(s_event, 1000) == WAIT_TIMEOUT && !check())
            break;
    }
}

static void wait_value(UINT64 v)
{
    wait_on(s_fence, v);
}

static void reap(int all)
{
    UINT64 done = all ? ~(UINT64)0 : ID3D12Fence_GetCompletedValue(s_fence);
    int i, n = 0;
    for (i = 0; i < s_ndead; i++) {
        if (s_dead[i].fence <= done) {
            if (s_dead[i].p)
                IUnknown_Release(s_dead[i].p);
            if (s_dead[i].desc > 0)
                s_free[s_nfree++] = s_dead[i].desc;
        } else {
            s_dead[n++] = s_dead[i];
        }
    }
    s_ndead = n;
}

/* the list sent to the GPU, and the next one's turn */
static void submit(void)
{
    slot *s = &s_slots[s_slot];
    HRESULT hr;
    if (!s_list)
        return;
    batch_flush();
    s_list = 0;
    if (s_touched)
        s_have = 0;
    s_touched = 0;
    hr = ID3D12GraphicsCommandList_Close(s_cl);
    if (SUCCEEDED(hr))
        ID3D12CommandQueue_ExecuteCommandLists(s_queue, 1, (ID3D12CommandList **)&s_cl);
    else
        rdrd_lose("Direct3D 12 command list", hr);   /* the state of its textures is now unknown */
    if (SUCCEEDED(ID3D12CommandQueue_Signal(s_queue, s_fence, s_fence_val + 1)))
        s->fence = ++s_fence_val;
    s_slot = (s_slot + 1) % NF;
}

/* everything asked for so far, done */
static void wait_idle(void)
{
    if (!s_queue || !s_fence)
        return;
    submit();
    if (SUCCEEDED(ID3D12CommandQueue_Signal(s_queue, s_fence, s_fence_val + 1)))
        wait_value(++s_fence_val);
    reap(0);
}

/* p and a descriptor let go of once the GPU is past the list being made */
static void retire(IUnknown *p, int desc)
{
    if (!p && desc <= 0)
        return;
    if (s_ndead == s_capdead) {
        int c = s_capdead ? s_capdead * 2 : 256;
        dead *q = (dead *)realloc(s_dead, (size_t)c * sizeof *q);
        if (!q) {
            wait_idle();
            if (p)
                IUnknown_Release(p);
            if (desc > 0)
                s_free[s_nfree++] = desc;
            return;
        }
        s_dead = q;
        s_capdead = c;
    }
    s_dead[s_ndead].p = p;
    s_dead[s_ndead].desc = desc;
    s_dead[s_ndead].fence = s_fence_val + 1;     /* what the list being made will signal */
    s_ndead++;
}

/* ---- upload memory ------------------------------------------------------------------------- */
static ID3D12Resource *buffer_make(D3D12_HEAP_TYPE heap, UINT64 size, D3D12_RESOURCE_STATES state)
{
    D3D12_HEAP_PROPERTIES hp;
    D3D12_RESOURCE_DESC d;
    ID3D12Resource *r = NULL;
    memset(&hp, 0, sizeof hp);
    hp.Type = heap;
    memset(&d, 0, sizeof d);
    d.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    d.Width = size;
    d.Height = 1;
    d.DepthOrArraySize = 1;
    d.MipLevels = 1;
    d.Format = DXGI_FORMAT_UNKNOWN;
    d.SampleDesc.Count = 1;
    d.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
    if (FAILED(ID3D12Device_CreateCommittedResource(s_dev, &hp, D3D12_HEAP_FLAG_NONE, &d, state, NULL,
                                                    &IID_ID3D12Resource, (void **)&r)))
        return NULL;
    return r;
}

static void chunk_free(chunk *c)
{
    if (c) {
        REL(c->res);
        free(c);
    }
}

/* an arena empty again; its last buffer goes when it has not been needed for a while */
static void arena_reset(arena *a)
{
    int i;
    for (i = 0; i < a->n; i++) {
        a->ch[i]->idle = a->ch[i]->used ? 0 : a->ch[i]->idle + 1;
        a->ch[i]->used = 0;
    }
    if (a->n > 1 && a->ch[a->n - 1]->idle > IDLE_MAX)
        chunk_free(a->ch[--a->n]);
    a->cur = 0;
    a->total = 0;
}

/* n bytes of the open list's memory: where to write them; the buffer and offset are the GPU's */
static uint8_t *take(int which, size_t n, size_t align, chunk **out, size_t *off)
{
    arena *a = &s_slots[s_slot].a[which];
    chunk *c;
    D3D12_RANGE none = { 0, 0 };
    for (; a->cur < a->n; a->cur++) {
        size_t at;
        c = a->ch[a->cur];
        at = (c->used + align - 1) & ~(align - 1);
        if (at + n <= c->cap) {
            c->used = at + n;
            a->total += n;
            *out = c;
            *off = at;
            return c->map + at;
        }
    }
    if (a->n == a->cap) {
        int cap = a->cap ? a->cap * 2 : 8;
        chunk **q = (chunk **)realloc(a->ch, (size_t)cap * sizeof *q);
        if (!q)
            return NULL;
        a->ch = q;
        a->cap = cap;
    }
    if (!(c = (chunk *)calloc(1, sizeof *c)))
        return NULL;
    c->cap = n > a->piece ? (n + 0xFFFF) & ~(size_t)0xFFFF : a->piece;
    if (!(c->res = buffer_make(D3D12_HEAP_TYPE_UPLOAD, c->cap, D3D12_RESOURCE_STATE_GENERIC_READ)) ||
        FAILED(ID3D12Resource_Map(c->res, 0, &none, (void **)&c->map))) {
        chunk_free(c);
        check();
        return NULL;
    }
    c->va = ID3D12Resource_GetGPUVirtualAddress(c->res);
    c->used = n;
    a->total += n;
    a->cur = a->n;
    a->ch[a->n++] = c;
    *out = c;
    *off = 0;
    return c->map;
}

/* ---- descriptors --------------------------------------------------------------------------- */
static int heap_make(D3D12_DESCRIPTOR_HEAP_TYPE type, UINT n, int visible, ID3D12DescriptorHeap **h)
{
    D3D12_DESCRIPTOR_HEAP_DESC d;
    memset(&d, 0, sizeof d);
    d.Type = type;
    d.NumDescriptors = n;
    d.Flags = visible ? D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE : D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
    return SUCCEEDED(ID3D12Device_CreateDescriptorHeap(s_dev, &d, &IID_ID3D12DescriptorHeap, (void **)h));
}

static void srv_make(ID3D12Resource *r, int desc)
{
    D3D12_CPU_DESCRIPTOR_HANDLE h = s_srv_cpu;
    h.ptr += (SIZE_T)desc * s_srv_inc;
    ID3D12Device_CreateShaderResourceView(s_dev, r, NULL, h);
}

static void heaps_bind(void)
{
    ID3D12DescriptorHeap *heaps[2];
    heaps[0] = s_srv_heap;
    heaps[1] = s_smp_heap;
    ID3D12GraphicsCommandList_SetDescriptorHeaps(s_cl, 2, heaps);
    s_bound.desc = s_bound.smp = -1;
}

/* a heap twice the size. Every texture keeps its number; the old heap stays with the draws that
 * were recorded with it. */
static int desc_grow(void)
{
    int n = s_ndesc ? s_ndesc * 2 : 1024, i;
    uint32_t t;
    ID3D12DescriptorHeap *h = NULL;
    int *f = (int *)realloc(s_free, (size_t)n * sizeof *f);
    if (!f)
        return 0;
    s_free = f;
    if (!heap_make(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, (UINT)n, 1, &h)) {
        check();
        return 0;
    }
    retire((IUnknown *)s_srv_heap, 0);
    s_srv_heap = h;
    h->lpVtbl->GetCPUDescriptorHandleForHeapStart(h, &s_srv_cpu);
    h->lpVtbl->GetGPUDescriptorHandleForHeapStart(h, &s_srv_gpu);
    for (t = 0; t < s_ntex; t++)
        if (s_tex[t].res)
            srv_make(s_tex[t].res, s_tex[t].desc);
    for (i = n - 1; i >= (s_ndesc ? s_ndesc : 1); i--)      /* 0 is never given: it means none */
        s_free[s_nfree++] = i;
    s_ndesc = n;
    if (s_list)
        heaps_bind();
    return 1;
}

/* ---- the list ------------------------------------------------------------------------------ */
static void barrier_on(ID3D12GraphicsCommandList *cl, ID3D12Resource *r, D3D12_RESOURCE_STATES from,
                       D3D12_RESOURCE_STATES to)
{
    D3D12_RESOURCE_BARRIER b;
    if (from == to)
        return;
    memset(&b, 0, sizeof b);
    b.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    b.Transition.pResource = r;
    b.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    b.Transition.StateBefore = from;
    b.Transition.StateAfter = to;
    ID3D12GraphicsCommandList_ResourceBarrier(cl, 1, &b);
}

static void barrier(ID3D12Resource *r, D3D12_RESOURCE_STATES from, D3D12_RESOURCE_STATES to)
{
    barrier_on(s_cl, r, from, to);
}

/* a list to record into, the target bound; waits for the GPU when it is two lists behind */
static int list_open(void)
{
    slot *s = &s_slots[s_slot];
    D3D12_VIEWPORT v;
    int i;
    if (s_list)
        return 1;
    if (rdrd_lost || !s_col || !s_dep)
        return 0;
    wait_value(s->fence);
    if (rdrd_lost)
        return 0;
    for (i = 0; i < A_COUNT; i++)
        arena_reset(&s->a[i]);
    reap(0);
    if (FAILED(ID3D12CommandAllocator_Reset(s->alloc)) ||
        FAILED(ID3D12GraphicsCommandList_Reset(s_cl, s->alloc, NULL))) {
        check();
        return 0;
    }
    s_list = 1;
    memset(&s_bound, 0xFF, sizeof s_bound);
    s_bound.pso = NULL;
    s_bound.vtx = s_bound.idx = NULL;
    heaps_bind();
    ID3D12GraphicsCommandList_SetGraphicsRootSignature(s_cl, s_root);
    ID3D12GraphicsCommandList_OMSetRenderTargets(s_cl, 1, &s_rtv, FALSE, &s_dsv);
    v.TopLeftX = v.TopLeftY = 0;
    v.Width = (float)s_w;
    v.Height = (float)s_h;
    v.MinDepth = 0;
    v.MaxDepth = 1;
    ID3D12GraphicsCommandList_RSSetViewports(s_cl, 1, &v);
    if (s_fresh) {
        static const float black[4] = { 0, 0, 0, 1 };
        ID3D12GraphicsCommandList_ClearRenderTargetView(s_cl, s_rtv, black, 0, NULL);
        ID3D12GraphicsCommandList_ClearDepthStencilView(s_cl, s_dsv, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, NULL);
        s_fresh = 0;
    }
    return 1;
}

/* the gathered draw onto the list, setting only what is not set already */
static void batch_flush(void)
{
    const key *b = &s_batch;
    UINT n = s_count;
    s_count = 0;
    if (!n || !s_list)
        return;
    if (s_bound.pso != b->pso)
        ID3D12GraphicsCommandList_SetPipelineState(s_cl, b->pso);
    if (s_bound.prim != b->prim)
        ID3D12GraphicsCommandList_IASetPrimitiveTopology(s_cl,
            b->prim == RDR_TRIANGLES ? D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST :
            b->prim == RDR_LINES ? D3D_PRIMITIVE_TOPOLOGY_LINELIST : D3D_PRIMITIVE_TOPOLOGY_POINTLIST);
    if (s_bound.factor != b->factor) {
        float f[4];
        f[0] = f[1] = f[2] = f[3] = b->factor;
        ID3D12GraphicsCommandList_OMSetBlendFactor(s_cl, f);
    }
    if (memcmp(&s_bound.k, &b->k, sizeof b->k))
        ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstants(s_cl, 0, sizeof b->k / 4, &b->k, 0);
    if (s_bound.desc != b->desc) {
        D3D12_GPU_DESCRIPTOR_HANDLE h = s_srv_gpu;
        h.ptr += (UINT64)b->desc * s_srv_inc;
        ID3D12GraphicsCommandList_SetGraphicsRootDescriptorTable(s_cl, 1, h);
    }
    if (s_bound.smp != b->smp) {
        D3D12_GPU_DESCRIPTOR_HANDLE h = s_smp_gpu;
        h.ptr += (UINT64)b->smp * s_smp_inc;
        ID3D12GraphicsCommandList_SetGraphicsRootDescriptorTable(s_cl, 2, h);
    }
    if (memcmp(s_bound.sc, b->sc, sizeof b->sc)) {
        D3D12_RECT r;
        r.left = b->sc[0];
        r.top = b->sc[1];
        r.right = b->sc[2];
        r.bottom = b->sc[3];
        ID3D12GraphicsCommandList_RSSetScissorRects(s_cl, 1, &r);
    }
    if (s_bound.vtx != b->vtx) {
        D3D12_VERTEX_BUFFER_VIEW vv;
        vv.BufferLocation = b->vtx->va;
        vv.SizeInBytes = (UINT)b->vtx->cap;
        vv.StrideInBytes = sizeof(rdr_vertex);
        ID3D12GraphicsCommandList_IASetVertexBuffers(s_cl, 0, 1, &vv);
    }
    if (b->idx) {
        if (s_bound.idx != b->idx) {
            D3D12_INDEX_BUFFER_VIEW iv;
            iv.BufferLocation = b->idx->va;
            iv.SizeInBytes = (UINT)b->idx->cap;
            iv.Format = DXGI_FORMAT_R32_UINT;
            ID3D12GraphicsCommandList_IASetIndexBuffer(s_cl, &iv);
        }
        ID3D12GraphicsCommandList_DrawIndexedInstanced(s_cl, n, 1, s_first, 0, 0);
        s_bound = *b;
    } else {
        chunk *idx = s_bound.idx;                /* still bound */
        ID3D12GraphicsCommandList_DrawInstanced(s_cl, n, 1, s_first, 0);
        s_bound = *b;
        s_bound.idx = idx;
    }
}

/* ---- textures ------------------------------------------------------------------------------ */
static D3D12_RESOURCE_DESC tex_desc(int w, int h, DXGI_FORMAT fmt, D3D12_RESOURCE_FLAGS flags)
{
    D3D12_RESOURCE_DESC d;
    memset(&d, 0, sizeof d);
    d.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    d.Width = (UINT64)w;
    d.Height = (UINT)h;
    d.DepthOrArraySize = 1;
    d.MipLevels = 1;
    d.Format = fmt;
    d.SampleDesc.Count = 1;
    d.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
    d.Flags = flags;
    return d;
}

static int tex_make(dtex *t, int w, int h)
{
    D3D12_HEAP_PROPERTIES hp;
    D3D12_RESOURCE_DESC d = tex_desc(w, h, FMT, D3D12_RESOURCE_FLAG_NONE);
    int again;
    memset(t, 0, sizeof *t);
    memset(&hp, 0, sizeof hp);
    hp.Type = D3D12_HEAP_TYPE_DEFAULT;
    for (again = 0; ; again++) {
        HRESULT hr = ID3D12Device_CreateCommittedResource(s_dev, &hp, D3D12_HEAP_FLAG_NONE, &d,
                                                          D3D12_RESOURCE_STATE_COPY_DEST, NULL,
                                                          &IID_ID3D12Resource, (void **)&t->res);
        if (SUCCEEDED(hr))
            break;
        t->res = NULL;
        if (again || hr != E_OUTOFMEMORY || !check()) {
            fprintf(stderr, "rdr: a texture of %dx%d failed (0x%08lx)\n", w, h, (unsigned long)hr);
            check();
            return 0;
        }
        wait_idle();                             /* what was let go of may make room */
    }
    if (!s_nfree && !desc_grow()) {
        REL(t->res);
        return 0;
    }
    t->desc = s_free[--s_nfree];
    t->w = w;
    t->h = h;
    t->state = D3D12_RESOURCE_STATE_COPY_DEST;
    srv_make(t->res, t->desc);
    return 1;
}

static void tex_retire(dtex *t)
{
    retire((IUnknown *)t->res, t->desc);
    memset(t, 0, sizeof *t);
}

static void tex_state(dtex *t, D3D12_RESOURCE_STATES to)
{
    barrier(t->res, t->state, to);
    t->state = to;
}

/* pixels into a texture, in turn with the draws around them */
static int tex_upload(dtex *t, const uint8_t *px, int x, int y, int w, int h, ptrdiff_t stride)
{
    D3D12_TEXTURE_COPY_LOCATION src, dst;
    size_t pitch = ((size_t)w * 4 + D3D12_TEXTURE_DATA_PITCH_ALIGNMENT - 1) & ~(size_t)(D3D12_TEXTURE_DATA_PITCH_ALIGNMENT - 1);
    size_t n = pitch * (size_t)h, off;
    chunk *c;
    uint8_t *m;
    int j;
    batch_flush();
    if (s_list && s_slots[s_slot].a[A_PX].total && s_slots[s_slot].a[A_PX].total + n > PX_SPLIT)
        submit();
    if (!list_open() || !(m = take(A_PX, n, D3D12_TEXTURE_DATA_PLACEMENT_ALIGNMENT, &c, &off)))
        return 0;
    for (j = 0; j < h; j++)
        memcpy(m + (size_t)j * pitch, px + j * stride, (size_t)w * 4);
    memset(&src, 0, sizeof src);
    src.pResource = c->res;
    src.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
    src.PlacedFootprint.Offset = off;
    src.PlacedFootprint.Footprint.Format = FMT;
    src.PlacedFootprint.Footprint.Width = (UINT)w;
    src.PlacedFootprint.Footprint.Height = (UINT)h;
    src.PlacedFootprint.Footprint.Depth = 1;
    src.PlacedFootprint.Footprint.RowPitch = (UINT)pitch;
    memset(&dst, 0, sizeof dst);
    dst.pResource = t->res;
    dst.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
    tex_state(t, D3D12_RESOURCE_STATE_COPY_DEST);
    ID3D12GraphicsCommandList_CopyTextureRegion(s_cl, &dst, (UINT)x, (UINT)y, 0, &src, NULL);
    tex_state(t, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
    return 1;
}

/* the table's entry for id, or for a free id when it is 0; NULL: no room */
static dtex *tex_slot(uint32_t *id)
{
    uint32_t i = *id;
    if (!i)
        for (i = 1; i < s_ntex && s_tex[i].res; i++)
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

/* id's texture at w x h: the one it has, or a new one in its place */
static dtex *tex_ready(uint32_t *id, int w, int h)
{
    dtex *t = tex_slot(id), fresh;
    if (!t)
        return NULL;
    if (t->res && t->w == w && t->h == h)
        return t;
    if (!tex_make(&fresh, w, h))
        return NULL;
    tex_retire(t);
    *t = fresh;
    return t;
}

static uint32_t d12_texture(uint32_t id, const uint8_t *rgba, int w, int h)
{
    dtex *t;
    if (!s_dev || rdrd_lost || w <= 0 || h <= 0)
        return 0;
    batch_flush();
    if (!(t = tex_ready(&id, w, h)))
        return 0;
    return tex_upload(t, rgba, 0, 0, w, h, (ptrdiff_t)w * 4) ? id : 0;
}

static void d12_texture_part(uint32_t id, const uint8_t *rgba, int x, int y, int w, int h, int stride)
{
    dtex *t;
    if (!s_dev || rdrd_lost || !id || id >= s_ntex || !s_tex[id].res)
        return;
    t = &s_tex[id];
    if (rdrd_part(&rgba, &x, &y, &w, &h, stride, t->w, t->h))
        tex_upload(t, rgba, x, y, w, h, stride);
}

static void d12_texture_free(uint32_t id)
{
    if (!s_dev || !id || id >= s_ntex)
        return;
    batch_flush();
    tex_retire(&s_tex[id]);
}

/* ---- pipelines ----------------------------------------------------------------------------- */
static ID3D12PipelineState *pso_for(int blend, int cull, int test, int write, int wire, int prim)
{
    static const D3D12_INPUT_ELEMENT_DESC el[4] = {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, offsetof(rdr_vertex, x), D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
        { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, offsetof(rdr_vertex, u), D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
        { "COLOR", 0, DXGI_FORMAT_R8G8B8A8_UNORM, 0, offsetof(rdr_vertex, rgba), D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
        { "FOG", 0, DXGI_FORMAT_R32_FLOAT, 0, offsetof(rdr_vertex, fog), D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 },
    };
    ID3D12PipelineState **pp = &s_pso[blend][cull][test][write][wire][prim];
    D3D12_GRAPHICS_PIPELINE_STATE_DESC d;
    D3D12_RENDER_TARGET_BLEND_DESC *b;
    HRESULT hr;
    if (*pp)
        return *pp;
    memset(&d, 0, sizeof d);
    d.pRootSignature = s_root;
    d.VS.pShaderBytecode = s_vs;
    d.VS.BytecodeLength = s_vs_n;
    d.PS.pShaderBytecode = s_ps;
    d.PS.BytecodeLength = s_ps_n;
    d.InputLayout.pInputElementDescs = el;
    d.InputLayout.NumElements = 4;
    d.RasterizerState.FillMode = wire ? D3D12_FILL_MODE_WIREFRAME : D3D12_FILL_MODE_SOLID;
    d.RasterizerState.CullMode = cull == RDR_CULL_FRONT ? D3D12_CULL_MODE_FRONT :
                                 cull == RDR_CULL_BACK ? D3D12_CULL_MODE_BACK : D3D12_CULL_MODE_NONE;
    d.RasterizerState.FrontCounterClockwise = FALSE;        /* front: clockwise on the screen */
    d.RasterizerState.DepthClipEnable = TRUE;
    b = &d.BlendState.RenderTarget[0];
    b->RenderTargetWriteMask = blend == RDRD_BLEND_NOCOLOUR ? 0 :
        D3D12_COLOR_WRITE_ENABLE_RED | D3D12_COLOR_WRITE_ENABLE_GREEN | D3D12_COLOR_WRITE_ENABLE_BLUE;
    b->LogicOp = D3D12_LOGIC_OP_NOOP;
    b->SrcBlend = D3D12_BLEND_ONE;
    b->DestBlend = D3D12_BLEND_ZERO;
    b->BlendOp = D3D12_BLEND_OP_ADD;
    b->SrcBlendAlpha = D3D12_BLEND_ZERO;
    b->DestBlendAlpha = D3D12_BLEND_ONE;
    b->BlendOpAlpha = D3D12_BLEND_OP_ADD;
    b->BlendEnable = blend != RDR_BLEND_NONE && blend != RDRD_BLEND_NOCOLOUR;
    switch (blend) {
    case RDR_BLEND_AVERAGE:                      /* the factor is 0.5 (rdrd_factor) */
        b->SrcBlend = D3D12_BLEND_BLEND_FACTOR;
        b->DestBlend = D3D12_BLEND_BLEND_FACTOR;
        break;
    case RDR_BLEND_ADD:
        b->DestBlend = D3D12_BLEND_ONE;
        break;
    case RDR_BLEND_SUBTRACT:                     /* target - source */
        b->DestBlend = D3D12_BLEND_ONE;
        b->BlendOp = D3D12_BLEND_OP_REV_SUBTRACT;
        break;
    case RDR_BLEND_QUARTER:                      /* the factor is 0.25 */
        b->SrcBlend = D3D12_BLEND_BLEND_FACTOR;
        b->DestBlend = D3D12_BLEND_ONE;
        break;
    case RDR_BLEND_ALPHA:
        b->SrcBlend = D3D12_BLEND_SRC_ALPHA;
        b->DestBlend = D3D12_BLEND_INV_SRC_ALPHA;
        break;
    default:
        break;
    }
    /* depth can be written without being tested */
    d.DepthStencilState.DepthEnable = test || write;
    d.DepthStencilState.DepthWriteMask = write ? D3D12_DEPTH_WRITE_MASK_ALL : D3D12_DEPTH_WRITE_MASK_ZERO;
    d.DepthStencilState.DepthFunc = test ? D3D12_COMPARISON_FUNC_LESS_EQUAL : D3D12_COMPARISON_FUNC_ALWAYS;
    d.DSVFormat = DXGI_FORMAT_D32_FLOAT;
    d.SampleMask = 0xFFFFFFFFu;
    d.PrimitiveTopologyType = prim == RDR_TRIANGLES ? D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE :
                              prim == RDR_LINES ? D3D12_PRIMITIVE_TOPOLOGY_TYPE_LINE : D3D12_PRIMITIVE_TOPOLOGY_TYPE_POINT;
    d.NumRenderTargets = 1;
    d.RTVFormats[0] = FMT;
    d.SampleDesc.Count = 1;
    hr = ID3D12Device_CreateGraphicsPipelineState(s_dev, &d, &IID_ID3D12PipelineState, (void **)pp);
    if (FAILED(hr)) {
        static int said;
        *pp = NULL;
        if (check() && !said++)
            fprintf(stderr, "rdr: a Direct3D 12 pipeline failed (0x%08lx)\n", (unsigned long)hr);
    }
    return *pp;
}

/* the pipelines the game uses most, made before the first frame needs them */
static int pso_warm(void)
{
    int blend, cull;
    for (blend = 0; blend < 6; blend++)
        for (cull = 0; cull < 3; cull++)
            if (!pso_for(blend, cull, 0, 0, 0, RDR_TRIANGLES) || !pso_for(blend, cull, 1, 0, 0, RDR_TRIANGLES) ||
                !pso_for(blend, cull, 1, 1, 0, RDR_TRIANGLES))
                return 0;
    return 1;
}

/* the draw's constants in the root signature itself; the texture and its sampler in tables */
static int root_make(void)
{
    D3D12_DESCRIPTOR_RANGE rg[2];
    D3D12_ROOT_PARAMETER p[3];
    D3D12_ROOT_SIGNATURE_DESC d;
    ID3DBlob *blob = NULL, *err = NULL;
    HRESULT hr;
    memset(rg, 0, sizeof rg);
    memset(p, 0, sizeof p);
    p[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
    p[0].Constants.Num32BitValues = sizeof(rdrd_const) / 4;
    p[0].ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;
    rg[0].RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SRV;
    rg[0].NumDescriptors = 1;
    p[1].ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
    p[1].DescriptorTable.NumDescriptorRanges = 1;
    p[1].DescriptorTable.pDescriptorRanges = &rg[0];
    p[1].ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;
    rg[1].RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SAMPLER;
    rg[1].NumDescriptors = 1;
    p[2].ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
    p[2].DescriptorTable.NumDescriptorRanges = 1;
    p[2].DescriptorTable.pDescriptorRanges = &rg[1];
    p[2].ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;
    memset(&d, 0, sizeof d);
    d.NumParameters = 3;
    d.pParameters = p;
    d.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;
    hr = s_serialize(&d, D3D_ROOT_SIGNATURE_VERSION_1, &blob, &err);
    if (SUCCEEDED(hr))
        hr = ID3D12Device_CreateRootSignature(s_dev, 0, ID3D10Blob_GetBufferPointer(blob), ID3D10Blob_GetBufferSize(blob),
                                              &IID_ID3D12RootSignature, (void **)&s_root);
    if (FAILED(hr))
        fprintf(stderr, "rdr: Direct3D 12 root signature: 0x%08lx %s\n", (unsigned long)hr,
                err ? (const char *)ID3D10Blob_GetBufferPointer(err) : "");
    REL(err);
    REL(blob);
    return SUCCEEDED(hr);
}

/* ---- the target ---------------------------------------------------------------------------- */
static int target_make(int w, int h)
{
    D3D12_HEAP_PROPERTIES hp;
    D3D12_RESOURCE_DESC d;
    D3D12_CLEAR_VALUE cv;
    HRESULT hr;
    REL(s_col);
    REL(s_dep);
    s_have = 0;
    memset(&hp, 0, sizeof hp);
    hp.Type = D3D12_HEAP_TYPE_DEFAULT;
    d = tex_desc(w, h, FMT, D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET);
    memset(&cv, 0, sizeof cv);
    cv.Format = FMT;
    cv.Color[3] = 1.0f;
    hr = ID3D12Device_CreateCommittedResource(s_dev, &hp, D3D12_HEAP_FLAG_NONE, &d, D3D12_RESOURCE_STATE_RENDER_TARGET,
                                              &cv, &IID_ID3D12Resource, (void **)&s_col);
    if (SUCCEEDED(hr)) {
        d = tex_desc(w, h, DXGI_FORMAT_D32_FLOAT, D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL);
        memset(&cv, 0, sizeof cv);
        cv.Format = DXGI_FORMAT_D32_FLOAT;
        cv.DepthStencil.Depth = 1.0f;
        hr = ID3D12Device_CreateCommittedResource(s_dev, &hp, D3D12_HEAP_FLAG_NONE, &d, D3D12_RESOURCE_STATE_DEPTH_WRITE,
                                                  &cv, &IID_ID3D12Resource, (void **)&s_dep);
    }
    if (FAILED(hr)) {
        REL(s_col);
        REL(s_dep);
        rdrd_lose("Direct3D 12 target", hr);     /* a new start is the only way on */
        return 0;
    }
    ID3D12Device_CreateRenderTargetView(s_dev, s_col, NULL, s_rtv);
    ID3D12Device_CreateDepthStencilView(s_dev, s_dep, NULL, s_dsv);
    s_w = w;
    s_h = h;
    s_fresh = 1;
    return 1;
}

/* ---- the swapchain ------------------------------------------------------------------------- */
static void swap_free(void)
{
    int i;
    for (i = 0; i < NB; i++)
        REL(s_bb[i]);
    if (s_wait) {
        CloseHandle(s_wait);
        s_wait = NULL;
    }
    REL(s_swap);
}

static int swap_buffers(int w, int h)
{
    int i;
    for (i = 0; i < NB; i++)
        if (FAILED(IDXGISwapChain3_GetBuffer(s_swap, (UINT)i, &IID_ID3D12Resource, (void **)&s_bb[i])))
            return 0;
    s_swap_w = w;
    s_swap_h = h;
    return 1;
}

static int swap_make(int w, int h)
{
    DXGI_SWAP_CHAIN_DESC1 d;
    IDXGISwapChain1 *sc = NULL;
    HRESULT hr;
    s_swap_flags = (s_tearing ? DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING : 0) |
                   (s_vsync ? DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT : 0);
    memset(&d, 0, sizeof d);
    d.Width = (UINT)w;
    d.Height = (UINT)h;
    d.Format = FMT;
    d.SampleDesc.Count = 1;
    d.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    d.BufferCount = NB;
    d.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    d.AlphaMode = DXGI_ALPHA_MODE_IGNORE;
    d.Flags = s_swap_flags;
    hr = IDXGIFactory4_CreateSwapChainForHwnd(s_factory, (IUnknown *)s_queue, (HWND)s_hwnd, &d, NULL, NULL, &sc);
    if (SUCCEEDED(hr)) {
        hr = IDXGISwapChain1_QueryInterface(sc, &IID_IDXGISwapChain3, (void **)&s_swap);
        REL(sc);
    }
    if (FAILED(hr) || !swap_buffers(w, h)) {
        fprintf(stderr, "rdr: no Direct3D 12 swapchain (0x%08lx)\n", (unsigned long)hr);
        swap_free();
        check();
        return 0;
    }
    /* full screen is the host's: a window without a frame over the monitor */
    IDXGIFactory4_MakeWindowAssociation(s_factory, (HWND)s_hwnd, DXGI_MWA_NO_ALT_ENTER | DXGI_MWA_NO_WINDOW_CHANGES);
    if (s_vsync) {
        IDXGISwapChain3_SetMaximumFrameLatency(s_swap, LATENCY);
        if ((s_wait = IDXGISwapChain3_GetFrameLatencyWaitableObject(s_swap)) != NULL)
            WaitForSingleObject(s_wait, 100);    /* one wait for each frame: this is the first's */
    }
    return 1;
}

/* the swapchain and the target at the window's size, between two frames */
static void follow(void)
{
    int w, h, i;
    if (s_frame || !s_hwnd || rdrd_lost)
        return;
    rdrd_client(s_hwnd, &w, &h);
    if (!w || !h)                                /* minimised: as it was */
        return;
    if (s_swap && (w != s_swap_w || h != s_swap_h)) {
        HRESULT hr;
        wait_idle();
        for (i = 0; i < NB; i++)
            REL(s_bb[i]);
        hr = IDXGISwapChain3_ResizeBuffers(s_swap, NB, (UINT)w, (UINT)h, DXGI_FORMAT_UNKNOWN, s_swap_flags);
        if (FAILED(hr) || !swap_buffers(w, h)) {
            fprintf(stderr, "rdr: the swapchain's resize to %dx%d failed (0x%08lx)\n", w, h, (unsigned long)hr);
            swap_free();
            if (!check())
                return;
        }
    }
    if (!s_swap && !swap_make(w, h)) {
        rdrd_lose("Direct3D 12 swapchain", 0);
        return;
    }
    if (w != s_w || h != s_h) {
        wait_idle();
        target_make(w, h);
    }
}

/* ---- start and end ------------------------------------------------------------------------- */
static int device_make(void)
{
    static HMODULE dll;
    PFN_D3D12_CREATE_DEVICE create;
    D3D12_COMMAND_QUEUE_DESC qd;
    IDXGIAdapter1 *ad = NULL;
    DXGI_ADAPTER_DESC1 desc;
    HRESULT hr;
    int i;
    if (!dll && !(dll = LoadLibraryA("d3d12.dll")))
        return 0;
    create = (PFN_D3D12_CREATE_DEVICE)(void *)GetProcAddress(dll, "D3D12CreateDevice");
    s_serialize = (PFN_D3D12_SERIALIZE_ROOT_SIGNATURE)(void *)GetProcAddress(dll, "D3D12SerializeRootSignature");
    if (!create || !s_serialize)
        return 0;
    if (rdrd_debug()) {
        PFN_D3D12_GET_DEBUG_INTERFACE get = (PFN_D3D12_GET_DEBUG_INTERFACE)(void *)GetProcAddress(dll, "D3D12GetDebugInterface");
        ID3D12Debug *dbg = NULL;
        if (get && SUCCEEDED(get(&IID_ID3D12Debug, (void **)&dbg))) {
            ID3D12Debug_EnableDebugLayer(dbg);
            REL(dbg);
        }
    }
    if (!(s_factory = (IDXGIFactory4 *)rdrd_factory(&IID_IDXGIFactory4)))
        return 0;
    s_tearing = rdrd_tearing(s_factory);
    memset(&desc, 0, sizeof desc);
    if (SUCCEEDED(IDXGIFactory4_EnumAdapters1(s_factory, 0, &ad)))
        IDXGIAdapter1_GetDesc1(ad, &desc);
    hr = create((IUnknown *)ad, D3D_FEATURE_LEVEL_11_0, &IID_ID3D12Device, (void **)&s_dev);
    REL(ad);
    if (FAILED(hr)) {
        fprintf(stderr, "rdr: no Direct3D 12 device (0x%08lx)\n", (unsigned long)hr);
        s_dev = NULL;
        return 0;
    }
    memset(&qd, 0, sizeof qd);
    qd.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    if (FAILED(ID3D12Device_CreateCommandQueue(s_dev, &qd, &IID_ID3D12CommandQueue, (void **)&s_queue)) ||
        FAILED(ID3D12Device_CreateFence(s_dev, 0, D3D12_FENCE_FLAG_NONE, &IID_ID3D12Fence, (void **)&s_fence)) ||
        FAILED(ID3D12Device_CreateFence(s_dev, 0, D3D12_FENCE_FLAG_NONE, &IID_ID3D12Fence, (void **)&s_read_fence)) ||
        !(s_event = CreateEventA(NULL, FALSE, FALSE, NULL)))
        return 0;
    for (i = 0; i < NF; i++) {
        if (FAILED(ID3D12Device_CreateCommandAllocator(s_dev, D3D12_COMMAND_LIST_TYPE_DIRECT, &IID_ID3D12CommandAllocator,
                                                       (void **)&s_slots[i].alloc)))
            return 0;
        s_slots[i].a[A_VTX].piece = (size_t)4 << 20;
        s_slots[i].a[A_IDX].piece = (size_t)1 << 20;
        s_slots[i].a[A_PX].piece = (size_t)8 << 20;
    }
    if (FAILED(ID3D12Device_CreateCommandList(s_dev, 0, D3D12_COMMAND_LIST_TYPE_DIRECT, s_slots[0].alloc, NULL,
                                              &IID_ID3D12GraphicsCommandList, (void **)&s_cl)))
        return 0;
    ID3D12GraphicsCommandList_Close(s_cl);
    if (FAILED(ID3D12Device_CreateCommandAllocator(s_dev, D3D12_COMMAND_LIST_TYPE_DIRECT, &IID_ID3D12CommandAllocator,
                                                   (void **)&s_read_alloc)) ||
        FAILED(ID3D12Device_CreateCommandList(s_dev, 0, D3D12_COMMAND_LIST_TYPE_DIRECT, s_read_alloc, NULL,
                                              &IID_ID3D12GraphicsCommandList, (void **)&s_read_cl)))
        return 0;
    ID3D12GraphicsCommandList_Close(s_read_cl);
    fprintf(stderr, "rdr: Direct3D 12 on %ls\n", desc.Description);
    return 1;
}

static int state_make(void)
{
    D3D12_CPU_DESCRIPTOR_HANDLE smp;
    int i;
    s_srv_inc = ID3D12Device_GetDescriptorHandleIncrementSize(s_dev, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
    s_smp_inc = ID3D12Device_GetDescriptorHandleIncrementSize(s_dev, D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER);
    if (!desc_grow() || !heap_make(D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER, 4, 1, &s_smp_heap) ||
        !heap_make(D3D12_DESCRIPTOR_HEAP_TYPE_RTV, 1, 0, &s_rtv_heap) ||
        !heap_make(D3D12_DESCRIPTOR_HEAP_TYPE_DSV, 1, 0, &s_dsv_heap))
        return 0;
    s_smp_heap->lpVtbl->GetCPUDescriptorHandleForHeapStart(s_smp_heap, &smp);
    s_smp_heap->lpVtbl->GetGPUDescriptorHandleForHeapStart(s_smp_heap, &s_smp_gpu);
    s_rtv_heap->lpVtbl->GetCPUDescriptorHandleForHeapStart(s_rtv_heap, &s_rtv);
    s_dsv_heap->lpVtbl->GetCPUDescriptorHandleForHeapStart(s_dsv_heap, &s_dsv);
    for (i = 0; i < 4; i++) {                    /* linear * 2 + clamp */
        D3D12_SAMPLER_DESC sd;
        memset(&sd, 0, sizeof sd);
        sd.Filter = i & 2 ? D3D12_FILTER_MIN_MAG_LINEAR_MIP_POINT : D3D12_FILTER_MIN_MAG_MIP_POINT;
        sd.AddressU = sd.AddressV = sd.AddressW = i & 1 ? D3D12_TEXTURE_ADDRESS_MODE_CLAMP : D3D12_TEXTURE_ADDRESS_MODE_WRAP;
        sd.MaxAnisotropy = 1;
        sd.ComparisonFunc = D3D12_COMPARISON_FUNC_NEVER;
        sd.MaxLOD = D3D12_FLOAT32_MAX;
        ID3D12Device_CreateSampler(s_dev, &sd, smp);
        smp.ptr += s_smp_inc;
    }
    if (!(s_vs = rdrd_compile("vs_main", "vs_5_0", &s_vs_n)) || !(s_ps = rdrd_compile("ps_main", "ps_5_0", &s_ps_n)))
        return 0;
    return root_make() && pso_warm();
}

static void d12_close(void)
{
    ID3D12PipelineState **pso = &s_pso[0][0][0][0][0][0];
    uint32_t t;
    size_t p;
    int i, j, k;
    if (!s_dev && !s_factory)
        return;
    s_count = 0;
    wait_idle();
    if (s_ndead)
        reap(1);
    for (t = 0; t < s_ntex; t++)
        REL(s_tex[t].res);
    free(s_tex);
    s_tex = NULL;
    s_ntex = 0;
    free(s_dead);
    s_dead = NULL;
    s_capdead = 0;
    free(s_free);
    s_free = NULL;
    s_nfree = s_ndesc = 0;
    swap_free();
    REL(s_col);
    REL(s_dep);
    REL(s_read);
    s_read_size = 0;
    for (i = 0; i < NF; i++) {
        for (j = 0; j < A_COUNT; j++) {
            for (k = 0; k < s_slots[i].a[j].n; k++)
                chunk_free(s_slots[i].a[j].ch[k]);
            free(s_slots[i].a[j].ch);
        }
        REL(s_slots[i].alloc);
    }
    memset(s_slots, 0, sizeof s_slots);
    for (p = 0; p < sizeof s_pso / sizeof *pso; p++)
        REL(pso[p]);
    free(s_vs);
    free(s_ps);
    s_vs = s_ps = NULL;
    REL(s_root);
    REL(s_srv_heap);
    REL(s_smp_heap);
    REL(s_rtv_heap);
    REL(s_dsv_heap);
    REL(s_cl);
    REL(s_read_cl);
    REL(s_read_alloc);
    REL(s_read_fence);
    REL(s_fence);
    REL(s_queue);
    REL(s_dev);
    REL(s_factory);
    if (s_event)
        CloseHandle(s_event);
    s_event = NULL;
    s_fence_val = s_read_val = 0;
    s_slot = s_list = s_frame = s_have = s_fresh = s_touched = 0;
}

static int d12_open(void *window, int w, int h, int vsync)
{
    static const uint8_t white[4] = { 255, 255, 255, 255 };
    uint32_t last = 1;
    int cw, ch;
    d12_close();
    s_hwnd = window;
    s_vsync = vsync;
    rdrd_client(window, &cw, &ch);
    if (cw && ch) {
        w = cw;
        h = ch;
    }
    if (w <= 0 || h <= 0)
        w = h = 1;
    /* the swapchain here and now, so that Direct3D 11 gets its chance when this one cannot */
    if (device_make() && state_make() && target_make(w, h) && (!window || swap_make(w, h)) &&
        tex_slot(&last) && tex_make(&s_tex[0], 1, 1) && tex_upload(&s_tex[0], white, 0, 0, 1, 1, 4) && !rdrd_lost)
        return 1;
    d12_close();
    return 0;
}

/* ---- the frame ----------------------------------------------------------------------------- */
static void d12_target(int *w, int *h)
{
    follow();
    *w = s_w;
    *h = s_h;
}

static void d12_begin(void)
{
    if (!s_dev)
        return;
    follow();
    s_frame = 1;
    list_open();
}

static void d12_clear(const float rgba[4], int colour, int depth, const int32_t scissor[4])
{
    D3D12_RECT r;
    int32_t sc[4];
    UINT nr = scissor != NULL;
    if (!s_dev || !list_open())
        return;
    batch_flush();
    if (nr) {
        if (!rdrd_scissor(scissor[0], scissor[1], scissor[2], scissor[3], s_w, s_h, sc))
            return;
        r.left = sc[0];
        r.top = sc[1];
        r.right = sc[2];
        r.bottom = sc[3];
    }
    if (colour) {
        float c[4];
        memcpy(c, rgba, sizeof c);
        c[3] = 1.0f;                             /* the target stays opaque */
        ID3D12GraphicsCommandList_ClearRenderTargetView(s_cl, s_rtv, c, nr, nr ? &r : NULL);
        s_touched = 1;
    }
    if (depth)
        ID3D12GraphicsCommandList_ClearDepthStencilView(s_cl, s_dsv, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, nr, nr ? &r : NULL);
}

static void d12_draw(const rdr_state *s, int prim, const rdr_vertex *v, int nv, const uint32_t *index, int n)
{
    key k;
    size_t voff, ioff = 0;
    uint8_t *m;
    UINT first;
    int i;
    if (!s_dev || !v || (unsigned)prim > RDR_POINTS || (n = rdrd_whole(prim, n)) <= 0)
        return;
    if (!index)
        nv = n;
    if (nv <= 0 || !list_open())
        return;
    memset(&k, 0, sizeof k);                     /* the padding too: keys are compared as bytes */
    if (!rdrd_scissor(s->sx0, s->sy0, s->sx1, s->sy1, s_w, s_h, k.sc))
        return;
    i = s->blend <= RDR_BLEND_ALPHA ? s->blend : RDR_BLEND_NONE;
    k.pso = pso_for(i, s->cull <= RDR_CULL_BACK ? s->cull : RDR_CULL_NONE, s->depth_test != 0, s->depth_write != 0,
                    s->wireframe != 0, prim);
    if (!k.pso)
        return;
    k.factor = rdrd_factor(i);
    k.prim = prim;
    k.desc = s_tex[s->texture < s_ntex && s_tex[s->texture].res ? s->texture : 0].desc;
    k.smp = (s->linear != 0) * 2 + (s->clamp != 0);
    rdrd_consts(s, &k.k);
    if (!(m = take(A_VTX, (size_t)nv * sizeof *v, sizeof *v, &k.vtx, &voff)))
        return;
    memcpy(m, v, (size_t)nv * sizeof *v);
    first = (UINT)(voff / sizeof *v);
    if (index) {
        /* indices count from the buffer's start, so that draws can be joined */
        uint32_t *im = (uint32_t *)(void *)take(A_IDX, (size_t)n * 4, 4, &k.idx, &ioff);
        if (!im)
            return;
        for (i = 0; i < n; i++)
            im[i] = index[i] + first;
        first = (UINT)(ioff / 4);
    }
    s_touched = 1;
    if (s_count && first == s_first + s_count && !memcmp(&k, &s_batch, sizeof k)) {
        s_count += (UINT)n;
        return;
    }
    batch_flush();
    s_batch = k;
    s_first = first;
    s_count = (UINT)n;
}

static uint32_t d12_grab(uint32_t id)
{
    dtex *t;
    if (!s_dev || rdrd_lost)
        return 0;
    batch_flush();
    if (!(t = tex_ready(&id, s_w, s_h)) || !list_open())
        return 0;
    barrier(s_col, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_COPY_SOURCE);
    tex_state(t, D3D12_RESOURCE_STATE_COPY_DEST);
    ID3D12GraphicsCommandList_CopyResource(s_cl, t->res, s_col);
    tex_state(t, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
    barrier(s_col, D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);
    return id;
}

static int s_waits;                              /* a frame was presented and not waited for */

/* until the display takes another frame */
static void d12_wait(void)
{
    if (s_waits && s_wait)
        WaitForSingleObject(s_wait, 100);
    s_waits = 0;
}

static void d12_present(void)
{
    int w, h, show;
    HRESULT hr = S_OK;
    if (!s_dev)
        return;
    d12_wait();                                  /* (a second frame without a look at the player) */
    list_open();
    batch_flush();
    rdrd_client(s_hwnd, &w, &h);
    show = s_list && s_swap && w && h && s_swap_w == s_w && s_swap_h == s_h;
    if (show) {
        ID3D12Resource *r = s_bb[IDXGISwapChain3_GetCurrentBackBufferIndex(s_swap)];
        barrier(s_col, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_COPY_SOURCE);
        barrier(r, D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_COPY_DEST);
        ID3D12GraphicsCommandList_CopyResource(s_cl, r, s_col);
        barrier(r, D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_PRESENT);
        barrier(s_col, D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);
    }
    submit();
    s_frame = 0;
    s_have = !rdrd_lost;
    if (show && !rdrd_lost) {
        hr = IDXGISwapChain3_Present(s_swap, s_vsync ? 1 : 0, !s_vsync && s_tearing ? DXGI_PRESENT_ALLOW_TEARING : 0);
        if (FAILED(hr))
            rdrd_lose("Direct3D 12 present", hr);
        else
            s_waits = s_wait != NULL;
    }
    check();
    if (s_hwnd && s_vsync && (!show || hr == DXGI_STATUS_OCCLUDED))
        rdrd_nap();
}

/* On a list of its own, sent before the one being recorded: it sees the frame last presented even
 * while the next is under way, unless part of that has been sent already. */
static int d12_read(uint8_t *rgba, int w, int h)
{
    D3D12_TEXTURE_COPY_LOCATION src, dst;
    D3D12_RANGE rr = { 0, 0 }, none = { 0, 0 };
    size_t pitch;
    uint8_t *m;
    int j;
    if (!s_dev || rdrd_lost || !s_have || w != s_w || h != s_h)
        return 0;
    pitch = ((size_t)w * 4 + D3D12_TEXTURE_DATA_PITCH_ALIGNMENT - 1) & ~(size_t)(D3D12_TEXTURE_DATA_PITCH_ALIGNMENT - 1);
    rr.End = pitch * (size_t)h;
    if (!s_read || s_read_size < rr.End) {
        REL(s_read);                             /* no copy into it is under way: each is waited for */
        if (!(s_read = buffer_make(D3D12_HEAP_TYPE_READBACK, rr.End, D3D12_RESOURCE_STATE_COPY_DEST)))
            return 0;
        s_read_size = rr.End;
    }
    if (FAILED(ID3D12CommandAllocator_Reset(s_read_alloc)) ||
        FAILED(ID3D12GraphicsCommandList_Reset(s_read_cl, s_read_alloc, NULL))) {
        check();
        return 0;
    }
    memset(&src, 0, sizeof src);
    src.pResource = s_col;
    src.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
    memset(&dst, 0, sizeof dst);
    dst.pResource = s_read;
    dst.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
    dst.PlacedFootprint.Footprint.Format = FMT;
    dst.PlacedFootprint.Footprint.Width = (UINT)w;
    dst.PlacedFootprint.Footprint.Height = (UINT)h;
    dst.PlacedFootprint.Footprint.Depth = 1;
    dst.PlacedFootprint.Footprint.RowPitch = (UINT)pitch;
    barrier_on(s_read_cl, s_col, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_COPY_SOURCE);
    ID3D12GraphicsCommandList_CopyTextureRegion(s_read_cl, &dst, 0, 0, 0, &src, NULL);
    barrier_on(s_read_cl, s_col, D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);
    if (FAILED(ID3D12GraphicsCommandList_Close(s_read_cl)))
        return 0;
    ID3D12CommandQueue_ExecuteCommandLists(s_queue, 1, (ID3D12CommandList **)&s_read_cl);
    if (SUCCEEDED(ID3D12CommandQueue_Signal(s_queue, s_read_fence, s_read_val + 1)))
        wait_on(s_read_fence, ++s_read_val);
    if (!check() || FAILED(ID3D12Resource_Map(s_read, 0, &rr, (void **)&m)))
        return 0;
    for (j = 0; j < h; j++)
        memcpy(rgba + (size_t)j * (size_t)w * 4, m + (size_t)j * pitch, (size_t)w * 4);
    ID3D12Resource_Unmap(s_read, 0, &none);
    return 1;
}

const rdr_backend rdr_d3d12_backend = {
    "Direct3D 12",
    d12_open, d12_close, d12_target,
    d12_texture, d12_texture_part, d12_texture_free,
    d12_begin, d12_clear, d12_draw, d12_grab, d12_present, d12_wait, d12_read,
};
