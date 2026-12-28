/* rdr_metal.m: the renderer on Metal (macOS, iOS).
 *
 * A frame is drawn into a colour and a depth target of the window's own size in pixels, then copied
 * pixel for pixel into the window's CAMetalLayer at the present. The targets are kept from frame to
 * frame, so rdr_grab and rdr_read always have a whole picture to copy, and the layer's drawable is
 * asked for only when the frame is ready for it.
 *
 *   draws       go straight into the frame's command buffer; neighbours under one state become one
 *   vertices    and indices lie in one of three frames' buffers, which grow when a frame needs more.
 *               The program waits for the graphics card only when it is three frames ahead
 *   textures    a command buffer holds what it uses, so one replaced or freed lives until its last
 *               frame is done. A part written into a texture is a copy in the queue, in order with
 *               the draws around it
 *   alpha       the target's own alpha stays 1: a grabbed picture is opaque
 *
 *   window      is taken from the host for each frame (host_window_take) and given back at the present:
 *               a phone's app that has left the screen has none, and may give the graphics card nothing
 *               to do, so such a frame is not drawn at all
 *
 * The shader is compiled when the program starts, so the build needs no Metal tools.
 * FF7_RDR_STATS=1 prints the frames drawn and shown once a second. */
#include <TargetConditionals.h>
#import <Metal/Metal.h>
#import <QuartzCore/QuartzCore.h>
#include <math.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "../rdr.h"
#include "../film_shader.h"
#include "../../host/host.h"

/* without a window host (offscreen tests) these answer; host/macos has the real ones */
__attribute__((weak)) void host_window_pixels(int *w, int *h) { *w = *h = 0; }
__attribute__((weak)) int host_window_visible(void) { return 1; }
__attribute__((weak)) void *host_window_take(void) { return NULL; }
__attribute__((weak)) void host_window_give(void) {}

_Static_assert(sizeof(rdr_vertex) == 32, "the shader's struct V");

/* ---- the shader ---------------------------------------------------------------------------- */
static NSString *const k_src = @
"#include <metal_stdlib>\n"
"using namespace metal;\n"
"struct V { float4 pos; float2 uv; uchar4 rgba; float fog; };\n"
"struct O { float4 pos [[position]]; float4 colour; float2 uv; float fog; float size [[point_size]]; };\n"
"vertex O vs(uint i [[vertex_id]], const device V *v [[buffer(0)]]) {\n"
"  O o;\n"
"  o.pos = v[i].pos;\n"
"  o.colour = float4(v[i].rgba) / 255.0;\n"
"  o.uv = v[i].uv;\n"
"  o.fog = v[i].fog;\n"
"  o.size = 1.0;\n"
"  return o;\n"
"}\n"
"constant bool k_alpha_test [[function_constant(0)]];\n"
"constant bool k_fog [[function_constant(1)]];\n"
"struct I { float4 pos [[position]]; float4 colour; float2 uv; float fog; };\n"
"#define V2 float2\n#define V3 float3\n#define V4 float4\n#define I2 int2\n#define MIX mix\n#define FRACT fract\n"
"#define T_P , texture2d<float> t\n#define T_A , t\n#define TEX(i) t.read(uint2(i)).rgb\n"
FILM_SHADER
/* u: the fog's colour, and the alpha a pixel must be above; film's strength and its picture's size; its places */
"struct U { float4 u; float4 film; float4 at; };\n"
"fragment float4 fs(I in [[stage_in]], constant U &k [[buffer(0)]],\n"
"                   texture2d<float> t [[texture(0)]], sampler s [[sampler(0)]]) {\n"
"  float4 u = k.u;\n"
"  float2 apart = fwidth(in.uv);\n"
"  float4 c;\n"
"  if (k.film.y > 0.0) c = float4(film_colour(in.uv, apart, in.pos.xy, k.film.xyz, k.at, t), 1.0);\n"
"  else c = t.sample(s, in.uv) * in.colour;\n"
"  if (k_alpha_test && c.a <= u.w) discard_fragment();\n"
"  if (k_fog) c.rgb = mix(u.rgb, c.rgb, in.fog);\n"
"  return c;\n"
"}\n"
/* one triangle over the whole target; the scissor cuts it down */
"struct P { float4 pos [[position]]; };\n"
"vertex P full_vs(uint i [[vertex_id]]) {\n"
"  P o;\n"
"  o.pos = float4(i == 1 ? 3.0 : -1.0, i == 2 ? 3.0 : -1.0, 0.0, 1.0);\n"
"  return o;\n"
"}\n"
"struct C { float4 colour [[color(0)]]; float depth [[depth(any)]]; };\n"
"fragment C clear_fs(constant float4 &c [[buffer(0)]]) {\n"
"  C o;\n"
"  o.colour = c;\n"
"  o.depth = 1.0;\n"
"  return o;\n"
"}\n"
/* a picture over a target: texel for pixel at the same size, else smoothed. size is the target's */
"fragment float4 copy_fs(P in [[stage_in]], constant float2 &size [[buffer(0)]],\n"
"                        texture2d<float> t [[texture(0)]]) {\n"
"  constexpr sampler s(filter::linear, address::clamp_to_edge);\n"
"  if (size.x == float(t.get_width()) && size.y == float(t.get_height()))\n"
"    return float4(t.read(uint2(in.pos.xy)).rgb, 1.0);\n"
"  return float4(t.sample(s, in.pos.xy / size).rgb, 1.0);\n"
"}\n";

/* ---- state --------------------------------------------------------------------------------- */
#define NF 3                                  /* frames in flight */
#define TARGET_FORMAT MTLPixelFormatRGBA8Unorm /* rdr_grab's and rdr_read's own order */
#define LAYER_FORMAT  MTLPixelFormatBGRA8Unorm
#define SIZE_MAX_PX 16384                     /* the largest texture there is */
#define UPLOAD_MAX ((size_t)64 << 20)         /* texture parts held back before they are sent on */

