/* A separate D3D11 compute device keeps movie decoding off the rendering
 * context and works with either the D3D11 or the D3D12 renderer. */
#ifdef FF7_FILM_COMPUTE
#define WIN32_LEAN_AND_MEAN
#define COBJMACROS
#define CINTERFACE
#include <windows.h>
#include <d3d11.h>
#include "rdr_d3d.h"
#include "../../movie/film_compute.h"
#include "../../movie/shaders/film_shader.h"
#include "../../movie/shaders/film_dxbc.h"

#define RELEASE(obj) do { if (obj) IUnknown_Release((IUnknown *)(obj)); } while (0)
#define RESOURCE(b) ((ID3D11Resource *)(b))

typedef struct film_d3d {
    ID3D11Device *device;
    ID3D11DeviceContext *context;
    ID3D11ComputeShader *shader[FILM_PASSES];
    ID3D11Buffer *buffers[FILM_BUFFERS], *params[FILM_LAYERS][FILM_STRIPS], *readback;
    ID3D11ShaderResourceView *read[FILM_BUFFERS];
    ID3D11UnorderedAccessView *write[FILM_BUFFERS];
    float *output;
} film_d3d;

static void film_release(film_model *m)
{
    film_d3d *g = m->backend;
    if (g->context)
        ID3D11DeviceContext_ClearState(g->context);
    for (int i=0; i<FILM_BUFFERS; i++) {
        RELEASE(g->read[i]);
        RELEASE(g->write[i]);
        RELEASE(g->buffers[i]);
    }
    for (int i=0; i<FILM_LAYERS; i++)
        for (int k=0; k<FILM_STRIPS; k++)
            RELEASE(g->params[i][k]);
    RELEASE(g->readback);
    for (int i=0; i<FILM_PASSES; i++)
        RELEASE(g->shader[i]);
    RELEASE(g->context);
    RELEASE(g->device);
    free(g->output);
    free(m->input);
    free(g);
}

static int film_buffer(film_d3d *g, film_model *m, int i)
{
    D3D11_BUFFER_DESC b = {0};
    b.ByteWidth = (UINT)m->bytes[i];
    b.Usage = i==FILM_WEIGHTS ? D3D11_USAGE_IMMUTABLE : D3D11_USAGE_DEFAULT;
    b.BindFlags = i==FILM_Y ? 0 : D3D11_BIND_SHADER_RESOURCE;
    if (i!=FILM_X && i!=FILM_WEIGHTS)
        b.BindFlags |= D3D11_BIND_UNORDERED_ACCESS;
    b.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
    b.StructureByteStride = 16;
    D3D11_SUBRESOURCE_DATA initial = {m->weights,0,0};
    if (FAILED(ID3D11Device_CreateBuffer(g->device,&b,i==FILM_WEIGHTS ? &initial : NULL,&g->buffers[i])))
        return 0;
    if (b.BindFlags & D3D11_BIND_SHADER_RESOURCE) {
        D3D11_SHADER_RESOURCE_VIEW_DESC view = {0};
        view.ViewDimension = D3D11_SRV_DIMENSION_BUFFER;
        view.Buffer.NumElements = b.ByteWidth/16;
        if (FAILED(ID3D11Device_CreateShaderResourceView(g->device,RESOURCE(g->buffers[i]),&view,&g->read[i])))
            return 0;
    }
    if (b.BindFlags & D3D11_BIND_UNORDERED_ACCESS) {
        D3D11_UNORDERED_ACCESS_VIEW_DESC view = {0};
        view.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
        view.Buffer.NumElements = b.ByteWidth/16;
        if (FAILED(ID3D11Device_CreateUnorderedAccessView(g->device,RESOURCE(g->buffers[i]),&view,&g->write[i])))
            return 0;
    }
    return 1;
}

/* Windows' own picture of a GPU (Basic Render Driver) computes on the CPU and comes as if it were hardware */
static int film_is_software(ID3D11Device *device)
{
    IDXGIDevice *x = NULL;
    IDXGIAdapter *a = NULL;
    DXGI_ADAPTER_DESC d = {0};
    int soft = 0;
    if (SUCCEEDED(ID3D11Device_QueryInterface(device,&IID_IDXGIDevice,(void **)&x)) &&
        SUCCEEDED(IDXGIDevice_GetAdapter(x,&a)) && SUCCEEDED(IDXGIAdapter_GetDesc(a,&d)))
        soft = d.VendorId == 0x1414 && d.DeviceId == 0x8c;
    RELEASE(a);
    RELEASE(x);
    return soft;
}

