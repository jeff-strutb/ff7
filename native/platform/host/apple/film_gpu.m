#import <MetalPerformanceShadersGraph/MetalPerformanceShadersGraph.h>
#include "../../movie/film_gpu.h"
#include "../host.h"
#if HOST_PHONE
#include <os/proc.h>
#endif

@interface FilmGraph : NSObject {
@public
    MPSGraph *graph;
    id<MTLCommandQueue> queue;
    id<MTLBuffer> input, output, colour;         /* colour: the full net's alone */
    MPSGraphTensor *in, *made, *made_colour;
    MPSGraphExecutionDescriptor *how;
    MPSGraphTensorDataDictionary *feeds, *results;
    unsigned inputs;
}
@end
@implementation FilmGraph
@end

/* The graph ends the program on a device it does not know, past any @catch. The Simulator's is one, whatever
 * MPSSupportsMTLDevice says. A phone older than the A11 would be far too slow as well. */
static int film_can(id<MTLDevice> device)
{
#if HOST_PHONE
    if (![device supportsFamily:MTLGPUFamilyApple4]) return 0;
#endif
    return MPSSupportsMTLDevice(device);
}

/* iOS ends a program that takes more memory than it may. The light net was seen to need eight times one
 * layer's numbers, the full one fifteen times. */
enum { FULL_NEEDS = 20 };
static int film_fits(NSUInteger w, NSUInteger h, NSUInteger width, int full)
{
#if HOST_PHONE && !TARGET_OS_SIMULATOR
    return os_proc_available_memory() > (full ? FULL_NEEDS : 12)*w*h*width*sizeof(float);
#else
    (void)w; (void)h; (void)width; (void)full;
    return 1;
#endif
}

/* 0: the graphics device did not do it. The graph's own run does not say so. */
static int film_run(FilmGraph *g)
{
    MPSCommandBuffer *c = [MPSCommandBuffer commandBufferFromCommandQueue:g->queue];
    [g->graph encodeToCommandBuffer:c feeds:g->feeds targetOperations:nil resultsDictionary:g->results
                executionDescriptor:g->how];
    id<MTLCommandBuffer> last = c.rootCommandBuffer;
    [last commit];
    [last waitUntilCompleted];
    if (last.status == MTLCommandBufferStatusCompleted)
        return 1;
    NSLog(@"Film GPU execution failed: %@", last.error);
    return 0;
}

static const float *film_made(FilmGraph *g, const float **colour)
{
    if (!film_run(g))
        return NULL;
    *colour = g->colour ? g->colour.contents : NULL;
    return g->output.contents;
}

const float *film_gpu_run(void *model, const float **colour)
{
    *colour = NULL;
    @autoreleasepool {
        FilmGraph *g = (__bridge FilmGraph *)model;
#ifdef FILM_TEST_TIMING                  /* the graphics device gives up at the so-many-th piece of work */
        static int runs;
        const char *e = getenv("FILM_FAIL_AT");
        if (e && ++runs >= atoi(e)) return NULL;
#endif
        @try {
#if HOST_PHONE
            if (!host_gpu_take()) return NULL;
            @try {
                return film_made(g, colour);
            } @finally {
                host_gpu_give();
            }
#else
            return film_made(g, colour);
#endif
        } @catch (NSException *error) {
            NSLog(@"Film GPU execution failed: %@", error.reason);
            return NULL;
        }
    }
}

/* ---- the nets ---- */
/* Without this the compiler tries the neural engine for a net in half precision, and complains at every film. */
static MPSGraphExecutionDescriptor *gpu_alone(void)
{
    if (@available(macOS 12.3, iOS 15.4, *)) {
        MPSGraphExecutionDescriptor *how = [MPSGraphExecutionDescriptor new];
        MPSGraphCompilationDescriptor *compile = [MPSGraphCompilationDescriptor new];
        compile.optimizationLevel = MPSGraphOptimizationLevel0;
        how.compilationDescriptor = compile;
        return how;
    }
    return nil;
}

typedef struct net_reader {
    MPSGraph *graph;
    NSData *data;
    size_t at;
    film_shape shape;
    int layer;                           /* the next */
    MPSDataType kind;                    /* the full net is a quarter quicker in half precision, and its pictures are the same */
} net_reader;

static MPSGraphTensor *constant(net_reader *r, NSUInteger size, MPSShape *shape)
{
    NSData *data = [r->data subdataWithRange:NSMakeRange(r->at,size)];
    r->at += size;
    if (r->kind == MPSDataTypeFloat16) {
        NSMutableData *half = [NSMutableData dataWithLength:size/2];
        const float *from = data.bytes;
        __fp16 *to = half.mutableBytes;
        for (NSUInteger i = 0; i < size/4; i++)
            to[i] = (__fp16)from[i];
        data = half;
    }
    return [r->graph constantWithData:data shape:shape dataType:r->kind];
}