@interface Ff7RdrTexture : NSObject {
@public
    id<MTLTexture> t;
    uint64_t used;                            /* the last frame whose commands name it */
}
@end
@implementation Ff7RdrTexture
@end

typedef struct growing {
    id<MTLBuffer> __strong b[NF];             /* one a frame in flight */
    char *p;                                  /* this frame's */
    size_t used;
} growing;

static id<MTLDevice> s_dev;
static id<MTLCommandQueue> s_q;
static id<MTLLibrary> s_lib;
static CAMetalLayer *s_layer;                 /* nil: offscreen */
static int s_vsync;
static int s_taken, s_away;                   /* this frame has the window; there is none for it now */

static id<MTLRenderPipelineState> s_pipe[6][2][2];      /* by blend, alpha test, fog */
static id<MTLRenderPipelineState> s_clear_pipe[2];      /* by colour written */
static id<MTLRenderPipelineState> s_copy_pipe[2];       /* to a target, to the layer */
static id<MTLDepthStencilState> s_ds[2][2];             /* by test, write */
static id<MTLDepthStencilState> s_ds_set;               /* always written: a depth clear */
static id<MTLSamplerState> s_samp[2][2];                /* by linear, clamp */
static id<MTLTexture> s_white;                          /* no texture: (1,1,1,1) */

static id<MTLTexture> s_colour, s_depth;
static id<MTLTexture> s_shown;                /* the target last presented */
static int s_w, s_h;                          /* the targets' size */
static int s_sized;                           /* rdr_target has measured the window for the next frame */

static dispatch_semaphore_t s_inflight;
static int s_slot;
static uint64_t s_frame;
static id<MTLCommandBuffer> s_cb;             /* the frame's */
static id<MTLCommandBuffer> s_sent;           /* the last one's */
static id<MTLRenderCommandEncoder> s_enc;     /* drawing, or */
static id<MTLBlitCommandEncoder> s_blit;      /* copying, or neither */
static id<MTLCommandBuffer> s_up;             /* texture parts to be done before the frame */
static id<MTLBlitCommandEncoder> s_up_enc;
static size_t s_up_bytes;
static growing s_vb, s_ib;

/* whole-target clears not yet done: the next pass begins with them */
static int s_clear_colour, s_clear_depth;
static float s_clear_rgb[3];

/* the draw being gathered */
static struct {
    rdr_state st;
    id<MTLTexture> tex;
    int prim, indexed;
    NSUInteger first, count;                  /* vertices or indices */
} s_b;

/* what the encoder has bound */
static struct {
    __unsafe_unretained id pipe, ds, tex, samp, vb;
    int cull, fill, sc[4], has_u;
    float u[12];
} s_bound;

static Ff7RdrTexture *__strong *s_tex;        /* by id */
static uint32_t s_tex_cap, s_tex_next;
static uint32_t *s_free;                      /* ids given back */
static uint32_t s_nfree, s_free_cap;

static int s_stats;
static int s_stat_shown, s_stat_wait_us;      /* counted on Metal's thread */
static id<CAMetalDrawable> s_next;            /* taken by rdr_wait for the frame to come */
static _Atomic double s_seen_at, s_seen_age;  /* rdr_shown: written there, too */
static unsigned long s_stat_draws, s_stat_calls, s_stat_vertices;

/* ---- pipelines ------------------------------------------------------------------------------ */
static id<MTLRenderPipelineState> pipeline(MTLRenderPipelineDescriptor *d, const char *what)
{
    NSError *err = nil;
    id<MTLRenderPipelineState> p = [s_dev newRenderPipelineStateWithDescriptor:d error:&err];
    if (!p)
        fprintf(stderr, "rdr: metal pipeline %s: %s\n", what, [[err description] UTF8String]);
    return p;
}

static id<MTLRenderPipelineState> draw_pipeline(int blend, int alpha_test, int fog)
{
    if (!s_pipe[blend][alpha_test][fog]) {
        MTLRenderPipelineDescriptor *d = [MTLRenderPipelineDescriptor new];
        MTLRenderPipelineColorAttachmentDescriptor *c = d.colorAttachments[0];
        MTLFunctionConstantValues *k = [MTLFunctionConstantValues new];
        NSError *err = nil;
        bool at = alpha_test != 0, fg = fog != 0;
        [k setConstantValue:&at type:MTLDataTypeBool atIndex:0];
        [k setConstantValue:&fg type:MTLDataTypeBool atIndex:1];
        d.vertexFunction = [s_lib newFunctionWithName:@"vs"];
        d.fragmentFunction = [s_lib newFunctionWithName:@"fs" constantValues:k error:&err];
        if (!d.fragmentFunction) {
            fprintf(stderr, "rdr: metal shader: %s\n", [[err description] UTF8String]);
            return nil;
        }
        c.pixelFormat = TARGET_FORMAT;
        c.writeMask = MTLColorWriteMaskRed | MTLColorWriteMaskGreen | MTLColorWriteMaskBlue;
        d.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;
        c.blendingEnabled = blend != RDR_BLEND_NONE;
        /* the encoder's blend colour is a quarter in rgb and a half in alpha (pass_open) */
        switch (blend) {
        case RDR_BLEND_AVERAGE:
            c.sourceRGBBlendFactor = MTLBlendFactorBlendAlpha;
            c.destinationRGBBlendFactor = MTLBlendFactorBlendAlpha;
            break;
        case RDR_BLEND_ADD:
            c.sourceRGBBlendFactor = MTLBlendFactorOne;
            c.destinationRGBBlendFactor = MTLBlendFactorOne;
            break;
        case RDR_BLEND_SUBTRACT:
            c.sourceRGBBlendFactor = MTLBlendFactorOne;
            c.destinationRGBBlendFactor = MTLBlendFactorOne;
            c.rgbBlendOperation = MTLBlendOperationReverseSubtract;
            break;
        case RDR_BLEND_QUARTER:
            c.sourceRGBBlendFactor = MTLBlendFactorBlendColor;
            c.destinationRGBBlendFactor = MTLBlendFactorOne;
            break;
        case RDR_BLEND_ALPHA:
            c.sourceRGBBlendFactor = MTLBlendFactorSourceAlpha;
            c.destinationRGBBlendFactor = MTLBlendFactorOneMinusSourceAlpha;
            break;
        }
        s_pipe[blend][alpha_test][fog] = pipeline(d, "draw");
    }
    return s_pipe[blend][alpha_test][fog];
}

