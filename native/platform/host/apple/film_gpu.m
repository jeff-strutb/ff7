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
    id<MTLBuffer> input, output;
    MPSGraphTensorDataDictionary *feeds, *results;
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

/* iOS ends a program that takes more memory than it may. A net was seen to need eight times one layer's numbers. */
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
                executionDescriptor:nil];
    id<MTLCommandBuffer> last = c.rootCommandBuffer;
    [last commit];
    [last waitUntilCompleted];
    if (last.status == MTLCommandBufferStatusCompleted)
        return 1;
    NSLog(@"Film GPU execution failed: %@", last.error);
    return 0;
}

const float *film_gpu_run(void *model)
{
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
                return film_run(g) ? g->output.contents : NULL;
            } @finally {
                host_gpu_give();
            }
#else
            return film_run(g) ? g->output.contents : NULL;
#endif
        } @catch (NSException *error) {
            NSLog(@"Film GPU execution failed: %@", error.reason);
            return NULL;
        }
    }
}

void *film_gpu_new(const char *path, int w, int h, unsigned expected, float **input)
{
    @autoreleasepool {
        @try {
            size_t length;
            const unsigned char *bytes = film_builtin(expected, &length);
            NSData *data = path ? [NSData dataWithContentsOfFile:[NSString stringWithUTF8String:path]]
                                : [NSData dataWithBytesNoCopy:(void *)bytes length:length freeWhenDone:NO];
            if (data.length < 8 || memcmp(data.bytes, "FF7Y", 4)) return NULL;
            uint32_t width;
            memcpy(&width, (const char *)data.bytes + 4, 4);
            if (expected && width != expected) return NULL;
            if (width != 16 && width != 24 && width != 32 && width != 48 && width != 64 &&
                width != 96 && width != 128 && width != 160 && width != 192) return NULL;
            NSUInteger count = 9*width*(4+5*width+24) + 6*width+24;
            if (data.length != 8+count*sizeof(float)) return NULL;
            id<MTLDevice> device = MTLCreateSystemDefaultDevice();
            if (!device || !film_can(device) || !film_fits(w,h,width)) return NULL;
            FilmGraph *g = [FilmGraph new];
            g->queue = [device newCommandQueue];
            g->input = [device newBufferWithLength:w*h*4*sizeof(float) options:MTLResourceStorageModeShared];
            g->output = [device newBufferWithLength:w*h*24*sizeof(float) options:MTLResourceStorageModeShared];
            if (!g->queue || !g->input || !g->output) return NULL;
            MPSGraph *graph = g->graph = [MPSGraph new];
            MPSGraphConvolution2DOpDescriptor *desc =
                [MPSGraphConvolution2DOpDescriptor descriptorWithStrideInX:1 strideInY:1
                    dilationRateInX:1 dilationRateInY:1 groups:1 paddingLeft:1 paddingRight:1
                    paddingTop:1 paddingBottom:1 paddingStyle:MPSGraphPaddingStyleExplicit
                    dataLayout:MPSGraphTensorNamedDataLayoutNHWC weightsLayout:MPSGraphTensorNamedDataLayoutHWIO];
            MPSGraphTensor *x = [graph placeholderWithShape:@[@1,@(h),@(w),@4] dataType:MPSDataTypeFloat32 name:nil];
            MPSGraphTensor *t = x, *skip = nil;
            NSUInteger offset = 8;
            for (int layer = 0; layer < 7; layer++) {
                NSUInteger ci = layer ? width : 4, co = layer == 6 ? 24 : width;
                NSUInteger size = 9*ci*co*sizeof(float);
                MPSGraphTensor *weights = [graph constantWithData:[data subdataWithRange:NSMakeRange(offset,size)]
                    shape:@[@3,@3,@(ci),@(co)] dataType:MPSDataTypeFloat32];
                offset += size;
                MPSGraphTensor *bias = [graph constantWithData:[data subdataWithRange:NSMakeRange(offset,4*co)]
                    shape:@[@(co)] dataType:MPSDataTypeFloat32];
                offset += 4*co;
                t = [graph convolution2DWithSourceTensor:t weightsTensor:weights descriptor:desc name:nil];
                t = [graph additionWithPrimaryTensor:t secondaryTensor:bias name:nil];
                if (!layer) skip = t;
                else if (layer < 5) t = [graph reLUWithTensor:t name:nil];
                else if (layer == 5) t = [graph additionWithPrimaryTensor:t secondaryTensor:skip name:nil];
            }
            g->feeds = @{x:[[MPSGraphTensorData alloc] initWithMTLBuffer:g->input shape:x.shape dataType:MPSDataTypeFloat32]};
            g->results = @{t:[[MPSGraphTensorData alloc] initWithMTLBuffer:g->output shape:t.shape dataType:MPSDataTypeFloat32]};
            /* Compile during movie setup so the first enhanced frame does not stall playback. */
            if (!film_gpu_run((__bridge void *)g)) return NULL;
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
            g->queue = source->queue;
            id<MTLDevice> device = g->queue.device;
            g->input = [device newBufferWithLength:source->input.length options:MTLResourceStorageModeShared];
            g->output = [device newBufferWithLength:source->output.length options:MTLResourceStorageModeShared];
            if (!g->input || !g->output) return NULL;
            MPSGraphTensor *x = source->feeds.allKeys.firstObject;
            MPSGraphTensor *t = source->results.allKeys.firstObject;
            g->feeds = @{x:[[MPSGraphTensorData alloc] initWithMTLBuffer:g->input shape:x.shape dataType:MPSDataTypeFloat32]};
            g->results = @{t:[[MPSGraphTensorData alloc] initWithMTLBuffer:g->output shape:t.shape dataType:MPSDataTypeFloat32]};
            *input = g->input.contents;
            return (__bridge_retained void *)g;
        } @catch (NSException *error) {
            NSLog(@"Film GPU buffers unavailable: %@", error.reason);
            return NULL;
        }
    }
}

void film_gpu_free(void *model)
{
    if (model) CFRelease(model);
}