static MPSGraphTensor *next_layer(net_reader *r, MPSGraphTensor *from)
{
    film_part l = film_layer(&r->shape, r->layer++);
    NSUInteger size = l.side*l.side*l.in*l.out*sizeof(float), round = l.side/2;
    MPSGraphConvolution2DOpDescriptor *desc =
        [MPSGraphConvolution2DOpDescriptor descriptorWithStrideInX:1 strideInY:1
            dilationRateInX:1 dilationRateInY:1 groups:1 paddingLeft:round paddingRight:round
            paddingTop:round paddingBottom:round paddingStyle:MPSGraphPaddingStyleExplicit
            dataLayout:MPSGraphTensorNamedDataLayoutNHWC weightsLayout:MPSGraphTensorNamedDataLayoutHWIO];
    MPSGraphTensor *weights = constant(r, size, @[@(l.side),@(l.side),@(l.in),@(l.out)]);
    MPSGraphTensor *bias = constant(r, l.out*sizeof(float), @[@(l.out)]);
    MPSGraphTensor *t = [r->graph convolution2DWithSourceTensor:from weightsTensor:weights descriptor:desc name:nil];
    return [r->graph additionWithPrimaryTensor:t secondaryTensor:bias name:nil];
}

static MPSGraphTensor *sum(MPSGraph *graph, MPSGraphTensor *a, MPSGraphTensor *b)
{
    return [graph additionWithPrimaryTensor:a secondaryTensor:b name:nil];
}
static MPSGraphTensor *leaky(MPSGraph *graph, MPSGraphTensor *a) { return [graph leakyReLUWithTensor:a alpha:0.1 name:nil]; }
static MPSGraphTensor *larger(MPSGraph *graph, MPSGraphTensor *a, int w, int h)
{
    return [graph resizeTensor:a size:@[@(h),@(w)] mode:MPSGraphResizeBilinear centerResult:YES alignCorners:NO
                        layout:MPSGraphTensorNamedDataLayoutNHWC name:nil];
}
/* the numbers of a point from first on, side by side as the dots that take its place */
static MPSGraphTensor *spread(MPSGraph *graph, MPSGraphTensor *a, int first, int count, int times)
{
    return [graph depthToSpace2DTensor:[graph sliceTensor:a dimension:3 start:first length:count name:nil]
                             widthAxis:2 heightAxis:1 depthAxis:3 blockSize:times usePixelShuffleOrder:NO name:nil];
}

/* the whole of a net (film_gpu.h); shaders/film.hlsl is the same for the other systems */
static void build(FilmGraph *g, net_reader *r, int w, int h)
{
    MPSGraph *graph = g->graph;
    MPSGraphTensor *in = r->kind == MPSDataTypeFloat32 ? g->in : [graph castTensor:g->in toType:r->kind name:@"in"];
    MPSGraphTensor *t = in, *skip = nil;
    for (int layer = 0; layer <= FILM_SOFT; layer++) {
        if (layer == FILM_SOFT && r->shape.mid) skip = t;
        t = next_layer(r, t);
        if (!layer) skip = t;
        else if (layer < 5) t = [graph reLUWithTensor:t name:nil];
        else if (layer == 5) t = sum(graph, t, skip);
    }
    g->made = t;
    if (!r->shape.mid)
        return;
    MPSGraphTensor *light = spread(graph, t, 0, 16, 4);
    MPSGraphTensor *colour = sum(graph, larger(graph, [graph sliceTensor:in dimension:3 start:2 length:2 name:nil], 2*w, 2*h),
                                 spread(graph, t, 16, 8, 2));
    MPSGraphPooling2DOpDescriptor *two = [MPSGraphPooling2DOpDescriptor descriptorWithKernelWidth:2 kernelHeight:2
        strideInX:2 strideInY:2 paddingStyle:MPSGraphPaddingStyleTF_VALID dataLayout:MPSGraphTensorNamedDataLayoutNHWC];
    MPSGraphTensor *half = [graph avgPooling2DWithSourceTensor:light descriptor:two name:nil];
    t = larger(graph, next_layer(r, leaky(graph, skip)), 2*w, 2*h);
    MPSGraphTensor *one = leaky(graph, next_layer(r, [graph concatTensors:@[t,half,colour] dimension:3 name:nil]));
    MPSGraphTensor *mid = sum(graph, one, leaky(graph, next_layer(r, one)));
    t = larger(graph, next_layer(r, mid), 4*w, 4*h);
    g->made_colour = [graph castTensor:sum(graph, colour, next_layer(r, mid)) toType:MPSDataTypeFloat32 name:@"colour"];
    one = leaky(graph, next_layer(r, [graph concatTensors:@[t,light] dimension:3 name:nil]));
    t = sum(graph, one, leaky(graph, next_layer(r, one)));
    g->made = [graph castTensor:sum(graph, light, next_layer(r, t)) toType:MPSDataTypeFloat32 name:@"light"];
}