static id<MTLRenderPipelineState> full_pipeline(NSString *fs, MTLPixelFormat format, int colour, int depth)
{
    MTLRenderPipelineDescriptor *d = [MTLRenderPipelineDescriptor new];
    d.vertexFunction = [s_lib newFunctionWithName:@"full_vs"];
    d.fragmentFunction = [s_lib newFunctionWithName:fs];
    d.colorAttachments[0].pixelFormat = format;
    d.colorAttachments[0].writeMask = colour ? MTLColorWriteMaskAll : MTLColorWriteMaskNone;
    if (depth)
        d.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;
    return pipeline(d, [fs UTF8String]);
}

static id<MTLDepthStencilState> depth_state(MTLCompareFunction fn, int write)
{
    MTLDepthStencilDescriptor *d = [MTLDepthStencilDescriptor new];
    d.depthCompareFunction = fn;
    d.depthWriteEnabled = write != 0;
    return [s_dev newDepthStencilStateWithDescriptor:d];
}

static int make_states(void)
{
    int a, b, c, ok = 1;
    for (a = 0; a < 6; a++)                   /* all of them now, so that no frame waits for one */
        for (b = 0; b < 2; b++)
            for (c = 0; c < 2; c++)
                ok &= draw_pipeline(a, b, c) != nil;
    for (a = 0; a < 2; a++) {
        s_clear_pipe[a] = full_pipeline(@"clear_fs", TARGET_FORMAT, a, 1);
        s_copy_pipe[a] = full_pipeline(@"copy_fs", a ? LAYER_FORMAT : TARGET_FORMAT, 1, 0);
        ok &= s_clear_pipe[a] && s_copy_pipe[a];
        for (b = 0; b < 2; b++) {
            MTLSamplerDescriptor *d = [MTLSamplerDescriptor new];
            /* depth can be written without being tested */
            s_ds[a][b] = depth_state(a ? MTLCompareFunctionLessEqual : MTLCompareFunctionAlways, b);
            d.minFilter = d.magFilter = a ? MTLSamplerMinMagFilterLinear : MTLSamplerMinMagFilterNearest;
            d.sAddressMode = d.tAddressMode = b ? MTLSamplerAddressModeClampToEdge : MTLSamplerAddressModeRepeat;
            s_samp[a][b] = [s_dev newSamplerStateWithDescriptor:d];
        }
    }
    s_ds_set = depth_state(MTLCompareFunctionAlways, 1);
    return ok;
}

/* ---- the frame's commands -------------------------------------------------------------------- */
/* the frame's command buffer, opened when something first needs it */
static id<MTLCommandBuffer> frame(void)
{
    if (!s_cb) {
        @autoreleasepool {
            dispatch_semaphore_t sem = s_inflight;
            dispatch_semaphore_wait(sem, DISPATCH_TIME_FOREVER);
            s_cb = [s_q commandBuffer];
            [s_cb addCompletedHandler:^(id<MTLCommandBuffer> b) {
                if (b.status == MTLCommandBufferStatusError)
                    fprintf(stderr, "rdr: metal frame: %s\n", [[b.error description] UTF8String]);
                dispatch_semaphore_signal(sem);
            }];
            s_slot = (s_slot + 1) % NF;
            s_vb.used = s_ib.used = 0;
            s_vb.p = (char *)[s_vb.b[s_slot] contents];
            s_ib.p = (char *)[s_ib.b[s_slot] contents];
        }
    }
    return s_cb;
}

static void flush(void);

/* no encoder open: what was gathered is in the command buffer */
static void encoders_end(void)
{
    flush();
    if (s_enc) {
        [s_enc endEncoding];
        s_enc = nil;
    }
    if (s_blit) {
        [s_blit endEncoding];
        s_blit = nil;
    }
}

/* drawing: into the targets as they stand, or begun by a clear that was waiting */
static void pass_open(void)
{
    if (s_enc)
        return;
    encoders_end();
    @autoreleasepool {
        MTLRenderPassDescriptor *p = [MTLRenderPassDescriptor renderPassDescriptor];
        p.colorAttachments[0].texture = s_colour;
        p.colorAttachments[0].loadAction = s_clear_colour ? MTLLoadActionClear : MTLLoadActionLoad;
        p.colorAttachments[0].clearColor = MTLClearColorMake(s_clear_rgb[0], s_clear_rgb[1], s_clear_rgb[2], 1);
        p.colorAttachments[0].storeAction = MTLStoreActionStore;
        p.depthAttachment.texture = s_depth;
        p.depthAttachment.loadAction = s_clear_depth ? MTLLoadActionClear : MTLLoadActionLoad;
        p.depthAttachment.clearDepth = 1;
        p.depthAttachment.storeAction = MTLStoreActionStore;
        s_enc = [frame() renderCommandEncoderWithDescriptor:p];
    }
    s_clear_colour = s_clear_depth = 0;
    [s_enc setFrontFacingWinding:MTLWindingClockwise];
    [s_enc setBlendColorRed:0.25f green:0.25f blue:0.25f alpha:0.5f];
    memset(&s_bound, 0, sizeof s_bound);
    s_bound.cull = s_bound.fill = s_bound.sc[0] = -1;
}