static int film_allocate(film_model *m)
{
    static PFN_D3D11_CREATE_DEVICE create;
    static const void *code[FILM_PASSES];
    static size_t size[FILM_PASSES];
    if (!create) {
        HMODULE dll = LoadLibraryA("d3d11.dll");
        if (dll)
            create = (PFN_D3D11_CREATE_DEVICE)(void *)GetProcAddress(dll,"D3D11CreateDevice");
    }
#if FILM_DXBC_OF == FILM_HLSL_SUM && !defined(FILM_TEST_COMPILE)
    static const struct { const void *code; size_t size; } made[FILM_PASSES] = {
        {film_dxbc_transform,sizeof film_dxbc_transform}, {film_dxbc_multiply,sizeof film_dxbc_multiply},
        {film_dxbc_gather,sizeof film_dxbc_gather}
    };
    for (int i=0; i<FILM_PASSES; i++) {
        code[i] = made[i].code;
        size[i] = made[i].size;
    }
#else                                    /* film.hlsl is newer than film_dxbc.h */
    for (int i=0; i<FILM_PASSES; i++)
        if (!code[i] && !(code[i] = rdrd_compile_source(film_hlsl,film_entry[i],"cs_5_0",&size[i])))
            return 0;
#endif
    if (!create)
        return 0;
    film_d3d *g = m->backend = calloc(1,sizeof *g);
    if (!g)
        return 0;
    D3D_FEATURE_LEVEL level = D3D_FEATURE_LEVEL_11_0;
    if (FAILED(create(NULL,D3D_DRIVER_TYPE_HARDWARE,NULL,0,&level,1,D3D11_SDK_VERSION,
                      &g->device,NULL,&g->context)) || film_is_software(g->device))
        return 0;
    for (int i=0; i<FILM_PASSES; i++)
        if (FAILED(ID3D11Device_CreateComputeShader(g->device,code[i],size[i],NULL,&g->shader[i])))
            return 0;
    for (int i=0; i<FILM_BUFFERS; i++)
        if (!film_buffer(g,m,i))
            return 0;
    D3D11_BUFFER_DESC param = {sizeof(film_step),D3D11_USAGE_IMMUTABLE,D3D11_BIND_CONSTANT_BUFFER,0,0,0};
    for (int i=0; i<FILM_LAYERS; i++)
        for (int k=0; k<m->strips; k++) {
            D3D11_SUBRESOURCE_DATA initial = {&m->steps[i][k],0,0};
            if (FAILED(ID3D11Device_CreateBuffer(g->device,&param,&initial,&g->params[i][k])))
                return 0;
        }
    D3D11_BUFFER_DESC read = {(UINT)m->bytes[FILM_Y],D3D11_USAGE_STAGING,0,D3D11_CPU_ACCESS_READ,0,0};
    if (FAILED(ID3D11Device_CreateBuffer(g->device,&read,NULL,&g->readback)))
        return 0;
    m->input = malloc(m->bytes[FILM_X]);
    g->output = malloc(m->bytes[FILM_Y]);
    return m->input && g->output;
}

#ifdef FILM_TEST_TIMING
double film_gpu_ms;                      /* the last picture's, by the GPU's own clock */
static void stamp(film_d3d *g, int i)
{
    static ID3D11Device *of;
    static ID3D11Query *q[3];
    if (of != g->device) {
        D3D11_QUERY_DESC d = {D3D11_QUERY_TIMESTAMP_DISJOINT,0}, t = {D3D11_QUERY_TIMESTAMP,0};
        of = g->device;
        ID3D11Device_CreateQuery(g->device,&d,&q[0]);
        ID3D11Device_CreateQuery(g->device,&t,&q[1]);
        ID3D11Device_CreateQuery(g->device,&t,&q[2]);
    }
    if (i==1)
        ID3D11DeviceContext_Begin(g->context,(ID3D11Asynchronous *)q[0]);
    if (i<=2)
        ID3D11DeviceContext_End(g->context,(ID3D11Asynchronous *)q[i]);
    if (i==2)
        ID3D11DeviceContext_End(g->context,(ID3D11Asynchronous *)q[0]);
    if (i==3) {
        D3D11_QUERY_DATA_TIMESTAMP_DISJOINT f;
        UINT64 a, b;
        while (ID3D11DeviceContext_GetData(g->context,(ID3D11Asynchronous *)q[0],&f,sizeof f,0) == S_FALSE) {}
        while (ID3D11DeviceContext_GetData(g->context,(ID3D11Asynchronous *)q[1],&a,sizeof a,0) == S_FALSE) {}
        while (ID3D11DeviceContext_GetData(g->context,(ID3D11Asynchronous *)q[2],&b,sizeof b,0) == S_FALSE) {}
        film_gpu_ms = (double)(b-a)*1e3/(double)f.Frequency;
    }
}
#else
#define stamp(g,i) ((void)0)
#endif

static const float *film_dispatch(film_model *m)
{
    film_d3d *g = m->backend;
    ID3D11DeviceContext *ctx = g->context;
    stamp(g,1);
    ID3D11DeviceContext_UpdateSubresource(ctx,RESOURCE(g->buffers[FILM_X]),0,NULL,m->input,0,0);
    for (int i=0; i<FILM_LAYERS; i++)
        for (int k=0; k<m->strips; k++) {
            ID3D11DeviceContext_CSSetConstantBuffers(ctx,0,1,&g->params[i][k]);
            for (int pass=0; pass<FILM_PASSES; pass++) {
                ID3D11UnorderedAccessView *empty = NULL;
                unsigned slot[4], n[3];
                film_slots(i,pass,slot);
                film_groups(&m->steps[i][k],pass,n);
                ID3D11ShaderResourceView *src[] = {g->read[slot[0]],g->read[slot[1]],g->read[slot[2]]};
                ID3D11DeviceContext_CSSetShader(ctx,g->shader[pass],NULL,0);
                ID3D11DeviceContext_CSSetShaderResources(ctx,0,3,src);
                ID3D11DeviceContext_CSSetUnorderedAccessViews(ctx,0,1,&g->write[slot[3]],NULL);
                if (!film_left_out(pass))
                    ID3D11DeviceContext_Dispatch(ctx,n[0],n[1],n[2]);
                ID3D11DeviceContext_CSSetUnorderedAccessViews(ctx,0,1,&empty,NULL);
            }
        }
    ID3D11DeviceContext_CopyResource(ctx,RESOURCE(g->readback),RESOURCE(g->buffers[FILM_Y]));
    stamp(g,2);
    D3D11_MAPPED_SUBRESOURCE data;
    if (FAILED(ID3D11DeviceContext_Map(ctx,RESOURCE(g->readback),0,D3D11_MAP_READ,0,&data)))
        return NULL;
    memcpy(g->output,data.pData,m->bytes[FILM_Y]);
    ID3D11DeviceContext_Unmap(ctx,RESOURCE(g->readback),0);
    stamp(g,3);
    return g->output;
}
#endif
