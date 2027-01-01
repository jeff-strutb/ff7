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
    int full;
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
 * layer's numbers, and the full one, in half precision, less. */
static int film_fits(NSUInteger w, NSUInteger h, NSUInteger width)
{
#if HOST_PHONE && !TARGET_OS_SIMULATOR
    return os_proc_available_memory() > 12*w*h*width*sizeof(float);
#else
    (void)w; (void)h; (void)width;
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
    unsigned layer;                      /* the next */
    MPSDataType kind;                    /* the full net goes in half precision: quicker, and its pictures are the same */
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

static MPSGraphTensor *sum(MPSGraph *graph, MPSGraphTensor *a, MPSGraphTensor *b)
{
    return [graph additionWithPrimaryTensor:a secondaryTensor:b name:nil];
}

static MPSGraphTensor *convolved(MPSGraph *graph, MPSGraphTensor *from, MPSGraphTensor *weights, NSUInteger round)
{
    MPSGraphConvolution2DOpDescriptor *desc =
        [MPSGraphConvolution2DOpDescriptor descriptorWithStrideInX:1 strideInY:1
            dilationRateInX:1 dilationRateInY:1 groups:1 paddingLeft:round paddingRight:round
            paddingTop:round paddingBottom:round paddingStyle:MPSGraphPaddingStyleExplicit
            dataLayout:MPSGraphTensorNamedDataLayoutNHWC weightsLayout:MPSGraphTensorNamedDataLayoutHWIO];
    return [graph convolution2DWithSourceTensor:from weightsTensor:weights descriptor:desc name:nil];
}

static MPSGraphTensor *next_layer(net_reader *r, MPSGraphTensor *from)
{
    film_part l = film_layer(&r->shape, r->layer++);
    MPSGraph *graph = r->graph;
    MPSGraphTensor *weights = constant(r, 9*l.in*l.out*sizeof(float), @[@3,@3,@(l.in),@(l.out)]);
    MPSGraphTensor *bias = constant(r, l.out*sizeof(float), @[@(l.out)]);
    MPSGraphTensor *t = sum(graph, convolved(graph, from, weights, 1), bias);
    if (!l.slopes)
        return t;
    MPSGraphTensor *slopes = constant(r, l.out*sizeof(float), @[@(l.out)]), *none = [graph constantWithScalar:0 dataType:r->kind];
    MPSGraphTensor *below = [graph minimumWithPrimaryTensor:t secondaryTensor:none name:nil];
    return sum(graph, [graph reLUWithTensor:t name:nil],
               [graph multiplicationWithPrimaryTensor:below secondaryTensor:slopes name:nil]);
}

/* each point's numbers times a table of from x to */
static MPSGraphTensor *turned(net_reader *r, MPSGraphTensor *a, const float *table, int from, int to)
{
    net_reader one = {r->graph, [NSData dataWithBytes:table length:(NSUInteger)(from*to)*sizeof(float)], 0, r->shape, 0, r->kind};
    return convolved(r->graph, a, constant(&one, one.data.length, @[@1,@1,@(from),@(to)]), 0);
}

/* the whole of a net (film_gpu.h); shaders/film.hlsl is the same for the other systems */
static void build(FilmGraph *g, net_reader *r, int w, int h)
{
    static const float light[] = {0.299f,0.587f,0.114f};                    /* of red, green and blue */
    static const float colour[] = {-0.299f/1.772f,0.701f/1.402f, -0.587f/1.772f,-0.587f/1.402f, 0.886f/1.772f,-0.114f/1.402f};
    const int last = (int)r->shape.layers-1;
    MPSGraph *graph = g->graph;
    MPSGraphTensor *t = g->in, *in, *skip = nil;
    if (!r->shape.full) {
        for (int layer = 0; layer <= last; layer++) {
            t = next_layer(r, t);
            if (!layer) skip = t;
            else if (layer < last-1) t = [graph reLUWithTensor:t name:nil];
            else if (layer == last-1) t = sum(graph, t, skip);
        }
        g->made = t;
        return;
    }
    in = t = [graph castTensor:[graph sliceTensor:g->in dimension:3 start:0 length:3 name:nil] toType:r->kind name:@"in"];
    for (int layer = 0; layer <= last; layer++)
        t = next_layer(r, t);
    t = [graph depthToSpace2DTensor:t widthAxis:2 heightAxis:1 depthAxis:3 blockSize:4 usePixelShuffleOrder:YES name:nil];
    t = sum(graph, t, [graph resizeTensor:in size:@[@(4*h),@(4*w)] mode:MPSGraphResizeNearest centerResult:YES alignCorners:NO
                                   layout:MPSGraphTensorNamedDataLayoutNHWC name:nil]);
    t = [graph clampWithTensor:t minValueTensor:[graph constantWithScalar:0 dataType:r->kind]
                maxValueTensor:[graph constantWithScalar:1 dataType:r->kind] name:nil];
    MPSGraphPooling2DOpDescriptor *two = [MPSGraphPooling2DOpDescriptor descriptorWithKernelWidth:2 kernelHeight:2
        strideInX:2 strideInY:2 paddingStyle:MPSGraphPaddingStyleTF_VALID dataLayout:MPSGraphTensorNamedDataLayoutNHWC];
    MPSGraphTensor *half = [graph avgPooling2DWithSourceTensor:t descriptor:two name:nil];
    g->made = [graph castTensor:turned(r, t, light, 3, 1) toType:MPSDataTypeFloat32 name:@"light"];
    g->made_colour = [graph castTensor:turned(r, half, colour, 3, 2) toType:MPSDataTypeFloat32 name:@"colour"];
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
            if (!head || (quality && quality != (shape.full ? FILM_FULL : FILM_LIGHT))) return NULL;
            id<MTLDevice> device = MTLCreateSystemDefaultDevice();
            if (!device || !film_can(device) || !film_fits(w,h,shape.width)) return NULL;
            FilmGraph *g = [FilmGraph new];
            g->full = (int)shape.full;
            g->queue = [device newCommandQueue];
            g->graph = [MPSGraph new];
            g->how = gpu_alone();
            if (!g->queue) return NULL;
            g->in = [g->graph placeholderWithShape:@[@1,@(h),@(w),@(FILM_INPUTS)] dataType:MPSDataTypeFloat32 name:nil];
            net_reader r = {g->graph, data, head, shape, 0, shape.full ? MPSDataTypeFloat16 : MPSDataTypeFloat32};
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
            g->full = source->full;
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

int film_gpu_full(const void *model)
{
    return ((__bridge const FilmGraph *)model)->full;
}

void film_gpu_free(void *model)
{
    if (model) CFRelease(model);
}