/* copying, in order with the frame's draws */
static id<MTLBlitCommandEncoder> frame_blit(void)
{
    if (!s_blit) {
        encoders_end();
        @autoreleasepool {
            s_blit = [frame() blitCommandEncoder];
        }
    }
    return s_blit;
}

/* copying, before all of the frame's draws */
static id<MTLBlitCommandEncoder> upload_blit(void)
{
    if (!s_up)
        @autoreleasepool {
            s_up = [s_q commandBuffer];
            s_up_enc = [s_up blitCommandEncoder];
        }
    return s_up_enc;
}

static void upload_commit(void)
{
    if (s_up) {
        [s_up_enc endEncoding];
        [s_up commit];
        s_up_enc = nil;
        s_up = nil;
        s_up_bytes = 0;
    }
}

/* picture t over the whole of target to */
static void copy_picture(id<MTLTexture> t, id<MTLTexture> to, int to_layer)
{
    MTLRenderPassDescriptor *p = [MTLRenderPassDescriptor renderPassDescriptor];
    id<MTLRenderCommandEncoder> e;
    float size[2] = { (float)to.width, (float)to.height };
    encoders_end();
    p.colorAttachments[0].texture = to;
    p.colorAttachments[0].loadAction = MTLLoadActionDontCare;
    p.colorAttachments[0].storeAction = MTLStoreActionStore;
    e = [frame() renderCommandEncoderWithDescriptor:p];
    [e setRenderPipelineState:s_copy_pipe[to_layer]];
    [e setFragmentTexture:t atIndex:0];
    [e setFragmentBytes:size length:sizeof size atIndex:0];
    [e drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
    [e endEncoding];
}

/* ---- the target ------------------------------------------------------------------------------- */
static int make_targets(int w, int h)
{
    @autoreleasepool {
        id<MTLTexture> c, z;
        MTLTextureDescriptor *d =
            [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:TARGET_FORMAT width:(NSUInteger)w
                                                              height:(NSUInteger)h mipmapped:NO];
        d.usage = MTLTextureUsageRenderTarget | MTLTextureUsageShaderRead;
        d.storageMode = MTLStorageModePrivate;
        c = [s_dev newTextureWithDescriptor:d];
        d.pixelFormat = MTLPixelFormatDepth32Float;
        d.usage = MTLTextureUsageRenderTarget;
        z = [s_dev newTextureWithDescriptor:d];
        if (!c || !z) {
            fprintf(stderr, "rdr: metal: no memory for a %d x %d target\n", w, h);
            return 0;
        }
        if (s_colour) {                       /* the picture so far, at the new size */
            if (s_clear_colour)
                pass_open();
            copy_picture(s_colour, c, 0);
        } else {
            s_clear_colour = 1;
            memset(s_clear_rgb, 0, sizeof s_clear_rgb);
        }
        s_clear_depth = 1;
        s_colour = c;
        s_depth = z;
        s_w = w;
        s_h = h;
        return 1;
    }
}

static int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

/* the targets and the layer's drawables at the window's size in pixels */
static void fit(void)
{
    int w = 0, h = 0;
    if (!s_layer)
        return;
    host_window_pixels(&w, &h);               /* (also sets the layer's drawable size) */
    if (w <= 0 || h <= 0) {
        CGSize b = s_layer.bounds.size;
        CGFloat k = s_layer.contentsScale;
        w = (int)lround(b.width * k);
        h = (int)lround(b.height * k);
    }
    if (w <= 0 || h <= 0)                     /* nothing to see: as it was */
        return;
    w = clampi(w, 1, SIZE_MAX_PX);
    h = clampi(h, 1, SIZE_MAX_PX);
    if ((int)s_layer.drawableSize.width != w || (int)s_layer.drawableSize.height != h)
        s_layer.drawableSize = CGSizeMake(w, h);
    if (w != s_w || h != s_h)
        make_targets(w, h);
}

void rdr_target(int *w, int *h)
{
    /* between frames the window is measured; the frame that follows keeps to the answer */
    if (s_dev && !s_cb) {
        fit();
        s_sized = 1;
    }
    *w = s_w;
    *h = s_h;
}

/* ---- open and close ------------------------------------------------------------------------------ */
int rdr_open(void *window, int w, int h, int vsync)
{
    if (s_dev)
        rdr_close();
    @autoreleasepool {
        static const uint32_t one = 0xFFFFFFFFu;
        MTLTextureDescriptor *td;
        NSError *err = nil;
        int i;
        s_dev = MTLCreateSystemDefaultDevice();
        if (!s_dev)
            return 0;
        s_inflight = dispatch_semaphore_create(NF);
        s_q = [s_dev newCommandQueue];
        s_lib = [s_dev newLibraryWithSource:k_src options:nil error:&err];
        if (!s_lib)
            fprintf(stderr, "rdr: metal shader: %s\n", [[err description] UTF8String]);
        if (!s_q || !s_lib || !make_states()) {
            rdr_close();
            return 0;
        }
        for (i = 0; i < NF; i++) {
            s_vb.b[i] = [s_dev newBufferWithLength:(NSUInteger)2 << 20 options:MTLResourceStorageModeShared];
            s_ib.b[i] = [s_dev newBufferWithLength:(NSUInteger)1 << 19 options:MTLResourceStorageModeShared];
        }
        td = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:TARGET_FORMAT width:1 height:1 mipmapped:NO];
        s_white = [s_dev newTextureWithDescriptor:td];
        [s_white replaceRegion:MTLRegionMake2D(0, 0, 1, 1) mipmapLevel:0 withBytes:&one bytesPerRow:4];
        s_tex_next = 1;
        s_frame = 1;
        s_vsync = vsync != 0;
        s_stats = getenv("FF7_RDR_STATS") != NULL;
        if (window) {
            s_layer = (__bridge CAMetalLayer *)window;
            [CATransaction begin];
            [CATransaction setDisableActions:YES];
            s_layer.device = s_dev;
            s_layer.pixelFormat = LAYER_FORMAT;
            s_layer.framebufferOnly = YES;
            s_layer.opaque = YES;
            s_layer.maximumDrawableCount = 3;       /* (frame.c keeps a pace at which none of them waits) */
            /* on: each frame waits for the display's next refresh, whatever its rate is */
#if !TARGET_OS_IPHONE                          /* (a phone's always does) */
            s_layer.displaySyncEnabled = s_vsync != 0;
#endif
            fit();
            [CATransaction commit];
        }
        if (!s_colour && !make_targets(clampi(w, 1, SIZE_MAX_PX), clampi(h, 1, SIZE_MAX_PX))) {
            rdr_close();
            return 0;
        }
        fprintf(stderr, "rdr: Metal on %s, %d x %d\n", [[s_dev name] UTF8String], s_w, s_h);
    }
    return 1;
}