static MPSGraphTensorData *bound(id<MTLBuffer> buffer, MPSGraphTensor *t)
{
    return [[MPSGraphTensorData alloc] initWithMTLBuffer:buffer shape:t.shape dataType:MPSDataTypeFloat32];
}

static size_t bytes_of(MPSGraphTensor *t)
{
    size_t bytes = sizeof(float);
    for (NSNumber *n in t.shape)
        bytes *= n.unsignedIntegerValue;
    return bytes;
}

/* a decoder's own buffers */
static int bind(FilmGraph *g)
{
    id<MTLDevice> device = g->queue.device;
    g->input = [device newBufferWithLength:bytes_of(g->in) options:MTLResourceStorageModeShared];
    g->output = [device newBufferWithLength:bytes_of(g->made) options:MTLResourceStorageModeShared];
    if (g->made_colour)
        g->colour = [device newBufferWithLength:bytes_of(g->made_colour) options:MTLResourceStorageModeShared];
    if (!g->input || !g->output || (g->made_colour && !g->colour))
        return 0;
    g->feeds = @{g->in:bound(g->input, g->in)};
    g->results = g->colour ? @{g->made:bound(g->output, g->made), g->made_colour:bound(g->colour, g->made_colour)}
                           : @{g->made:bound(g->output, g->made)};
    return 1;
}

void *film_gpu_new(const char *path, int w, int h, int quality, float **input)
{
    @autoreleasepool {
        @try {
            size_t length;
            const float *colour;
            const unsigned char *bytes = film_builtin(quality, &length);
            NSData *data = path ? [NSData dataWithContentsOfFile:[NSString stringWithUTF8String:path]]
                                : [NSData dataWithBytesNoCopy:(void *)bytes length:length freeWhenDone:NO];
            film_shape shape;
            size_t head = data ? film_head(data.bytes, data.length, &shape) : 0;
            if (!head || (quality && quality != (shape.mid ? FILM_FULL : FILM_LIGHT))) return NULL;
            id<MTLDevice> device = MTLCreateSystemDefaultDevice();
            if (!device || !film_can(device) || !film_fits(w,h,shape.width,shape.mid != 0)) return NULL;
            FilmGraph *g = [FilmGraph new];
            g->inputs = shape.inputs;
            g->queue = [device newCommandQueue];
            g->graph = [MPSGraph new];
            g->how = gpu_alone();
            if (!g->queue) return NULL;
            g->in = [g->graph placeholderWithShape:@[@1,@(h),@(w),@(shape.inputs)] dataType:MPSDataTypeFloat32 name:nil];
            net_reader r = {g->graph, data, head, shape, 0, shape.mid ? MPSDataTypeFloat16 : MPSDataTypeFloat32};
            build(g, &r, w, h);
            /* Compile during movie setup so the first enhanced frame does not stall playback. */
            if (!bind(g) || !film_gpu_run((__bridge void *)g, &colour)) return NULL;
            *input = g->input.contents;
            return (__bridge_retained void *)g;
        } @catch (NSException *error) {
            NSLog(@"Film GPU setup failed: %@", error.reason);
            return NULL;
        }
    }
}

/* Share compiled operations across movie opens. Each decoder owns its buffers. */
void *film_gpu_instance(void *model, float **input)
{
    @autoreleasepool {
        @try {
            FilmGraph *source = (__bridge FilmGraph *)model;
            FilmGraph *g = [FilmGraph new];
            g->graph = source->graph;
            g->how = source->how;
            g->inputs = source->inputs;
            g->queue = source->queue;
            g->in = source->in;
            g->made = source->made;
            g->made_colour = source->made_colour;
            if (!bind(g)) return NULL;
            *input = g->input.contents;
            return (__bridge_retained void *)g;
        } @catch (NSException *error) {
            NSLog(@"Film GPU buffers unavailable: %@", error.reason);
            return NULL;
        }
    }
}

unsigned film_gpu_inputs(const void *model)
{
    return ((__bridge const FilmGraph *)model)->inputs;
}

void film_gpu_free(void *model)
{
    if (model) CFRelease(model);
}