void rdr_close(void)
{
    uint32_t i;
    int a, b, c;
    if (!s_dev)
        return;
    @autoreleasepool {
        s_next = nil;
        encoders_end();
        upload_commit();
        if (s_cb) {
            [s_cb commit];
            s_cb = nil;
        }
        for (a = 0; a < NF; a++)              /* every frame done; then the count as it was made */
            dispatch_semaphore_wait(s_inflight, DISPATCH_TIME_FOREVER);
        for (a = 0; a < NF; a++)
            dispatch_semaphore_signal(s_inflight);
        for (i = 0; i < s_tex_cap; i++)
            s_tex[i] = nil;
        free((void *)s_tex);
        free(s_free);
        s_tex = NULL;
        s_free = NULL;
        s_tex_cap = s_tex_next = s_nfree = s_free_cap = 0;
        for (a = 0; a < 6; a++)
            for (b = 0; b < 2; b++)
                for (c = 0; c < 2; c++)
                    s_pipe[a][b][c] = nil;
        for (a = 0; a < 2; a++) {
            s_clear_pipe[a] = s_copy_pipe[a] = nil;
            for (b = 0; b < 2; b++) {
                s_ds[a][b] = nil;
                s_samp[a][b] = nil;
            }
        }
        for (a = 0; a < NF; a++)
            s_vb.b[a] = s_ib.b[a] = nil;
        s_vb.p = s_ib.p = NULL;
        s_ds_set = nil;
        s_b.tex = nil;
        s_white = s_colour = s_depth = s_shown = nil;
        s_clear_colour = s_clear_depth = s_sized = s_w = s_h = 0;
        s_layer = nil;
        s_sent = nil;
        s_taken = s_away = 0;
        s_lib = nil;
        s_q = nil;
        s_dev = nil;
    }
}

const char *rdr_name(void) { return "Metal"; }

/* ---- textures -------------------------------------------------------------------------------------- */
static Ff7RdrTexture *texture_of(uint32_t id)
{
    return id && id < s_tex_cap ? s_tex[id] : nil;
}

/* t under tid, or under a new one when tid names no texture */
static uint32_t texture_set(uint32_t tid, id<MTLTexture> t)
{
    Ff7RdrTexture *x;
    if (!t)
        return 0;
    if (!texture_of(tid)) {
        if (s_nfree) {
            tid = s_free[--s_nfree];
        } else {
            tid = s_tex_next++;
            if (tid >= s_tex_cap) {
                uint32_t cap = s_tex_cap ? s_tex_cap * 2 : 1024;
                Ff7RdrTexture *__strong *p = (Ff7RdrTexture *__strong *)calloc(cap, sizeof *p);
                if (!p)
                    abort();
                if (s_tex)
                    memcpy((void *)p, (void *)s_tex, s_tex_cap * sizeof *p);
                free((void *)s_tex);
                s_tex = p;
                s_tex_cap = cap;
            }
        }
    }
    x = [Ff7RdrTexture new];
    x->t = t;
    s_tex[tid] = x;
    return tid;
}

static id<MTLTexture> new_texture(int w, int h)
{
    MTLTextureDescriptor *d;
    if (w <= 0 || h <= 0 || w > SIZE_MAX_PX || h > SIZE_MAX_PX) {
        fprintf(stderr, "rdr: metal: a texture of %d x %d\n", w, h);
        return nil;
    }
    d = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:TARGET_FORMAT width:(NSUInteger)w
                                                          height:(NSUInteger)h mipmapped:NO];
    d.usage = MTLTextureUsageShaderRead;
    return [s_dev newTextureWithDescriptor:d];
}

/* always a new Metal texture: draws already made keep the old one */
static uint32_t texture_whole(uint32_t tid, const uint8_t *rgba, int w, int h, int stride)
{
    @autoreleasepool {
        id<MTLTexture> t = new_texture(w, h);
        if (!t)
            return 0;
        [t replaceRegion:MTLRegionMake2D(0, 0, (NSUInteger)w, (NSUInteger)h) mipmapLevel:0
               withBytes:rgba bytesPerRow:(NSUInteger)stride];
        return texture_set(tid, t);
    }
}

uint32_t rdr_texture(uint32_t id, const uint8_t *rgba, int w, int h)
{
    return s_dev ? texture_whole(id, rgba, w, h, w * 4) : 0;
}

/* stride: bytes from one row of rgba to the next; 0: rows follow one another */
void rdr_texture_part(uint32_t tid, const uint8_t *rgba, int x, int y, int w, int h, int stride)
{
    Ff7RdrTexture *o = texture_of(tid);
    int tw, th, row;
    if (!o)
        return;
    if (!stride)
        stride = w * 4;
    tw = (int)o->t.width;
    th = (int)o->t.height;
    if (x < 0) {
        rgba -= (ptrdiff_t)x * 4;
        w += x;
        x = 0;
    }
    if (y < 0) {
        rgba -= (ptrdiff_t)y * stride;
        h += y;
        y = 0;
    }
    if (w > tw - x) w = tw - x;
    if (h > th - y) h = th - y;
    if (w <= 0 || h <= 0)
        return;
    if (w == tw && h == th) {
        texture_whole(tid, rgba, w, h, stride);
        return;
    }
    @autoreleasepool {
        NSUInteger line = (NSUInteger)w * 4, size = line * (NSUInteger)h;
        id<MTLBuffer> b = [s_dev newBufferWithLength:size options:MTLResourceStorageModeShared];
        id<MTLBlitCommandEncoder> e;
        char *p = (char *)[b contents];
        if (!b)
            return;
        for (row = 0; row < h; row++)
            memcpy(p + (size_t)row * line, rgba + (ptrdiff_t)row * stride, line);
        /* this frame's draws have read it: after them. Else before the frame, which leaves the
         * drawing pass in one piece */
        e = o->used == s_frame ? frame_blit() : upload_blit();
        [e copyFromBuffer:b sourceOffset:0 sourceBytesPerRow:line sourceBytesPerImage:size
               sourceSize:MTLSizeMake((NSUInteger)w, (NSUInteger)h, 1)
                toTexture:o->t destinationSlice:0 destinationLevel:0
        destinationOrigin:MTLOriginMake((NSUInteger)x, (NSUInteger)y, 0)];
        if (e == s_up_enc && (s_up_bytes += size) > UPLOAD_MAX)
            upload_commit();                  /* (a long load without a frame) */
    }
}

void rdr_texture_free(uint32_t id)
{
    if (!texture_of(id))
        return;
    s_tex[id] = nil;
    if (s_nfree == s_free_cap) {
        s_free_cap = s_free_cap ? s_free_cap * 2 : 1024;
        s_free = (uint32_t *)realloc(s_free, s_free_cap * sizeof *s_free);
        if (!s_free)
            abort();
    }
    s_free[s_nfree++] = id;
}

/* ---- drawing ----------------------------------------------------------------------------------------- */
/* a scissor within the target; 0 when nothing is left of it */
static int scissor(const int32_t in[4], int out[4])
{
    out[0] = clampi(in[0], 0, s_w);
    out[1] = clampi(in[1], 0, s_h);
    out[2] = clampi(in[2], 0, s_w);
    out[3] = clampi(in[3], 0, s_h);
    return out[0] < out[2] && out[1] < out[3];
}

static void bind_scissor(const int sc[4])
{
    if (memcmp(s_bound.sc, sc, sizeof s_bound.sc)) {
        memcpy(s_bound.sc, sc, sizeof s_bound.sc);
        [s_enc setScissorRect:(MTLScissorRect){ (NSUInteger)sc[0], (NSUInteger)sc[1],
                                                (NSUInteger)(sc[2] - sc[0]), (NSUInteger)(sc[3] - sc[1]) }];
    }
}

/* the gathered draw, encoded: what changed is bound, then it is drawn */
static void flush(void)
{
    static const MTLPrimitiveType k_prim[3] = { MTLPrimitiveTypeTriangle, MTLPrimitiveTypeLine,
                                                MTLPrimitiveTypePoint };
    const rdr_state *s = &s_b.st;
    id<MTLRenderPipelineState> pipe;
    id<MTLDepthStencilState> ds;
    id<MTLSamplerState> samp;
    int sc[4], cull;
    float u[12] = { 0 };                      /* the shader's struct U */
    if (!s_b.count)
        return;
    pass_open();                              /* (open already whenever something was gathered) */
    pipe = draw_pipeline(s->blend <= RDR_BLEND_ALPHA ? s->blend : RDR_BLEND_NONE, s->alpha_test != 0, s->fog != 0);
    ds = s_ds[s->depth_test != 0][s->depth_write != 0];
    samp = s_samp[s->linear != 0][s->clamp != 0];
    if (s_bound.pipe != pipe)
        [s_enc setRenderPipelineState:s_bound.pipe = pipe];
    if (s_bound.ds != ds)
        [s_enc setDepthStencilState:s_bound.ds = ds];
    if (s_bound.samp != samp)
        [s_enc setFragmentSamplerState:s_bound.samp = samp atIndex:0];
    if (s_bound.tex != s_b.tex)
        [s_enc setFragmentTexture:s_bound.tex = s_b.tex atIndex:0];
    if (s_bound.vb != s_vb.b[s_slot])
        [s_enc setVertexBuffer:s_bound.vb = s_vb.b[s_slot] offset:0 atIndex:0];
    cull = s->cull;
    if (s_bound.cull != cull) {
        s_bound.cull = cull;
        [s_enc setCullMode:cull == RDR_CULL_FRONT ? MTLCullModeFront
                         : cull == RDR_CULL_BACK ? MTLCullModeBack : MTLCullModeNone];
    }
    if (s_bound.fill != (s->wireframe != 0)) {
        s_bound.fill = s->wireframe != 0;
        [s_enc setTriangleFillMode:s_bound.fill ? MTLTriangleFillModeLines : MTLTriangleFillModeFill];
    }
    u[0] = s->fog ? s->fog_rgb[0] / 255.0f : 0;
    u[1] = s->fog ? s->fog_rgb[1] / 255.0f : 0;
    u[2] = s->fog ? s->fog_rgb[2] / 255.0f : 0;
    /* a hair over, so that an alpha equal to it is not kept by a rounding in the last bit */
    u[3] = s->alpha_test ? s->alpha_ref / 255.0f + 1.0f / 65536 : 0;
    u[4] = s->film;
    u[5] = s->film_w;
    u[6] = s->film_h;
    memcpy(u + 8, s->film_at, sizeof s->film_at);
    if (!s_bound.has_u || memcmp(s_bound.u, u, sizeof u)) {
        memcpy(s_bound.u, u, sizeof u);
        s_bound.has_u = 1;
        [s_enc setFragmentBytes:u length:sizeof u atIndex:0];
    }
    scissor(&s->sx0, sc);                     /* (not empty: rdr_draw looked) */
    bind_scissor(sc);
    if (s_b.indexed)
        [s_enc drawIndexedPrimitives:k_prim[s_b.prim] indexCount:s_b.count indexType:MTLIndexTypeUInt32
                         indexBuffer:s_ib.b[s_slot] indexBufferOffset:s_b.first * sizeof(uint32_t)];
    else
        [s_enc drawPrimitives:k_prim[s_b.prim] vertexStart:s_b.first vertexCount:s_b.count];
    s_b.count = 0;
    s_stat_draws++;
}

/* room for bytes more. A larger buffer when this one is full: what is encoded holds the old one */
static void room(growing *g, size_t bytes)
{
    size_t have = g->b[s_slot].length;
    if (g->used + bytes > have) {
        flush();
        g->b[s_slot] = [s_dev newBufferWithLength:have * 2 > bytes ? have * 2 : bytes * 2
                                          options:MTLResourceStorageModeShared];
        if (!g->b[s_slot]) {
            fprintf(stderr, "rdr: metal: no memory for a frame's vertices\n");
            abort();
        }
        g->p = (char *)[g->b[s_slot] contents];
        g->used = 0;
    }
}

void rdr_draw(const rdr_state *s, int prim, const rdr_vertex *v, int nv, const uint32_t *index, int n)
{
    static const int k_step[3] = { 3, 2, 1 };
    Ff7RdrTexture *x;
    id<MTLTexture> t;
    int sc[4], i;
    if (!s_dev || s_away || prim < RDR_TRIANGLES || prim > RDR_POINTS)
        return;
    n -= n % k_step[prim];                    /* whole ones only: the next draw may join this one */
    if (n <= 0 || nv <= 0 || !scissor(&s->sx0, sc))
        return;
    if (!index)
        nv = n;
    pass_open();
    room(&s_vb, (size_t)nv * sizeof *v);
    if (index)
        room(&s_ib, (size_t)n * sizeof *index);
    x = texture_of(s->texture);
    t = x ? x->t : s_white;
    if (x)
        x->used = s_frame;
    if (!s_b.count || prim != s_b.prim || (index != NULL) != s_b.indexed || t != s_b.tex ||
        memcmp(s, &s_b.st, sizeof *s)) {
        flush();
        s_b.st = *s;
        s_b.tex = t;
        s_b.prim = prim;
        s_b.indexed = index != NULL;
        s_b.first = index ? s_ib.used / sizeof *index : s_vb.used / sizeof *v;
    }
    if (index) {
        uint32_t *to = (uint32_t *)(void *)(s_ib.p + s_ib.used), base = (uint32_t)(s_vb.used / sizeof *v);
        for (i = 0; i < n; i++)
            to[i] = index[i] + base;
        s_ib.used += (size_t)n * sizeof *index;
    }
    memcpy(s_vb.p + s_vb.used, v, (size_t)nv * sizeof *v);
    s_vb.used += (size_t)nv * sizeof *v;
    s_b.count += (NSUInteger)n;
    s_stat_calls++;
    s_stat_vertices += (unsigned long)nv;
}

void rdr_clear(const float rgba[4], int colour, int depth, const int32_t sc_in[4])
{
    int32_t whole[4] = { 0, 0, s_w, s_h };
    int sc[4];
    float c[4] = { 0, 0, 0, 1 };              /* the target stays opaque */
    if (!s_dev || s_away || (!colour && !depth) || !scissor(sc_in ? sc_in : whole, sc))
        return;
    if (colour)
        memcpy(c, rgba, 3 * sizeof *c);
    if (!s_enc && sc[0] == 0 && sc[1] == 0 && sc[2] == s_w && sc[3] == s_h) {
        if (colour) {
            s_clear_colour = 1;
            memcpy(s_clear_rgb, c, sizeof s_clear_rgb);
        }
        if (depth)
            s_clear_depth = 1;
        return;
    }
    pass_open();
    flush();
    [s_enc setRenderPipelineState:s_clear_pipe[colour != 0]];
    [s_enc setDepthStencilState:depth ? s_ds_set : s_ds[0][0]];
    [s_enc setCullMode:MTLCullModeNone];
    [s_enc setTriangleFillMode:MTLTriangleFillModeFill];
    [s_enc setFragmentBytes:c length:sizeof c atIndex:0];
    bind_scissor(sc);
    [s_enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
    s_bound.pipe = s_bound.ds = nil;
    s_bound.cull = s_bound.fill = -1;
    s_bound.has_u = 0;
}

/* ---- frames ---------------------------------------------------------------------------------------------- */
void rdr_begin(void)
{
    if (!s_dev)
        return;
    if (s_layer && !s_taken) {
        s_taken = 1;
        s_away = host_window_take() == NULL;
        if (s_away)
            return;
    }
    if (!s_sized && !s_cb)
        fit();
    s_sized = 0;
    frame();
}

uint32_t rdr_grab(uint32_t id)
{
    Ff7RdrTexture *x;
    if (!s_dev)
        return 0;
    @autoreleasepool {
        if (s_clear_colour && !s_away)        /* the picture is a clear not yet done */
            pass_open();
        x = texture_of(id);
        if (s_away)                           /* the frame is not drawn: what was in it stays */
            return x ? id : texture_set(id, new_texture(s_w, s_h));
        if (!x || (int)x->t.width != s_w || (int)x->t.height != s_h) {
            id = texture_set(id, new_texture(s_w, s_h));
            x = texture_of(id);
            if (!x)
                return 0;
        }
        [frame_blit() copyFromTexture:s_colour sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0, 0, 0)
                           sourceSize:MTLSizeMake((NSUInteger)s_w, (NSUInteger)s_h, 1)
                            toTexture:x->t destinationSlice:0 destinationLevel:0
                    destinationOrigin:MTLOriginMake(0, 0, 0)];
        x->used = s_frame;
    }
    return id;                                /* the next draw opens a pass that keeps colour and depth */
}

static void stats(void)
{
    static double t0;
    static unsigned long frames;
    double now = CACurrentMediaTime();
    frames++;
    if (t0 == 0 || now - t0 >= 1) {
        int shown = __atomic_exchange_n(&s_stat_shown, 0, __ATOMIC_RELAXED);
        int us = __atomic_exchange_n(&s_stat_wait_us, 0, __ATOMIC_RELAXED);
        if (t0 != 0)
            fprintf(stderr, "rdr: %d x %d, %lu frames, %d shown in %.3f s, %.1f ms from input to display; a frame: %lu draws from %lu, %lu vertices\n",
                    s_w, s_h, frames, shown, now - t0, shown ? us / 1000.0 / shown : 0.0, s_stat_draws / frames,
                    s_stat_calls / frames, s_stat_vertices / frames);
        t0 = now;
        frames = s_stat_draws = s_stat_calls = s_stat_vertices = 0;
    }
}

/* the window given back, one that is gone only when the graphics card has done all it was given */
static void give(void)
{
    if (s_away)
        [s_sent waitUntilCompleted];
    s_away = 0;
    if (s_taken) {
        s_taken = 0;
        host_window_give();
    }
}

static double s_from;                          /* when the player's input for it was read */

void rdr_wait(void)
{
    if (s_layer && s_vsync && !s_next && !s_away && host_window_visible())
        @autoreleasepool {
            s_next = [s_layer nextDrawable];
        }
}

void rdr_looked(void) { s_from = CACurrentMediaTime(); }

int rdr_shown(uint64_t *ago, uint64_t *age)
{
    static double before;
    const double old = atomic_load(&s_seen_age), at = atomic_load(&s_seen_at), now = CACurrentMediaTime();
    if (at == before || old != atomic_load(&s_seen_age) || now < at || old < 0)
        return 0;                              /* (the next is just being told) */
    before = at;
    *ago = (uint64_t)((now - at) * 1e9);
    *age = (uint64_t)(old * 1e9);
    return 1;
}

void rdr_present(void)
{
    static double last;
    int waited = 0;
    if (!s_dev)
        return;
    if (s_away) {
        give();
        s_sized = 0;
        usleep(1000000 / 60);
        return;
    }
    @autoreleasepool {
        id<CAMetalDrawable> dr = nil;
        if (s_clear_colour || s_clear_depth)
            pass_open();
        encoders_end();
        /* a window that cannot be seen gets no refresh, and its next drawable would hold the game
         * for up to a second: its frame is drawn but not shown */
        if (s_layer && host_window_visible())
            dr = s_next && (int)s_next.texture.width == s_w && (int)s_next.texture.height == s_h
                     ? s_next : [s_layer nextDrawable];         /* (the window has another size now) */
        s_next = nil;
        if (dr) {
            copy_picture(s_colour, dr.texture, 1);
#if !TARGET_OS_SIMULATOR                      /* (which does not tell) */
            double from = s_from;
            [dr addPresentedHandler:^(id<MTLDrawable> d) {
                if (d.presentedTime > 0 && from > 0) {         /* (the first frames come before any look) */
                    atomic_store(&s_seen_age, d.presentedTime - from);
                    atomic_store(&s_seen_at, d.presentedTime);
                    __atomic_add_fetch(&s_stat_shown, 1, __ATOMIC_RELAXED);
                    __atomic_add_fetch(&s_stat_wait_us, (int)((d.presentedTime - from) * 1e6), __ATOMIC_RELAXED);
                }
            }];
#endif
            [frame() presentDrawable:dr];
            waited = 1;
        }
        frame();
        upload_commit();                      /* before the frame that draws with them */
        [s_cb commit];
        s_sent = s_cb;
        s_cb = nil;
        s_b.tex = nil;
        s_shown = s_colour;
        s_frame++;
        s_sized = 0;
    }
    give();
    if (s_layer && s_vsync && !waited) {      /* no display to wait for: about its pace all the same */
        double left = last + 1.0 / 60 - CACurrentMediaTime();
        if (left > 0 && left <= 1.0 / 60)
            usleep((useconds_t)(left * 1e6));
    }
    last = CACurrentMediaTime();
    if (s_stats)
        stats();
}

/* a command buffer of its own, sent before the frame now being made: it sees the last one presented */
int rdr_read(uint8_t *rgba, int w, int h)
{
    if (!s_dev || !s_shown || w != (int)s_shown.width || h != (int)s_shown.height)
        return 0;
    @autoreleasepool {
        NSUInteger line = (NSUInteger)w * 4, size = line * (NSUInteger)h;
        id<MTLBuffer> b = [s_dev newBufferWithLength:size options:MTLResourceStorageModeShared];
        id<MTLCommandBuffer> cb = [s_q commandBuffer];
        id<MTLBlitCommandEncoder> e = [cb blitCommandEncoder];
        if (!b) {
            [e endEncoding];
            return 0;
        }
        [e copyFromTexture:s_shown sourceSlice:0 sourceLevel:0 sourceOrigin:MTLOriginMake(0, 0, 0)
                sourceSize:MTLSizeMake((NSUInteger)w, (NSUInteger)h, 1) toBuffer:b destinationOffset:0
    destinationBytesPerRow:line destinationBytesPerImage:size];
        [e endEncoding];
        [cb commit];
        [cb waitUntilCompleted];
        if (cb.status != MTLCommandBufferStatusCompleted)
            return 0;
        memcpy(rgba, [b contents], size);
    }
    return 1;
}
