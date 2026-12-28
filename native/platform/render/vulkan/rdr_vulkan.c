/* rdr_vulkan.c: the renderer interface (render/rdr.h) on Vulkan. Linux and Android first; it also
 * builds for Windows, and for macOS through MoltenVK.
 *
 * A frame is drawn into a colour target of the window's own size in pixels and copied, pixel for
 * pixel, into the swapchain's image. The target is ours and not the swapchain's so that a frame can
 * be taken as a texture halfway (rdr_grab), read back after it was shown (rdr_read), and kept when
 * the game draws over the last one without clearing it.
 *
 * Plain Vulkan 1.0. Blend, depth, culling and the alpha test's discard are pipeline state: one
 * pipeline for each combination, made on first use. Fog and the alpha reference are push constants.
 * A texture has a descriptor set of its own for as long as it lives, and there is one more set for
 * each of the four samplers, so a draw binds sets and never writes one. Vertices, indices and texture
 * uploads go through buffers that belong to the frame and grow.
 *
 * Two frames are in flight. What a frame may still read (a freed or replaced picture, the targets of
 * another size) is destroyed when the frame it was dropped in has finished on the GPU.
 *
 * A texture's upload is recorded ahead of the frame's drawing, except when the frame has already
 * drawn with that texture: then the pass is stopped and the copy goes in between, so that the draws
 * before it keep the old picture.
 *
 * The window is taken from the host for each present (host_window_take). A phone's comes and goes: with
 * another one the surface is made again, and without one frames are drawn and not shown.
 *
 * The loader is opened at run time: with no Vulkan on the machine rdr_open returns 0. */
#define VK_NO_PROTOTYPES
#if defined(__APPLE__)
#define VK_USE_PLATFORM_METAL_EXT
#include <dlfcn.h>
#elif defined(_WIN32)
#define VK_USE_PLATFORM_WIN32_KHR
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <dlfcn.h>
#endif
#include <vulkan/vulkan.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../rdr.h"
#include "../../host/host.h"
#include "rdr_vk_spv.h"

#if defined(__linux__)
/* the Linux and Android hosts: the instance extensions the window's surface needs (X11's, Wayland's or
 * Android's), and the surface */
int host_linux_vk_extensions(const char *const **names, uint32_t *n);
int host_linux_vk_surface(void *window, void *instance, void *surface);
#endif

_Static_assert(sizeof(rdr_vertex) == 32 && offsetof(rdr_vertex, u) == 16 && offsetof(rdr_vertex, rgba) == 24 &&
               offsetof(rdr_vertex, fog) == 28, "rdr_vertex is read by the pipelines as it is");

#define FRAMES     2                                /* in flight */
#define FMT        VK_FORMAT_R8G8B8A8_UNORM         /* the target and every texture */
#define BLOCK      (32u << 20)                      /* textures share blocks of memory this big */
#define UNIT       (16u << 10)                      /* and take it in pieces of this */
#define UNITS      (BLOCK / UNIT)
#define POOL_SETS  256                              /* descriptor sets in a pool; there are as many pools as it takes */
#define STAGE_HIGH ((VkDeviceSize)128 << 20)        /* uploads between frames go out early past this */

/* ---- the API's functions ------------------------------------------------------------------- */
#define GLOBAL_FNS(X) X(vkCreateInstance) X(vkEnumerateInstanceExtensionProperties)
#define INSTANCE_FNS(X) \
    X(vkDestroyInstance) X(vkEnumeratePhysicalDevices) X(vkGetPhysicalDeviceProperties) \
    X(vkGetPhysicalDeviceFeatures) X(vkGetPhysicalDeviceMemoryProperties) X(vkGetPhysicalDeviceFormatProperties) \
    X(vkGetPhysicalDeviceQueueFamilyProperties) X(vkEnumerateDeviceExtensionProperties) X(vkCreateDevice) \
    X(vkGetDeviceProcAddr)
#define SURFACE_FNS(X) \
    X(vkDestroySurfaceKHR) X(vkGetPhysicalDeviceSurfaceSupportKHR) X(vkGetPhysicalDeviceSurfaceCapabilitiesKHR) \
    X(vkGetPhysicalDeviceSurfaceFormatsKHR) X(vkGetPhysicalDeviceSurfacePresentModesKHR)
#define DEVICE_FNS(X) \
    X(vkDestroyDevice) X(vkGetDeviceQueue) X(vkDeviceWaitIdle) X(vkQueueSubmit) X(vkAllocateMemory) X(vkFreeMemory) \
    X(vkMapMemory) X(vkBindBufferMemory) X(vkBindImageMemory) X(vkGetBufferMemoryRequirements) \
    X(vkGetImageMemoryRequirements) X(vkCreateBuffer) X(vkDestroyBuffer) X(vkCreateImage) X(vkDestroyImage) \
    X(vkCreateImageView) X(vkDestroyImageView) X(vkCreateSampler) X(vkDestroySampler) X(vkCreateShaderModule) \
    X(vkDestroyShaderModule) X(vkCreateDescriptorSetLayout) X(vkDestroyDescriptorSetLayout) \
    X(vkCreatePipelineLayout) X(vkDestroyPipelineLayout) X(vkCreateDescriptorPool) X(vkDestroyDescriptorPool) \
    X(vkAllocateDescriptorSets) X(vkFreeDescriptorSets) X(vkUpdateDescriptorSets) X(vkCreateRenderPass) \
    X(vkDestroyRenderPass) X(vkCreateFramebuffer) X(vkDestroyFramebuffer) X(vkCreatePipelineCache) \
    X(vkDestroyPipelineCache) X(vkCreateGraphicsPipelines) X(vkDestroyPipeline) X(vkCreateCommandPool) \
    X(vkDestroyCommandPool) X(vkAllocateCommandBuffers) X(vkFreeCommandBuffers) X(vkResetCommandBuffer) \
    X(vkBeginCommandBuffer) X(vkEndCommandBuffer) X(vkCreateFence) X(vkDestroyFence) X(vkResetFences) \
    X(vkWaitForFences) X(vkCreateSemaphore) X(vkDestroySemaphore) X(vkCmdBeginRenderPass) X(vkCmdEndRenderPass) \
    X(vkCmdBindPipeline) X(vkCmdBindDescriptorSets) X(vkCmdBindVertexBuffers) X(vkCmdBindIndexBuffer) \
    X(vkCmdPushConstants) X(vkCmdSetViewport) X(vkCmdSetScissor) X(vkCmdDraw) X(vkCmdDrawIndexed) \
    X(vkCmdClearAttachments) X(vkCmdPipelineBarrier) X(vkCmdCopyBufferToImage) X(vkCmdCopyImageToBuffer) \
    X(vkCmdCopyImage) X(vkCmdBlitImage) X(vkCmdDispatch) X(vkCreateComputePipelines)
#define SWAP_FNS(X) \
    X(vkCreateSwapchainKHR) X(vkDestroySwapchainKHR) X(vkGetSwapchainImagesKHR) X(vkAcquireNextImageKHR) \
    X(vkQueuePresentKHR)

#define X(f) static PFN_##f f;
GLOBAL_FNS(X) INSTANCE_FNS(X) SURFACE_FNS(X) DEVICE_FNS(X) SWAP_FNS(X)
#undef X
static PFN_vkGetInstanceProcAddr s_gipa;

/* ---- what there is --------------------------------------------------------------------------- */
/* where a picture's memory is: a run of units in a shared block, or memory of its own (block -1) */
typedef struct place { VkDeviceMemory mem; int block, first, units; } place;
typedef struct block { VkDeviceMemory mem; uint32_t type; int used; uint8_t taken[UNITS]; } block;

/* a picture, and what goes with it: a texture's set, or a target's framebuffer */
typedef struct vtex {
    VkImage         image;
    VkImageView     view;
    place           at;
    VkDescriptorSet set;
    int             pool;                           /* the set's */
    VkFramebuffer   fb;
    int             w, h;
    uint32_t        drawn;                          /* the last frame whose drawing used it (s_serial) */
} vtex;

/* mapped buffers filled front to back and emptied when the frame comes round again */
typedef struct chunk { VkBuffer buf; VkDeviceMemory mem; uint8_t *map; VkDeviceSize size; } chunk;
typedef struct arena {
    chunk       *c;
    int          n, cap, cur;
    VkDeviceSize used, least;                       /* in c[cur]; a first chunk's size */
    int          idle;                              /* frames that did not need the last chunk */
} arena;

typedef struct vframe {
    VkCommandBuffer cmd, upcmd, shcmd;              /* its drawing, the uploads before it, the copy to the window */
    VkFence         fence;
    VkSemaphore     acquire;
    int             submitted;                      /* the fence is to be waited for */
    arena           vtx, idx, stage;
    vtex           *dead;
    int             ndead, capdead;
} vframe;

static VkInstance       s_inst;
static VkPhysicalDevice s_phys;
static VkDevice         s_dev;
static VkQueue          s_queue;
static uint32_t         s_qfam;
static VkPhysicalDeviceMemoryProperties s_memprops;
static VkFormat         s_dep_fmt;
static int              s_wire, s_max_dim, s_lost;
static int              s_open_ok;

static void            *s_window;                   /* NULL: none, or gone for now */
static int              s_windowed;                 /* opened on one */
static int              s_vsync, s_off_w, s_off_h;
static VkSurfaceKHR     s_surface;
static VkSwapchainKHR   s_swap;
static VkFormat         s_swap_fmt;
static VkImage         *s_swap_img;
static VkSemaphore     *s_sem_done;                 /* one for each image: a present may still hold it */
static uint32_t         s_nswap, s_swap_w, s_swap_h;
static int              s_swap_stale;               /* make it again before the next image */
static uint32_t         s_subopt __attribute__((unused));                 /* the frame it was last made again for being suboptimal */
static uint64_t         s_shown_ns;

static VkCommandPool    s_pool;
static vframe           s_f[FRAMES];
static vframe          *s_fr = s_f;                 /* the one being filled, or filled last */
static int              s_open;                     /* s_fr is being filled */
static int              s_up_rec, s_recording, s_in_pass;
static uint32_t         s_serial = 1;

static vtex             s_col, s_dep;               /* the targets; s_col.fb has both */
static VkRenderPass     s_pass;

static VkDescriptorSetLayout s_lay_tex, s_lay_smp;
static VkPipelineLayout s_playout;
static VkDescriptorPool *s_pools, s_smp_pool;
static int             *s_pool_left, s_npools;
static VkSampler        s_smp[2][2];                /* [linear][clamp] */
static VkDescriptorSet  s_set_smp[2][2];
static VkShaderModule   s_vs, s_fs;
static VkPipelineCache  s_pcache;
static VkPipeline       s_pipes[3][6][3][2][2][2][2];   /* [prim][blend][cull][depth test][write][alpha test][wire] */

static block           *s_blocks;
static int              s_nblocks;

static vtex            *s_tex;                      /* id -> texture; [0]: white, for a draw with none */
static int              s_ntex, s_captex;

typedef struct push { float fog[4]; float ref, film, film_size[2]; float film_at[4]; } push;      /* as in draw.frag */

/* the draw being gathered: draws that follow one another with the same state are one */
static struct {
    int             count;                          /* vertices, or indices; 0: none */
    int             prim, indexed;
    rdr_state       st;
    VkPipeline      pipe;
    VkDescriptorSet tex, smp;
    VkRect2D        sc;
    push            pc;
    VkBuffer        vbuf, ibuf;
    uint32_t        first;
} s_b;

/* what the frame's command buffer has bound */
static struct {
    VkPipeline      pipe;
    VkDescriptorSet tex, smp;
    VkRect2D        sc;
    push            pc;
    int             pc_set;
    VkBuffer        vbuf, ibuf;
} s_bound;

#define VK_OK(x) vk_check((x), #x)
static int vk_check(VkResult r, const char *what)
{
    if (r != VK_SUCCESS) {
        fprintf(stderr, "rdr_vulkan: %.60s: %d\n", what, (int)r);
        if (r == VK_ERROR_DEVICE_LOST)
            s_lost = 1;
    }
    return r == VK_SUCCESS;
}

static void *grow(void *p, size_t size)
{
    p = realloc(p, size);
    if (!p) {
        fprintf(stderr, "rdr_vulkan: out of memory\n");
        abort();
    }
    return p;
}

/* Serialize only queue operations with the movie worker. Waiting for the
 * movie fence must never hold the queue lock. */
#ifdef FF7_FILM_COMPUTE
static host_mutex *s_queue_lock;
static int s_can_compute;
static VkQueue s_film_queue;                        /* s_queue where the device has no other for it */
static uint32_t s_film_family;
#define QUEUE_CALL(expr) do { if (s_queue_lock) host_mutex_lock(s_queue_lock); \
    VkResult result = (expr); if (s_queue_lock) host_mutex_unlock(s_queue_lock); return result; } while (0)
#else
#define QUEUE_CALL(expr) return (expr)
#endif
static VkResult queue_submit(uint32_t count, const VkSubmitInfo *info, VkFence fence)
{
    QUEUE_CALL(vkQueueSubmit(s_queue,count,info,fence));
}
static VkResult queue_present(const VkPresentInfoKHR *info)
{
    QUEUE_CALL(vkQueuePresentKHR(s_queue,info));
}
static VkResult queue_idle(void)
{
    QUEUE_CALL(vkDeviceWaitIdle(s_dev));
}
#ifdef FF7_FILM_COMPUTE
/* (locked though the queue may be its own: vkDeviceWaitIdle must not meet a submission to any) */
static VkResult film_submit(const VkSubmitInfo *info, VkFence fence)
{
    QUEUE_CALL(vkQueueSubmit(s_film_queue,1,info,fence));
}
#endif
#undef QUEUE_CALL

/* ---- memory ------------------------------------------------------------------------------------ */
static uint32_t mem_type(uint32_t bits, VkMemoryPropertyFlags want)
{
    uint32_t i;
    for (i = 0; i < s_memprops.memoryTypeCount; i++)
        if ((bits & (1u << i)) && (s_memprops.memoryTypes[i].propertyFlags & want) == want)
            return i;
    return UINT32_MAX;
}

static int mem_new(VkDeviceSize size, uint32_t type, VkDeviceMemory *mem)
{
    VkMemoryAllocateInfo ai = { VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO };
    ai.allocationSize = size;
    ai.memoryTypeIndex = type;
    return type != UINT32_MAX && VK_OK(vkAllocateMemory(s_dev, &ai, NULL, mem));
}

/* a run of free units in block b, starting where align allows; -1: none */
static int block_find(const block *b, int units, int align)
{
    int i, k;
    for (i = 0; i + units <= (int)UNITS; i = (i + align) / align * align) {
        for (k = 0; k < units && !b->taken[i + k]; k++)
            ;
        if (k == units)
            return i;
        i += k;                                     /* (the taken one: go on after it) */
    }
    return -1;
}

/* memory for img, bound to it. A driver allows only some thousands of allocations, and the game has
 * a texture for each palette of a picture: small ones share blocks. */
static int place_image(VkImage img, place *p)
{
    VkMemoryRequirements rq;
    uint32_t type;
    int i, units, align, first = -1, slot = -1;
    vkGetImageMemoryRequirements(s_dev, img, &rq);
    memset(p, 0, sizeof *p);
    p->block = -1;
    type = mem_type(rq.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (type == UINT32_MAX)
        type = mem_type(rq.memoryTypeBits, 0);
    if (rq.size > BLOCK / 4 || rq.alignment > BLOCK / 4) {
        if (!mem_new(rq.size, type, &p->mem))
            return 0;
        return VK_OK(vkBindImageMemory(s_dev, img, p->mem, 0));
    }
    units = (int)((rq.size + UNIT - 1) / UNIT);
    align = (int)((rq.alignment + UNIT - 1) / UNIT);
    if (align < 1)
        align = 1;
    for (i = 0; i < s_nblocks; i++) {
        if (!s_blocks[i].mem)
            slot = i;
        else if (s_blocks[i].type == type && s_blocks[i].used + units <= (int)UNITS &&
                 (first = block_find(&s_blocks[i], units, align)) >= 0)
            break;
    }
    if (i == s_nblocks) {
        if (slot < 0) {
            s_blocks = (block *)grow(s_blocks, sizeof *s_blocks * (size_t)(s_nblocks + 1));
            slot = s_nblocks++;
        }
        i = slot;
        memset(&s_blocks[i], 0, sizeof s_blocks[i]);
        if (!mem_new(BLOCK, type, &s_blocks[i].mem)) {
            s_blocks[i].mem = VK_NULL_HANDLE;
            return 0;
        }
        s_blocks[i].type = type;
        first = 0;
    }
    memset(s_blocks[i].taken + first, 1, (size_t)units);
    s_blocks[i].used += units;
    p->block = i;
    p->first = first;
    p->units = units;
    return VK_OK(vkBindImageMemory(s_dev, img, s_blocks[i].mem, (VkDeviceSize)first * UNIT));
}

static void place_free(place *p)
{
    int i, empty = 0;
    if (p->block >= 0 && p->units) {
        block *b = &s_blocks[p->block];
        memset(b->taken + p->first, 0, (size_t)p->units);
        b->used -= p->units;
        for (i = 0; i < s_nblocks; i++)
            empty += s_blocks[i].mem && !s_blocks[i].used;
        if (!b->used && empty > 1) {                /* one empty block is kept for what comes next */
            vkFreeMemory(s_dev, b->mem, NULL);
            b->mem = VK_NULL_HANDLE;
        }
    } else if (p->mem)
        vkFreeMemory(s_dev, p->mem, NULL);
    memset(p, 0, sizeof *p);
    p->block = -1;
}

static void chunk_free(chunk *c)
{
    if (c->buf)
        vkDestroyBuffer(s_dev, c->buf, NULL);
    if (c->mem)
        vkFreeMemory(s_dev, c->mem, NULL);          /* (unmaps it) */
    memset(c, 0, sizeof *c);
}

/* a mapped buffer the CPU writes, or reads when read is set */
static int chunk_make(chunk *c, VkDeviceSize size, int read)
{
    VkBufferCreateInfo bi = { VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO };
    VkMemoryRequirements rq;
    const VkMemoryPropertyFlags co = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
    uint32_t type = UINT32_MAX;
    void *m = NULL;
    memset(c, 0, sizeof *c);
    bi.size = size;
    bi.usage = read ? VK_BUFFER_USAGE_TRANSFER_DST_BIT
                    : VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT |
                          VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
    bi.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    if (!VK_OK(vkCreateBuffer(s_dev, &bi, NULL, &c->buf))) {
        c->buf = VK_NULL_HANDLE;
        return 0;
    }
    vkGetBufferMemoryRequirements(s_dev, c->buf, &rq);
    if (read)
        type = mem_type(rq.memoryTypeBits, co | VK_MEMORY_PROPERTY_HOST_CACHED_BIT);
    if (type == UINT32_MAX)
        type = mem_type(rq.memoryTypeBits, co);
    if (!mem_new(rq.size, type, &c->mem)) {
        c->mem = VK_NULL_HANDLE;
        chunk_free(c);
        return 0;
    }
    if (!VK_OK(vkBindBufferMemory(s_dev, c->buf, c->mem, 0)) ||
        !VK_OK(vkMapMemory(s_dev, c->mem, 0, VK_WHOLE_SIZE, 0, &m))) {
        chunk_free(c);
        return 0;
    }
    c->map = (uint8_t *)m;
    c->size = size;
    return 1;
}

/* room for n bytes in this frame's arena: its chunk and the offset there; NULL: no memory */
static chunk *arena_take(arena *a, VkDeviceSize n, VkDeviceSize align, VkDeviceSize *off)
{
    VkDeviceSize o, size;
    for (; a->cur < a->n; a->cur++, a->used = 0) {
        chunk *c = &a->c[a->cur];
        o = (a->used + align - 1) / align * align;
        if (o + n <= c->size) {
            a->used = o + n;
            *off = o;
            return c;
        }
        if (!a->used) {                             /* empty and still too small: a bigger one instead */
            chunk_free(c);
            memmove(c, c + 1, sizeof *c * (size_t)(a->n - a->cur - 1));
            a->n--;
            break;
        }
    }
    if (a->n == a->cap) {
        a->cap = a->cap ? a->cap * 2 : 8;
        a->c = (chunk *)grow(a->c, sizeof *a->c * (size_t)a->cap);
    }
    /* twice the last one, so that a scene settles in a few chunks */
    size = a->n ? a->c[a->n - 1].size * 2 : a->least;
    if (size > (VkDeviceSize)64 << 20)
        size = (VkDeviceSize)64 << 20;
    while (size < n)
        size *= 2;
    memmove(&a->c[a->cur + 1], &a->c[a->cur], sizeof *a->c * (size_t)(a->n - a->cur));
    if (!chunk_make(&a->c[a->cur], size, 0)) {
        memmove(&a->c[a->cur], &a->c[a->cur + 1], sizeof *a->c * (size_t)(a->n - a->cur));
        return NULL;
    }
    a->n++;
    a->used = n;
    *off = 0;
    return &a->c[a->cur];
}

/* the frame it belongs to has finished */
static void arena_reset(arena *a)
{
    if (a->n > 1 && a->cur < a->n - 1) {
        if (++a->idle > 300) {                      /* unused for some seconds: give it back */
            chunk_free(&a->c[--a->n]);
            a->idle = 0;
        }
    } else
        a->idle = 0;
    a->cur = 0;
    a->used = 0;
}

static void arena_free(arena *a)
{
    while (a->n)
        chunk_free(&a->c[--a->n]);
    free(a->c);
    memset(a, 0, sizeof *a);
}

/* ---- pictures ------------------------------------------------------------------------------------- */
static void barrier(VkCommandBuffer c, VkImage img, VkImageAspectFlags aspect, VkImageLayout from, VkImageLayout to,
                    VkPipelineStageFlags src_st, VkAccessFlags src_acc, VkPipelineStageFlags dst_st,
                    VkAccessFlags dst_acc)
{
    VkImageMemoryBarrier b = { VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER };
    b.oldLayout = from;
    b.newLayout = to;
    b.srcAccessMask = src_acc;
    b.dstAccessMask = dst_acc;
    b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.image = img;
    b.subresourceRange.aspectMask = aspect;
    b.subresourceRange.levelCount = 1;
    b.subresourceRange.layerCount = 1;
    vkCmdPipelineBarrier(c, src_st, dst_st, 0, 0, NULL, 0, NULL, 1, &b);
}

/* a texture from what it reads (fresh: from nothing) to the target of a copy, and back */
static void tex_to_copy(VkCommandBuffer c, VkImage img, int fresh)
{
    barrier(c, img, VK_IMAGE_ASPECT_COLOR_BIT,
            fresh ? VK_IMAGE_LAYOUT_UNDEFINED : VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_TRANSFER_BIT,
            VK_ACCESS_SHADER_READ_BIT | VK_ACCESS_TRANSFER_WRITE_BIT,
            VK_PIPELINE_STAGE_TRANSFER_BIT, VK_ACCESS_TRANSFER_WRITE_BIT);
}

static void tex_to_read(VkCommandBuffer c, VkImage img)
{
    barrier(c, img, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_ACCESS_TRANSFER_WRITE_BIT,
            VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, VK_ACCESS_SHADER_READ_BIT);
}

#define TARGET_STAGES (VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT)
#define TARGET_ACCESS (VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT)

/* the colour target from being drawn to, to being copied, and back */
static void col_to_copy(VkCommandBuffer c)
{
    barrier(c, s_col.image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
            VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, TARGET_STAGES, VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
            VK_PIPELINE_STAGE_TRANSFER_BIT, VK_ACCESS_TRANSFER_READ_BIT);
}

static void col_to_draw(VkCommandBuffer c)
{
    barrier(c, s_col.image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
            VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_PIPELINE_STAGE_TRANSFER_BIT, 0, TARGET_STAGES, TARGET_ACCESS);
}

static void pic_destroy(vtex *t)
{
    if (t->fb)
        vkDestroyFramebuffer(s_dev, t->fb, NULL);
    if (t->set) {
        vkFreeDescriptorSets(s_dev, s_pools[t->pool], 1, &t->set);
        s_pool_left[t->pool]++;
    }
    if (t->view)
        vkDestroyImageView(s_dev, t->view, NULL);
    if (t->image) {
        vkDestroyImage(s_dev, t->image, NULL);
        place_free(&t->at);
    }
    memset(t, 0, sizeof *t);
}

static int pic_make(vtex *t, int w, int h, VkFormat fmt, VkImageUsageFlags usage, VkImageAspectFlags aspect)
{
    VkImageCreateInfo ii = { VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO };
    VkImageViewCreateInfo vi = { VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO };
    memset(t, 0, sizeof *t);
    t->at.block = -1;
    ii.imageType = VK_IMAGE_TYPE_2D;
    ii.format = fmt;
    ii.extent.width = (uint32_t)w;
    ii.extent.height = (uint32_t)h;
    ii.extent.depth = 1;
    ii.mipLevels = 1;
    ii.arrayLayers = 1;
    ii.samples = VK_SAMPLE_COUNT_1_BIT;
    ii.tiling = VK_IMAGE_TILING_OPTIMAL;
    ii.usage = usage;
    ii.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    ii.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    if (!VK_OK(vkCreateImage(s_dev, &ii, NULL, &t->image))) {
        t->image = VK_NULL_HANDLE;
        return 0;
    }
    vi.image = t->image;
    vi.viewType = VK_IMAGE_VIEW_TYPE_2D;
    vi.format = fmt;
    vi.subresourceRange.aspectMask = aspect;
    vi.subresourceRange.levelCount = 1;
    vi.subresourceRange.layerCount = 1;
    if (!place_image(t->image, &t->at) || !VK_OK(vkCreateImageView(s_dev, &vi, NULL, &t->view))) {
        t->view = VK_NULL_HANDLE;
        pic_destroy(t);
        return 0;
    }
    t->w = w;
    t->h = h;
    return 1;
}

/* a set for a texture, from the first pool with one left */
static int set_make(vtex *t)
{
    VkDescriptorSetAllocateInfo da = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO };
    VkDescriptorImageInfo di;
    VkWriteDescriptorSet wr = { VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET };
    int i;
    da.descriptorSetCount = 1;
    da.pSetLayouts = &s_lay_tex;
    for (i = 0; i <= s_npools; i++) {
        if (i == s_npools) {
            VkDescriptorPoolCreateInfo pi = { VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO };
            VkDescriptorPoolSize ps = { VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, POOL_SETS };
            s_pools = (VkDescriptorPool *)grow(s_pools, sizeof *s_pools * (size_t)(s_npools + 1));
            s_pool_left = (int *)grow(s_pool_left, sizeof *s_pool_left * (size_t)(s_npools + 1));
            pi.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
            pi.maxSets = POOL_SETS;
            pi.poolSizeCount = 1;
            pi.pPoolSizes = &ps;
            if (!VK_OK(vkCreateDescriptorPool(s_dev, &pi, NULL, &s_pools[i])))
                return 0;
            s_pool_left[i] = POOL_SETS;
            s_npools++;
        }
        da.descriptorPool = s_pools[i];
        if (s_pool_left[i] > 0 && vkAllocateDescriptorSets(s_dev, &da, &t->set) == VK_SUCCESS)
            break;
        t->set = VK_NULL_HANDLE;
        if (s_pool_left[i] == POOL_SETS)
            return 0;                               /* a new pool gave none: there is no memory */
    }
    if (!t->set)
        return 0;
    s_pool_left[i]--;
    t->pool = i;
    memset(&di, 0, sizeof di);
    di.imageView = t->view;
    di.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    wr.dstSet = t->set;
    wr.descriptorCount = 1;
    wr.descriptorType = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
    wr.pImageInfo = &di;
    vkUpdateDescriptorSets(s_dev, 1, &wr, 0, NULL);
    return 1;
}

static int tex_make(vtex *t, int w, int h)
{
    if (!pic_make(t, w, h, FMT, VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
                  VK_IMAGE_ASPECT_COLOR_BIT))
        return 0;
    if (!set_make(t)) {
        pic_destroy(t);
        return 0;
    }
    return 1;
}

/* ---- frames --------------------------------------------------------------------------------------- */
static void fence_wait(vframe *f)
{
    if (f->submitted) {
        VK_OK(vkWaitForFences(s_dev, 1, &f->fence, VK_TRUE, UINT64_MAX));
        f->submitted = 0;
    }
}

/* the next frame to fill, the older of the two, once the GPU is done with it. An upload or a free
 * between two frames opens it too. */
static void frame_open(void)
{
    int i;
    if (s_open)
        return;
    s_fr = &s_f[(s_fr - s_f + 1) % FRAMES];
    fence_wait(s_fr);
    for (i = 0; i < s_fr->ndead; i++)
        pic_destroy(&s_fr->dead[i]);
    s_fr->ndead = 0;
    arena_reset(&s_fr->vtx);
    arena_reset(&s_fr->idx);
    arena_reset(&s_fr->stage);
    s_open = 1;
}

/* t is dropped: it goes when no frame can be reading it */
static void pic_retire(vtex *t)
{
    if (!t->image)
        return;
    frame_open();
    if (s_fr->ndead == s_fr->capdead) {
        s_fr->capdead = s_fr->capdead ? s_fr->capdead * 2 : 64;
        s_fr->dead = (vtex *)grow(s_fr->dead, sizeof *s_fr->dead * (size_t)s_fr->capdead);
    }
    s_fr->dead[s_fr->ndead++] = *t;
    memset(t, 0, sizeof *t);
}

static void cmd_begin(VkCommandBuffer c)
{
    VkCommandBufferBeginInfo bi = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };
    vkResetCommandBuffer(c, 0);
    bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    VK_OK(vkBeginCommandBuffer(c, &bi));
}

/* the commands that run ahead of the frame's drawing */
static VkCommandBuffer up_begin(void)
{
    frame_open();
    if (!s_up_rec) {
        cmd_begin(s_fr->upcmd);
        s_up_rec = 1;
    }
    return s_fr->upcmd;
}

/* a long load with no frame shown: send its uploads and wait, so that their buffers can be used again */
static void up_relieve(void)
{
    VkSubmitInfo si = { VK_STRUCTURE_TYPE_SUBMIT_INFO };
    VkDeviceSize n = s_fr->stage.used;
    int i;
    for (i = 0; i < s_fr->stage.cur; i++)
        n += s_fr->stage.c[i].size;
    if (!s_up_rec || s_recording || n < STAGE_HIGH)
        return;
    vkEndCommandBuffer(s_fr->upcmd);
    s_up_rec = 0;
    si.commandBufferCount = 1;
    si.pCommandBuffers = &s_fr->upcmd;
    vkResetFences(s_dev, 1, &s_fr->fence);
    if (VK_OK(queue_submit(1, &si, s_fr->fence))) {
        s_fr->submitted = 1;
        fence_wait(s_fr);
        arena_reset(&s_fr->stage);
    }
}

static void pass_begin(void)
{
    VkRenderPassBeginInfo rb = { VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO };
    if (s_in_pass)
        return;
    rb.renderPass = s_pass;
    rb.framebuffer = s_col.fb;
    rb.renderArea.extent.width = (uint32_t)s_col.w;
    rb.renderArea.extent.height = (uint32_t)s_col.h;
    vkCmdBeginRenderPass(s_fr->cmd, &rb, VK_SUBPASS_CONTENTS_INLINE);
    s_in_pass = 1;
}

static void flush(void);

static void pass_end(void)
{
    flush();
    if (s_in_pass) {
        vkCmdEndRenderPass(s_fr->cmd);
        s_in_pass = 0;
    }
}

/* ---- textures --------------------------------------------------------------------------------------- */
/* w x h pixels into t at x, y; fresh: t has no picture yet. rgba NULL: all zero. */
static int upload(VkCommandBuffer c, vtex *t, int fresh, const uint8_t *rgba, int x, int y, int w, int h, int stride)
{
    VkDeviceSize off = 0;
    size_t row = (size_t)w * 4;
    chunk *s = arena_take(&s_fr->stage, (VkDeviceSize)row * (VkDeviceSize)h, 16, &off);
    VkBufferImageCopy cp;
    int j;
    if (!s)
        return 0;
    if (!rgba)
        memset(s->map + off, 0, row * (size_t)h);
    else if (stride == (int)row)
        memcpy(s->map + off, rgba, row * (size_t)h);
    else
        for (j = 0; j < h; j++)
            memcpy(s->map + off + row * (size_t)j, rgba + (ptrdiff_t)stride * j, row);
    tex_to_copy(c, t->image, fresh);
    memset(&cp, 0, sizeof cp);
    cp.bufferOffset = off;
    cp.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    cp.imageSubresource.layerCount = 1;
    cp.imageOffset.x = x;
    cp.imageOffset.y = y;
    cp.imageExtent.width = (uint32_t)w;
    cp.imageExtent.height = (uint32_t)h;
    cp.imageExtent.depth = 1;
    vkCmdCopyBufferToImage(c, s->buf, t->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &cp);
    tex_to_read(c, t->image);
    return 1;
}

static int tex_size_ok(int w, int h)
{
    if (w > 0 && h > 0 && w <= s_max_dim && h <= s_max_dim)
        return 1;
    fprintf(stderr, "rdr_vulkan: a texture of %d x %d\n", w, h);
    return 0;
}

/* the place for id: 0 finds a free one */
static uint32_t tex_slot(uint32_t id)
{
    int i;
    if (id && id < (uint32_t)s_ntex)
        return id;
    for (i = 1; i < s_ntex; i++)
        if (!s_tex[i].image)
            return (uint32_t)i;
    if (s_ntex == s_captex) {
        s_captex = s_captex ? s_captex * 2 : 256;
        s_tex = (vtex *)grow(s_tex, sizeof *s_tex * (size_t)s_captex);
    }
    memset(&s_tex[s_ntex], 0, sizeof *s_tex);
    return (uint32_t)s_ntex++;
}

/* s_tex[id] with a picture of w x h to be written whole; its old one is kept for it when it can be */
static int tex_ready(uint32_t id, int w, int h, int in_order)
{
    vtex t;
    if (s_tex[id].image && s_tex[id].w == w && s_tex[id].h == h && (in_order || s_tex[id].drawn != s_serial))
        return 1;
    if (!tex_make(&t, w, h))
        return 0;
    flush();                                        /* a gathered draw has the old one; the next must not join it */
    pic_retire(&s_tex[id]);
    s_tex[id] = t;
    return 1;
}

uint32_t rdr_texture(uint32_t id, const uint8_t *rgba, int w, int h)
{
    VkCommandBuffer c;
    if (!s_open_ok || s_lost || !tex_size_ok(w, h))
        return 0;
    id = tex_slot(id);
    /* a picture this frame has drawn with stays as it is for those draws: a new one takes its place */
    if (!tex_ready(id, w, h, 0))
        return 0;
    c = up_begin();
    if (!upload(c, &s_tex[id], 1, rgba, 0, 0, w, h, w * 4)) {
        pic_retire(&s_tex[id]);
        return 0;
    }
    up_relieve();
    return id;
}

void rdr_texture_part(uint32_t id, const uint8_t *rgba, int x, int y, int w, int h, int stride)
{
    vtex *t;
    VkCommandBuffer c;
    if (!s_open_ok || s_lost || !rgba || !id || id >= (uint32_t)s_ntex || !s_tex[id].image)
        return;
    t = &s_tex[id];
    if (!stride)
        stride = w * 4;
    if (x < 0) { rgba -= (ptrdiff_t)x * 4; w += x; x = 0; }
    if (y < 0) { rgba -= (ptrdiff_t)y * stride; h += y; y = 0; }
    if (w > t->w - x)
        w = t->w - x;
    if (h > t->h - y)
        h = t->h - y;
    if (w <= 0 || h <= 0)
        return;
    if (s_recording && t->drawn == s_serial) {      /* the draws so far keep what it was */
        pass_end();
        c = s_fr->cmd;
    } else
        c = up_begin();
    upload(c, t, 0, rgba, x, y, w, h, stride);
    up_relieve();
}

void rdr_texture_free(uint32_t id)
{
    if (s_open_ok && id && id < (uint32_t)s_ntex) {
        flush();                                    /* (as tex_ready) */
        pic_retire(&s_tex[id]);
    }
}

/* ---- the targets --------------------------------------------------------------------------------------- */
static int make_pass(void)
{
    VkAttachmentDescription a[2];
    VkAttachmentReference cr = { 0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL };
    VkAttachmentReference dr = { 1, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL };
    VkSubpassDescription sp;
    VkSubpassDependency dep;
    VkRenderPassCreateInfo rp = { VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO };
    /* one pass that keeps what is there: a frame may be drawn in pieces, with copies in between */
    memset(a, 0, sizeof a);
    a[0].format = FMT;
    a[0].samples = VK_SAMPLE_COUNT_1_BIT;
    a[0].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    a[0].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    a[0].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    a[0].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    a[0].initialLayout = a[0].finalLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    a[1] = a[0];
    a[1].format = s_dep_fmt;
    a[1].initialLayout = a[1].finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
    memset(&sp, 0, sizeof sp);
    sp.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    sp.colorAttachmentCount = 1;
    sp.pColorAttachments = &cr;
    sp.pDepthStencilAttachment = &dr;
    /* after the last pass on the same targets, the last frame's too */
    memset(&dep, 0, sizeof dep);
    dep.srcSubpass = VK_SUBPASS_EXTERNAL;
    dep.dstSubpass = 0;
    dep.srcStageMask = dep.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
                                          VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT |
                                          VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
    dep.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    dep.dstAccessMask = TARGET_ACCESS | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT |
                        VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    rp.attachmentCount = 2;
    rp.pAttachments = a;
    rp.subpassCount = 1;
    rp.pSubpasses = &sp;
    rp.dependencyCount = 1;
    rp.pDependencies = &dep;
    return VK_OK(vkCreateRenderPass(s_dev, &rp, NULL, &s_pass));
}

/* targets of w x h in place of the ones there are; their pictures are undefined */
static int targets_make(int w, int h)
{
    vtex c, d;
    VkFramebufferCreateInfo fi = { VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO };
    VkImageView at[2];
    if (!pic_make(&c, w, h, FMT, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT,
                  VK_IMAGE_ASPECT_COLOR_BIT))
        return 0;
    if (!pic_make(&d, w, h, s_dep_fmt, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT, VK_IMAGE_ASPECT_DEPTH_BIT)) {
        pic_destroy(&c);
        return 0;
    }
    at[0] = c.view;
    at[1] = d.view;
    fi.renderPass = s_pass;
    fi.attachmentCount = 2;
    fi.pAttachments = at;
    fi.width = (uint32_t)w;
    fi.height = (uint32_t)h;
    fi.layers = 1;
    if (!VK_OK(vkCreateFramebuffer(s_dev, &fi, NULL, &c.fb))) {
        c.fb = VK_NULL_HANDLE;
        pic_destroy(&c);
        pic_destroy(&d);
        return 0;
    }
    pic_retire(&s_col);
    pic_retire(&s_dep);
    s_col = c;
    s_dep = d;
    return 1;
}

/* ---- pipelines -------------------------------------------------------------------------------------------- */
static VkPipeline make_pipe(int prim, int blend, int cull, int test, int write, int atest, int wire)
{
    static const VkPrimitiveTopology topo[3] = { VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST, VK_PRIMITIVE_TOPOLOGY_LINE_LIST,
                                                 VK_PRIMITIVE_TOPOLOGY_POINT_LIST };
    VkPipelineShaderStageCreateInfo st[2];
    VkBool32 at = atest ? VK_TRUE : VK_FALSE;
    VkSpecializationMapEntry me = { 0, 0, sizeof at };
    VkSpecializationInfo spec = { 1, &me, sizeof at, &at };
    VkVertexInputBindingDescription vb = { 0, sizeof(rdr_vertex), VK_VERTEX_INPUT_RATE_VERTEX };
    VkVertexInputAttributeDescription va[4] = {
        { 0, 0, VK_FORMAT_R32G32B32A32_SFLOAT, offsetof(rdr_vertex, x) },
        { 1, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(rdr_vertex, u) },
        { 2, 0, VK_FORMAT_R8G8B8A8_UNORM, offsetof(rdr_vertex, rgba) },
        { 3, 0, VK_FORMAT_R32_SFLOAT, offsetof(rdr_vertex, fog) },
    };
    VkPipelineVertexInputStateCreateInfo vi = { VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO };
    VkPipelineInputAssemblyStateCreateInfo ia = { VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO };
    VkPipelineViewportStateCreateInfo vp = { VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO };
    VkPipelineRasterizationStateCreateInfo rs = { VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO };
    VkPipelineMultisampleStateCreateInfo ms = { VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO };
    VkPipelineDepthStencilStateCreateInfo ds = { VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO };
    VkPipelineColorBlendAttachmentState ba;
    VkPipelineColorBlendStateCreateInfo cb = { VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO };
    VkDynamicState dyn[2] = { VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR };
    VkPipelineDynamicStateCreateInfo dy = { VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO };
    VkGraphicsPipelineCreateInfo pi = { VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO };
    VkPipeline p = VK_NULL_HANDLE;
    float k = 0;

    memset(st, 0, sizeof st);
    st[0].sType = st[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    st[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    st[0].module = s_vs;
    st[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    st[1].module = s_fs;
    st[1].pSpecializationInfo = &spec;
    st[0].pName = st[1].pName = "main";
    vi.vertexBindingDescriptionCount = 1;
    vi.pVertexBindingDescriptions = &vb;
    vi.vertexAttributeDescriptionCount = 4;
    vi.pVertexAttributeDescriptions = va;
    ia.topology = topo[prim];
    vp.viewportCount = 1;
    vp.scissorCount = 1;
    rs.polygonMode = wire ? VK_POLYGON_MODE_LINE : VK_POLYGON_MODE_FILL;
    /* the winding is judged on the target, where y points down: clockwise is clockwise as seen */
    rs.frontFace = VK_FRONT_FACE_CLOCKWISE;
    rs.cullMode = cull == RDR_CULL_FRONT  ? VK_CULL_MODE_FRONT_BIT
                  : cull == RDR_CULL_BACK ? VK_CULL_MODE_BACK_BIT
                                          : VK_CULL_MODE_NONE;
    rs.lineWidth = 1.0f;
    ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    ds.depthTestEnable = test || write ? VK_TRUE : VK_FALSE;    /* (without the test nothing is written) */
    ds.depthWriteEnable = write ? VK_TRUE : VK_FALSE;
    ds.depthCompareOp = test ? VK_COMPARE_OP_LESS_OR_EQUAL : VK_COMPARE_OP_ALWAYS;
    /* the target's alpha stays 1: what is taken of it (rdr_grab, rdr_read) is a solid picture */
    memset(&ba, 0, sizeof ba);
    ba.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT;
    ba.blendEnable = blend != RDR_BLEND_NONE;
    ba.srcColorBlendFactor = ba.dstColorBlendFactor = VK_BLEND_FACTOR_ONE;
    ba.srcAlphaBlendFactor = ba.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    ba.colorBlendOp = VK_BLEND_OP_ADD;
    ba.alphaBlendOp = VK_BLEND_OP_ADD;
    switch (blend) {
    case RDR_BLEND_AVERAGE:
        ba.srcColorBlendFactor = ba.dstColorBlendFactor = VK_BLEND_FACTOR_CONSTANT_COLOR;
        k = 0.5f;
        break;
    case RDR_BLEND_SUBTRACT:
        ba.colorBlendOp = VK_BLEND_OP_REVERSE_SUBTRACT;
        break;
    case RDR_BLEND_QUARTER:
        ba.srcColorBlendFactor = VK_BLEND_FACTOR_CONSTANT_COLOR;
        k = 0.25f;
        break;
    case RDR_BLEND_ALPHA:
        ba.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
        ba.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        break;
    default:
        break;
    }
    cb.attachmentCount = 1;
    cb.pAttachments = &ba;
    cb.blendConstants[0] = cb.blendConstants[1] = cb.blendConstants[2] = cb.blendConstants[3] = k;
    dy.dynamicStateCount = 2;
    dy.pDynamicStates = dyn;
    pi.stageCount = 2;
    pi.pStages = st;
    pi.pVertexInputState = &vi;
    pi.pInputAssemblyState = &ia;
    pi.pViewportState = &vp;
    pi.pRasterizationState = &rs;
    pi.pMultisampleState = &ms;
    pi.pDepthStencilState = &ds;
    pi.pColorBlendState = &cb;
    pi.pDynamicState = &dy;
    pi.layout = s_playout;
    pi.renderPass = s_pass;
    if (!VK_OK(vkCreateGraphicsPipelines(s_dev, s_pcache, 1, &pi, NULL, &p)))
        return VK_NULL_HANDLE;
    return p;
}

static VkPipeline pipe_for(const rdr_state *s, int prim)
{
    int blend = s->blend <= RDR_BLEND_ALPHA ? s->blend : RDR_BLEND_NONE;
    int cull = prim == RDR_TRIANGLES && s->cull <= RDR_CULL_BACK ? s->cull : RDR_CULL_NONE;
    int wire = prim == RDR_TRIANGLES && s->wireframe && s_wire;
    int test = s->depth_test != 0, write = s->depth_write != 0, atest = s->alpha_test != 0;
    VkPipeline *p = &s_pipes[prim][blend][cull][test][write][atest][wire];
    if (!*p)
        *p = make_pipe(prim, blend, cull, test, write, atest, wire);
    return *p;
}

/* ---- the window ----------------------------------------------------------------------------------------------- */
static int surface_make(void)
{
    s_surface = VK_NULL_HANDLE;
#if defined(__APPLE__)
    {
        PFN_vkCreateMetalSurfaceEXT fn = (PFN_vkCreateMetalSurfaceEXT)s_gipa(s_inst, "vkCreateMetalSurfaceEXT");
        VkMetalSurfaceCreateInfoEXT si = { VK_STRUCTURE_TYPE_METAL_SURFACE_CREATE_INFO_EXT };
        si.pLayer = s_window;                       /* the view's CAMetalLayer */
        return fn && VK_OK(fn(s_inst, &si, NULL, &s_surface));
    }
#elif defined(_WIN32)
    {
        PFN_vkCreateWin32SurfaceKHR fn = (PFN_vkCreateWin32SurfaceKHR)(void *)s_gipa(s_inst, "vkCreateWin32SurfaceKHR");
        VkWin32SurfaceCreateInfoKHR si = { VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR };
        si.hinstance = GetModuleHandleA(NULL);
        si.hwnd = (HWND)s_window;
        return fn && VK_OK(fn(s_inst, &si, NULL, &s_surface));
    }
#elif defined(__linux__)
    return host_linux_vk_surface(s_window, s_inst, &s_surface);
#else
    return 0;
#endif
}

/* the window's size in pixels, as a swapchain must have it; 0 x 0 when it is minimised */
static void window_size(uint32_t *w, uint32_t *h)
{
    VkSurfaceCapabilitiesKHR caps;
    int fw = 0, fh = 0;
    *w = *h = 0;
    if (!s_surface)
        return;
#if defined(__APPLE__)
    host_window_pixels(&fw, &fh);                   /* (this keeps the layer to the view's size) */
#endif
    if (vkGetPhysicalDeviceSurfaceCapabilitiesKHR(s_phys, s_surface, &caps) != VK_SUCCESS)
        return;
    if (caps.currentExtent.width != UINT32_MAX) {
        *w = caps.currentExtent.width;
        *h = caps.currentExtent.height;
        return;
    }
    host_window_pixels(&fw, &fh);                   /* Wayland: the window says */
    if (fw <= 0 || fh <= 0)
        return;
    *w = (uint32_t)fw < caps.minImageExtent.width    ? caps.minImageExtent.width
         : (uint32_t)fw > caps.maxImageExtent.width  ? caps.maxImageExtent.width
                                                     : (uint32_t)fw;
    *h = (uint32_t)fh < caps.minImageExtent.height   ? caps.minImageExtent.height
         : (uint32_t)fh > caps.maxImageExtent.height ? caps.maxImageExtent.height
                                                     : (uint32_t)fh;
}

static void swap_destroy(void)
{
    uint32_t i;
    if (s_swap || s_sem_done)
        queue_idle();
    for (i = 0; s_sem_done && i < s_nswap; i++)
        if (s_sem_done[i])
            vkDestroySemaphore(s_dev, s_sem_done[i], NULL);
    free(s_sem_done);
    free(s_swap_img);
    s_sem_done = NULL;
    s_swap_img = NULL;
    if (s_swap)
        vkDestroySwapchainKHR(s_dev, s_swap, NULL);
    s_swap = VK_NULL_HANDLE;
    s_nswap = s_swap_w = s_swap_h = 0;
    s_swap_stale = 0;
}

static int swap_make(uint32_t w, uint32_t h)
{
    VkSurfaceCapabilitiesKHR caps;
    VkSwapchainCreateInfoKHR ci = { VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR };
    VkSemaphoreCreateInfo sci = { VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO };
    VkSurfaceFormatKHR fmts[64];
    VkPresentModeKHR modes[16];
    uint32_t nf = 64, nm = 16, i;
    swap_destroy();
    if (!w || !h || vkGetPhysicalDeviceSurfaceCapabilitiesKHR(s_phys, s_surface, &caps) != VK_SUCCESS)
        return 0;
    vkGetPhysicalDeviceSurfaceFormatsKHR(s_phys, s_surface, &nf, fmts);
    if (!nf || !(caps.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_DST_BIT))
        return 0;
    ci.imageFormat = fmts[0].format;
    ci.imageColorSpace = fmts[0].colorSpace;
    if (ci.imageFormat == VK_FORMAT_UNDEFINED)      /* any will do */
        ci.imageFormat = VK_FORMAT_B8G8R8A8_UNORM;
    for (i = 0; i < nf; i++)                        /* the game's colours as they are: no conversion */
        if ((fmts[i].format == VK_FORMAT_B8G8R8A8_UNORM || fmts[i].format == VK_FORMAT_R8G8B8A8_UNORM) &&
            fmts[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
            ci.imageFormat = fmts[i].format;
            ci.imageColorSpace = fmts[i].colorSpace;
            break;
        }
    ci.presentMode = VK_PRESENT_MODE_FIFO_KHR;
    if (!s_vsync) {                                 /* mailbox does not tear; immediate is next best */
        vkGetPhysicalDeviceSurfacePresentModesKHR(s_phys, s_surface, &nm, modes);
        for (i = 0; i < nm; i++)
            if (modes[i] == VK_PRESENT_MODE_MAILBOX_KHR ||
                (modes[i] == VK_PRESENT_MODE_IMMEDIATE_KHR && ci.presentMode == VK_PRESENT_MODE_FIFO_KHR))
                ci.presentMode = modes[i];
    }
    ci.surface = s_surface;
    ci.minImageCount = caps.minImageCount > 3 ? caps.minImageCount : 3;      /* (with two, a compositor that keeps one
                                                                              * would halve the rate) */
    if (ci.presentMode == VK_PRESENT_MODE_MAILBOX_KHR && ci.minImageCount < 3)
        ci.minImageCount = 3;
    if (caps.maxImageCount && ci.minImageCount > caps.maxImageCount)
        ci.minImageCount = caps.maxImageCount;
    ci.imageExtent.width = w;
    ci.imageExtent.height = h;
    ci.imageArrayLayers = 1;
    ci.imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    if (caps.supportedUsageFlags & VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT)
        ci.imageUsage |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    ci.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    ci.preTransform = (caps.supportedTransforms & VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR)
                          ? VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR : caps.currentTransform;
    ci.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    if (!(caps.supportedCompositeAlpha & VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR))    /* (our alpha is 1 anyway) */
        ci.compositeAlpha = (VkCompositeAlphaFlagBitsKHR)(caps.supportedCompositeAlpha & (~caps.supportedCompositeAlpha + 1));
    ci.clipped = VK_TRUE;
    if (!VK_OK(vkCreateSwapchainKHR(s_dev, &ci, NULL, &s_swap))) {
        s_swap = VK_NULL_HANDLE;
        return 0;
    }
    s_swap_fmt = ci.imageFormat;
    s_swap_w = w;
    s_swap_h = h;
    vkGetSwapchainImagesKHR(s_dev, s_swap, &s_nswap, NULL);
    s_swap_img = (VkImage *)grow(NULL, sizeof *s_swap_img * (s_nswap + 1));
    s_sem_done = (VkSemaphore *)grow(NULL, sizeof *s_sem_done * (s_nswap + 1));
    memset(s_sem_done, 0, sizeof *s_sem_done * (s_nswap + 1));
    vkGetSwapchainImagesKHR(s_dev, s_swap, &s_nswap, s_swap_img);
    for (i = 0; i < s_nswap; i++)
        if (!VK_OK(vkCreateSemaphore(s_dev, &sci, NULL, &s_sem_done[i]))) {
            s_sem_done[i] = VK_NULL_HANDLE;
            swap_destroy();
            return 0;
        }
    return 1;
}

/* the window there is now, if it is another than before */
static void window_follow(void *w)
{
    if (!s_windowed || w == s_window)
        return;
    swap_destroy();
    if (s_surface)
        vkDestroySurfaceKHR(s_inst, s_surface, NULL);
    s_surface = VK_NULL_HANDLE;
    s_window = w;
}

/* an image of the window to copy into; 0: the window shows nothing now */
static int swap_acquire(uint32_t *img)
{
    int tries;
    uint32_t w, h;
    if (!s_window || !host_window_visible())        /* a hidden window may never give an image */
        return 0;
    for (tries = 0; tries < 3; tries++) {
        VkResult r;
        if (!s_surface && !surface_make())
            return 0;
        window_size(&w, &h);
        if (!w || !h)
            return 0;
        if ((!s_swap || s_swap_stale || w != s_swap_w || h != s_swap_h) && !swap_make(w, h))
            return 0;
        r = vkAcquireNextImageKHR(s_dev, s_swap, 1000000000u, s_fr->acquire, VK_NULL_HANDLE, img);
        if (r == VK_SUCCESS)
            return 1;
        if (r == VK_SUBOPTIMAL_KHR) {
#if !defined(__ANDROID__)                           /* (there it means a display held the other way, which the system turns) */
            /* it still shows. Made again, but not every frame: some systems never call it optimal */
            if (s_serial - s_subopt > 60) {
                s_subopt = s_serial;
                s_swap_stale = 1;
            }
#endif
            return 1;
        }
        if (r == VK_ERROR_SURFACE_LOST_KHR) {
            swap_destroy();
            vkDestroySurfaceKHR(s_inst, s_surface, NULL);
            s_surface = VK_NULL_HANDLE;
        } else if (r == VK_ERROR_OUT_OF_DATE_KHR)
            s_swap_stale = 1;
        else {
            if (r != VK_TIMEOUT && r != VK_NOT_READY)
                vk_check(r, "vkAcquireNextImageKHR");
            return 0;
        }
    }
    return 0;
}

/* ---- start-up ------------------------------------------------------------------------------------------------------ */
static int load_lib(void)
{
    if (s_gipa)
        return 1;
#if defined(_WIN32)
    {
        HMODULE m = LoadLibraryA("vulkan-1.dll");
        s_gipa = m ? (PFN_vkGetInstanceProcAddr)(void *)GetProcAddress(m, "vkGetInstanceProcAddr") : NULL;
    }
#else
    {
#if defined(__APPLE__)
        static const char *const names[] = { "libvulkan.1.dylib", "libMoltenVK.dylib",
                                             "@executable_path/../Frameworks/libvulkan.1.dylib",
                                             "@executable_path/../Frameworks/libMoltenVK.dylib",
                                             "/opt/homebrew/lib/libvulkan.1.dylib", "/opt/homebrew/lib/libMoltenVK.dylib",
                                             "/usr/local/lib/libvulkan.1.dylib", "/usr/local/lib/libMoltenVK.dylib" };
#else
        static const char *const names[] = { "libvulkan.so.1", "libvulkan.so" };
#endif
        size_t i;
        for (i = 0; !s_gipa && i < sizeof names / sizeof names[0]; i++) {
            void *m = dlopen(names[i], RTLD_NOW | RTLD_LOCAL);
            if (m)
                s_gipa = (PFN_vkGetInstanceProcAddr)dlsym(m, "vkGetInstanceProcAddr");
        }
    }
#endif
    if (!s_gipa)
        fprintf(stderr, "rdr_vulkan: there is no Vulkan on this machine\n");
    return s_gipa != NULL;
}

static int has_ext(const VkExtensionProperties *e, uint32_t n, const char *name)
{
    uint32_t i;
    for (i = 0; i < n; i++)
        if (!strcmp(e[i].extensionName, name))
            return 1;
    return 0;
}

static int make_instance(void)
{
    VkApplicationInfo app = { VK_STRUCTURE_TYPE_APPLICATION_INFO };
    VkInstanceCreateInfo ci = { VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO };
    static VkExtensionProperties ext[256];
    uint32_t n = 256, nw = 0, ns = 0, i;
    const char *want[16];
    const char *const *surf = NULL;
#if defined(__APPLE__)
    static const char *const k_surf[] = { VK_KHR_SURFACE_EXTENSION_NAME, VK_EXT_METAL_SURFACE_EXTENSION_NAME };
#elif defined(_WIN32)
    static const char *const k_surf[] = { VK_KHR_SURFACE_EXTENSION_NAME, VK_KHR_WIN32_SURFACE_EXTENSION_NAME };
#endif

#define X(f) if (!(f = (PFN_##f)(void *)s_gipa(NULL, #f))) return 0;
    GLOBAL_FNS(X)
#undef X
    vkEnumerateInstanceExtensionProperties(NULL, &n, ext);
    if (s_window) {
#if defined(__linux__)
        if (!host_linux_vk_extensions(&surf, &ns) || ns > 8)
            return 0;
#elif defined(__APPLE__) || defined(_WIN32)
        surf = k_surf;
        ns = 2;
#endif
        for (i = 0; i < ns; i++) {
            if (!has_ext(ext, n, surf[i])) {
                fprintf(stderr, "rdr_vulkan: no %s\n", surf[i]);
                return 0;
            }
            want[nw++] = surf[i];
        }
    }
    if (has_ext(ext, n, VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME)) {   /* MoltenVK is listed only if asked for */
        want[nw++] = VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME;
        ci.flags |= VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
    }
    if (has_ext(ext, n, VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME))
        want[nw++] = VK_KHR_GET_PHYSICAL_DEVICE_PROPERTIES_2_EXTENSION_NAME;    /* (its device side needs it) */
    app.pApplicationName = "Final Fantasy VII";
    app.apiVersion = VK_API_VERSION_1_0;
    ci.pApplicationInfo = &app;
    ci.enabledExtensionCount = nw;
    ci.ppEnabledExtensionNames = want;
    if (!VK_OK(vkCreateInstance(&ci, NULL, &s_inst))) {
        s_inst = VK_NULL_HANDLE;
        return 0;
    }
#define X(f) if (!(f = (PFN_##f)(void *)s_gipa(s_inst, #f))) return 0;
    INSTANCE_FNS(X)
    if (s_window) {
        SURFACE_FNS(X)
    }
#undef X
    return 1;
}

/* the family of a queue that draws, and presents to the window; -1: d has none */
static int queue_family(VkPhysicalDevice d)
{
    VkQueueFamilyProperties qf[32];
    uint32_t nq = 32, j;
    int graphics = -1;
    vkGetPhysicalDeviceQueueFamilyProperties(d, &nq, qf);
    for (j = 0; j < nq; j++) {
        VkBool32 pres = VK_TRUE;
        if (s_surface && vkGetPhysicalDeviceSurfaceSupportKHR(d, j, s_surface, &pres) != VK_SUCCESS)
            pres = VK_FALSE;
        if ((qf[j].queueFlags & VK_QUEUE_GRAPHICS_BIT) && pres) {
            if (qf[j].queueFlags & VK_QUEUE_COMPUTE_BIT)
                return (int)j;
            if (graphics < 0)
                graphics = (int)j;
        }
    }
    return graphics;
}

#ifdef FF7_FILM_COMPUTE
/* Where the films' net runs: a family that only computes, else a second queue of the renderer's family, else its
 * only one. The number of the queue in its family; s_can_compute is 0 where nothing computes. */
static uint32_t film_family(const VkPhysicalDeviceProperties *pr)
{
    VkQueueFamilyProperties qf[32];
    uint32_t n = 32, i;
    vkGetPhysicalDeviceQueueFamilyProperties(s_phys, &n, qf);
    s_film_family = s_qfam;
    s_can_compute = pr->deviceType != VK_PHYSICAL_DEVICE_TYPE_CPU;
    for (i = 0; i < n; i++)
        if (i != s_qfam && qf[i].queueCount && (qf[i].queueFlags & (VK_QUEUE_COMPUTE_BIT | VK_QUEUE_GRAPHICS_BIT)) == VK_QUEUE_COMPUTE_BIT) {
            s_film_family = i;
            return 0;
        }
    s_can_compute = s_can_compute && s_qfam < n && (qf[s_qfam].queueFlags & VK_QUEUE_COMPUTE_BIT);
    return s_can_compute && qf[s_qfam].queueCount > 1 ? 1 : 0;
}
#endif

static int make_device(void)
{
    static const VkFormat deps[] = { VK_FORMAT_D32_SFLOAT, VK_FORMAT_X8_D24_UNORM_PACK32 };    /* one is always there */
    static VkExtensionProperties ext[512];
    VkPhysicalDevice devs[16];
    uint32_t nd = 16, ne, nw = 0, i;
    float prio[2] = { 1.0f, 0.5f };                 /* the game's pictures before the film's */
    int best = -1;
    VkDeviceQueueCreateInfo qi[2] = { { VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO } };
    VkDeviceCreateInfo ci = { VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO };
    VkPhysicalDeviceFeatures have, on;
    VkPhysicalDeviceProperties pr;
    const char *want[2];
    VkResult r = vkEnumeratePhysicalDevices(s_inst, &nd, devs);

    if (r != VK_SUCCESS && r != VK_INCOMPLETE)
        nd = 0;
    s_phys = VK_NULL_HANDLE;
    for (i = 0; i < nd; i++) {                      /* a card of its own before a built-in one, a CPU last */
        int q = queue_family(devs[i]), score;
        ne = 512;
        vkEnumerateDeviceExtensionProperties(devs[i], NULL, &ne, ext);
        if (q < 0 || (s_surface && !has_ext(ext, ne, VK_KHR_SWAPCHAIN_EXTENSION_NAME)))
            continue;
        vkGetPhysicalDeviceProperties(devs[i], &pr);
        score = pr.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU     ? 4
                : pr.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU ? 3
                : pr.deviceType == VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU    ? 2
                : pr.deviceType == VK_PHYSICAL_DEVICE_TYPE_CPU            ? 0
                                                                          : 1;
        if (score > best) {
            best = score;
            s_phys = devs[i];
            s_qfam = (uint32_t)q;
        }
    }
    if (!s_phys) {
        fprintf(stderr, "rdr_vulkan: no device draws here\n");
        return 0;
    }
    vkGetPhysicalDeviceProperties(s_phys, &pr);
    vkGetPhysicalDeviceMemoryProperties(s_phys, &s_memprops);
    vkGetPhysicalDeviceFeatures(s_phys, &have);
    s_max_dim = (int)pr.limits.maxImageDimension2D;
    s_dep_fmt = VK_FORMAT_UNDEFINED;
    for (i = 0; i < 2 && !s_dep_fmt; i++) {
        VkFormatProperties fp;
        vkGetPhysicalDeviceFormatProperties(s_phys, deps[i], &fp);
        if (fp.optimalTilingFeatures & VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT)
            s_dep_fmt = deps[i];
    }
    if (!s_dep_fmt)
        return 0;
    ne = 512;
    vkEnumerateDeviceExtensionProperties(s_phys, NULL, &ne, ext);
    if (s_surface)
        want[nw++] = VK_KHR_SWAPCHAIN_EXTENSION_NAME;
    if (has_ext(ext, ne, "VK_KHR_portability_subset"))
        want[nw++] = "VK_KHR_portability_subset";
    memset(&on, 0, sizeof on);
    on.fillModeNonSolid = have.fillModeNonSolid;
    s_wire = have.fillModeNonSolid != VK_FALSE;
    if (!s_wire)
        fprintf(stderr, "rdr_vulkan: %s has no wireframe: such draws are filled\n", pr.deviceName);
    qi[0].queueFamilyIndex = s_qfam;
    qi[0].queueCount = 1;
    qi[0].pQueuePriorities = prio;
    ci.queueCreateInfoCount = 1;
    ci.pQueueCreateInfos = qi;
#ifdef FF7_FILM_COMPUTE
    uint32_t film_index = film_family(&pr);
    if (s_film_family != s_qfam) {
        qi[1] = qi[0];
        qi[1].queueFamilyIndex = s_film_family;
        qi[1].pQueuePriorities = prio + 1;
        ci.queueCreateInfoCount = 2;
    } else {
        qi[0].queueCount = film_index + 1;
    }
#endif
    ci.enabledExtensionCount = nw;
    ci.ppEnabledExtensionNames = want;
    ci.pEnabledFeatures = &on;
    if (!VK_OK(vkCreateDevice(s_phys, &ci, NULL, &s_dev))) {
        s_dev = VK_NULL_HANDLE;
        return 0;
    }
#define X(f) if (!(f = (PFN_##f)(void *)vkGetDeviceProcAddr(s_dev, #f))) return 0;
    DEVICE_FNS(X)
    if (s_surface) {
        SWAP_FNS(X)
    }
#undef X
    vkGetDeviceQueue(s_dev, s_qfam, 0, &s_queue);
#ifdef FF7_FILM_COMPUTE
    vkGetDeviceQueue(s_dev, s_film_family, film_index, &s_film_queue);
    s_queue_lock = host_mutex_new();
    s_can_compute = s_can_compute && s_queue_lock;
    fprintf(stderr, "rdr: films on %s queue\n", s_film_queue == s_queue ? "the renderer's" : "their own");
#endif
    fprintf(stderr, "rdr: vulkan on %s\n", pr.deviceName);
    return 1;
}

static int make_layouts(void)
{
    VkDescriptorSetLayoutBinding b;
    VkDescriptorSetLayoutCreateInfo li = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO };
    VkDescriptorSetLayout lays[2];
    VkPushConstantRange pc = { VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(push) };
    VkPipelineLayoutCreateInfo pl = { VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO };
    VkDescriptorPoolSize ps = { VK_DESCRIPTOR_TYPE_SAMPLER, 4 };
    VkDescriptorPoolCreateInfo pi = { VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO };
    VkDescriptorSetAllocateInfo da = { VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO };
    VkPipelineCacheCreateInfo pci = { VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO };
    VkShaderModuleCreateInfo mi = { VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO };
    int l, c;

    memset(&b, 0, sizeof b);
    b.descriptorCount = 1;
    b.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
    li.bindingCount = 1;
    li.pBindings = &b;
    b.descriptorType = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
    if (!VK_OK(vkCreateDescriptorSetLayout(s_dev, &li, NULL, &s_lay_tex)))
        return 0;
    b.descriptorType = VK_DESCRIPTOR_TYPE_SAMPLER;
    if (!VK_OK(vkCreateDescriptorSetLayout(s_dev, &li, NULL, &s_lay_smp)))
        return 0;
    lays[0] = s_lay_tex;
    lays[1] = s_lay_smp;
    pl.setLayoutCount = 2;
    pl.pSetLayouts = lays;
    pl.pushConstantRangeCount = 1;
    pl.pPushConstantRanges = &pc;
    if (!VK_OK(vkCreatePipelineLayout(s_dev, &pl, NULL, &s_playout)))
        return 0;
    pi.maxSets = 4;
    pi.poolSizeCount = 1;
    pi.pPoolSizes = &ps;
    if (!VK_OK(vkCreateDescriptorPool(s_dev, &pi, NULL, &s_smp_pool)))
        return 0;
    da.descriptorPool = s_smp_pool;
    da.descriptorSetCount = 1;
    da.pSetLayouts = &s_lay_smp;
    for (l = 0; l < 2; l++)
        for (c = 0; c < 2; c++) {
            VkSamplerCreateInfo si = { VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO };
            VkDescriptorImageInfo di;
            VkWriteDescriptorSet wr = { VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET };
            si.magFilter = si.minFilter = l ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
            si.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
            si.addressModeU = si.addressModeV = si.addressModeW =
                c ? VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE : VK_SAMPLER_ADDRESS_MODE_REPEAT;
            if (!VK_OK(vkCreateSampler(s_dev, &si, NULL, &s_smp[l][c])) ||
                !VK_OK(vkAllocateDescriptorSets(s_dev, &da, &s_set_smp[l][c])))
                return 0;
            memset(&di, 0, sizeof di);
            di.sampler = s_smp[l][c];
            wr.dstSet = s_set_smp[l][c];
            wr.descriptorCount = 1;
            wr.descriptorType = VK_DESCRIPTOR_TYPE_SAMPLER;
            wr.pImageInfo = &di;
            vkUpdateDescriptorSets(s_dev, 1, &wr, 0, NULL);
        }
    if (vkCreatePipelineCache(s_dev, &pci, NULL, &s_pcache) != VK_SUCCESS)
        s_pcache = VK_NULL_HANDLE;                  /* (only slower) */
    mi.codeSize = sizeof k_draw_vert;
    mi.pCode = k_draw_vert;
    if (!VK_OK(vkCreateShaderModule(s_dev, &mi, NULL, &s_vs)))
        return 0;
    mi.codeSize = sizeof k_draw_frag;
    mi.pCode = k_draw_frag;
    return VK_OK(vkCreateShaderModule(s_dev, &mi, NULL, &s_fs));
}

static int make_frames(void)
{
    VkCommandPoolCreateInfo pi = { VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO };
    VkCommandBufferAllocateInfo ai = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO };
    VkFenceCreateInfo fi = { VK_STRUCTURE_TYPE_FENCE_CREATE_INFO };
    VkSemaphoreCreateInfo si = { VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO };
    int f;
    pi.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    pi.queueFamilyIndex = s_qfam;
    if (!VK_OK(vkCreateCommandPool(s_dev, &pi, NULL, &s_pool)))
        return 0;
    ai.commandPool = s_pool;
    ai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    ai.commandBufferCount = 1;
    for (f = 0; f < FRAMES; f++) {
        vframe *fr = &s_f[f];
        fr->vtx.least = (VkDeviceSize)4 << 20;
        fr->idx.least = (VkDeviceSize)1 << 20;
        fr->stage.least = (VkDeviceSize)4 << 20;
        if (!VK_OK(vkAllocateCommandBuffers(s_dev, &ai, &fr->cmd)) ||
            !VK_OK(vkAllocateCommandBuffers(s_dev, &ai, &fr->upcmd)) ||
            !VK_OK(vkAllocateCommandBuffers(s_dev, &ai, &fr->shcmd)) ||
            !VK_OK(vkCreateFence(s_dev, &fi, NULL, &fr->fence)) ||
            !VK_OK(vkCreateSemaphore(s_dev, &si, NULL, &fr->acquire)))
            return 0;
    }
    return 1;
}

int rdr_open(void *window, int w, int h, int vsync)
{
    static const uint8_t white[4] = { 255, 255, 255, 255 };
    rdr_close();
    s_window = window;
    s_windowed = window != NULL;
    s_vsync = vsync;
    s_off_w = w > 0 ? w : 640;
    s_off_h = h > 0 ? h : 480;
    if (load_lib() && make_instance() && (!s_window || surface_make()) && make_device() && make_pass() &&
        make_layouts() && make_frames()) {
        s_captex = 256;
        s_tex = (vtex *)grow(NULL, sizeof *s_tex * (size_t)s_captex);
        memset(&s_tex[0], 0, sizeof *s_tex);
        s_ntex = 1;
        frame_open();
        s_open_ok = tex_make(&s_tex[0], 1, 1) && upload(up_begin(), &s_tex[0], 1, white, 0, 0, 1, 1, 4);
    }
    if (!s_open_ok)
        rdr_close();
    return s_open_ok;
}

/* everything, or as much as rdr_open had made */
void rdr_close(void)
{
    int i;
    VkPipeline *p = &s_pipes[0][0][0][0][0][0][0];
    if (s_dev && s_pool) {                          /* (s_pool: the device's functions are there) */
        queue_idle();
        if (s_swap || s_sem_done)
            swap_destroy();
        for (i = 0; i < s_ntex; i++)
            pic_destroy(&s_tex[i]);
        pic_destroy(&s_col);
        pic_destroy(&s_dep);
        for (i = 0; i < FRAMES; i++) {
            vframe *f = &s_f[i];
            while (f->ndead)
                pic_destroy(&f->dead[--f->ndead]);
            free(f->dead);
            arena_free(&f->vtx);
            arena_free(&f->idx);
            arena_free(&f->stage);
            if (f->fence)
                vkDestroyFence(s_dev, f->fence, NULL);
            if (f->acquire)
                vkDestroySemaphore(s_dev, f->acquire, NULL);
        }
        vkDestroyCommandPool(s_dev, s_pool, NULL);
        for (i = 0; i < s_nblocks; i++)
            if (s_blocks[i].mem)
                vkFreeMemory(s_dev, s_blocks[i].mem, NULL);
        for (i = 0; i < s_npools; i++)
            vkDestroyDescriptorPool(s_dev, s_pools[i], NULL);
    }
    if (s_dev && s_pass) {
        for (i = 0; i < (int)(sizeof s_pipes / sizeof *p); i++)
            if (p[i])
                vkDestroyPipeline(s_dev, p[i], NULL);
        for (i = 0; i < 4; i++)
            if (s_smp[i >> 1][i & 1])
                vkDestroySampler(s_dev, s_smp[i >> 1][i & 1], NULL);
        if (s_vs)
            vkDestroyShaderModule(s_dev, s_vs, NULL);
        if (s_fs)
            vkDestroyShaderModule(s_dev, s_fs, NULL);
        if (s_pcache)
            vkDestroyPipelineCache(s_dev, s_pcache, NULL);
        if (s_smp_pool)
            vkDestroyDescriptorPool(s_dev, s_smp_pool, NULL);
        if (s_playout)
            vkDestroyPipelineLayout(s_dev, s_playout, NULL);
        if (s_lay_tex)
            vkDestroyDescriptorSetLayout(s_dev, s_lay_tex, NULL);
        if (s_lay_smp)
            vkDestroyDescriptorSetLayout(s_dev, s_lay_smp, NULL);
        vkDestroyRenderPass(s_dev, s_pass, NULL);
    }
#ifdef FF7_FILM_COMPUTE
    s_can_compute = 0;
    if (s_queue_lock)
        host_mutex_free(s_queue_lock);
    s_queue_lock = NULL;
#endif
    if (s_dev && vkDestroyDevice)
        vkDestroyDevice(s_dev, NULL);
    if (s_inst && s_surface && vkDestroySurfaceKHR)
        vkDestroySurfaceKHR(s_inst, s_surface, NULL);
    /* The instance stays until the program is over. With it the loader takes the driver out of memory, and a driver
     * may have work left for when a thread that drew ends (Mesa's does): that would run into nothing. */
    free(s_tex);
    free(s_blocks);
    free(s_pools);
    free(s_pool_left);
    s_tex = NULL;
    s_blocks = NULL;
    s_pools = NULL;
    s_pool_left = NULL;
    s_ntex = s_captex = s_nblocks = s_npools = 0;
    memset(s_f, 0, sizeof s_f);
    memset(s_pipes, 0, sizeof s_pipes);
    memset(s_smp, 0, sizeof s_smp);
    memset(&s_b, 0, sizeof s_b);
    memset(&s_col, 0, sizeof s_col);
    memset(&s_dep, 0, sizeof s_dep);
    s_vs = s_fs = VK_NULL_HANDLE;
    s_pcache = VK_NULL_HANDLE;
    s_smp_pool = VK_NULL_HANDLE;
    s_playout = VK_NULL_HANDLE;
    s_lay_tex = s_lay_smp = VK_NULL_HANDLE;
    s_pass = VK_NULL_HANDLE;
    s_pool = VK_NULL_HANDLE;
    s_surface = VK_NULL_HANDLE;
    s_dev = VK_NULL_HANDLE;
    s_inst = VK_NULL_HANDLE;
    s_window = NULL;
    s_windowed = 0;
    s_fr = s_f;
    s_open = s_up_rec = s_recording = s_in_pass = 0;
    s_open_ok = s_lost = 0;
}

const char *rdr_name(void) { return "Vulkan"; }

/* the size the next frame will have; within a frame, the size it has */
static void next_size(int *w, int *h)
{
    uint32_t ww = 0, wh = 0;
    if (s_windowed) {
        window_size(&ww, &wh);
        if (ww && wh) {
            *w = (int)ww < s_max_dim ? (int)ww : s_max_dim;
            *h = (int)wh < s_max_dim ? (int)wh : s_max_dim;
            return;
        }
        if (s_col.image) {                          /* minimised: as it was */
            *w = s_col.w;
            *h = s_col.h;
            return;
        }
    }
    *w = s_off_w;
    *h = s_off_h;
}

void rdr_target(int *w, int *h)
{
    if (!s_open_ok)
        *w = *h = 0;
    else if (s_recording) {
        *w = s_col.w;
        *h = s_col.h;
    } else
        next_size(w, h);
}

/* ---- drawing -------------------------------------------------------------------------------------------------------- */
void rdr_begin(void)
{
    int w, h, fresh = 0;
    VkViewport v;
    if (!s_open_ok || s_lost || s_recording)
        return;
    frame_open();
    next_size(&w, &h);
    if (!s_col.image || w != s_col.w || h != s_col.h) {
        if (targets_make(w, h))
            fresh = 1;
        else if (!s_col.image)
            return;
    }
    cmd_begin(s_fr->cmd);
    s_recording = 1;
    memset(&s_bound, 0, sizeof s_bound);
    s_b.count = 0;
    v.x = v.y = 0;
    v.width = (float)s_col.w;
    v.height = (float)s_col.h;
    v.minDepth = 0;
    v.maxDepth = 1;
    vkCmdSetViewport(s_fr->cmd, 0, 1, &v);
    if (fresh) {
        static const float black[4] = { 0, 0, 0, 1 };
        barrier(s_fr->cmd, s_col.image, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_UNDEFINED,
                VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, 0, TARGET_STAGES,
                TARGET_ACCESS);
        barrier(s_fr->cmd, s_dep.image, VK_IMAGE_ASPECT_DEPTH_BIT, VK_IMAGE_LAYOUT_UNDEFINED,
                VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, 0,
                VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT,
                VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT);
        rdr_clear(black, 1, 1, NULL);
    }
}

/* a scissor kept to the target; 0: nothing is left of it */
static int scissor(int32_t x0, int32_t y0, int32_t x1, int32_t y1, VkRect2D *r)
{
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x1 > s_col.w)
        x1 = s_col.w;
    if (y1 > s_col.h)
        y1 = s_col.h;
    if (x0 >= x1 || y0 >= y1)
        return 0;
    r->offset.x = x0;
    r->offset.y = y0;
    r->extent.width = (uint32_t)(x1 - x0);
    r->extent.height = (uint32_t)(y1 - y0);
    return 1;
}

void rdr_clear(const float rgba[4], int colour, int depth, const int32_t sc[4])
{
    VkClearAttachment at[2];
    VkClearRect r;
    uint32_t n = 0;
    if (!s_recording || (!colour && !depth))
        return;
    memset(&r, 0, sizeof r);
    r.layerCount = 1;
    if (sc ? !scissor(sc[0], sc[1], sc[2], sc[3], &r.rect) : !scissor(0, 0, s_col.w, s_col.h, &r.rect))
        return;
    memset(at, 0, sizeof at);
    if (colour) {
        at[n].aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        if (rgba)
            memcpy(at[n].clearValue.color.float32, rgba, 3 * sizeof(float));
        at[n].clearValue.color.float32[3] = 1.0f;   /* the target's alpha stays 1 */
        n++;
    }
    if (depth) {
        at[n].aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
        at[n].clearValue.depthStencil.depth = 1.0f;
        n++;
    }
    flush();
    pass_begin();
    vkCmdClearAttachments(s_fr->cmd, n, at, 1, &r);
}

/* the gathered draw, into the command buffer */
static void flush(void)
{
    VkCommandBuffer c = s_fr->cmd;
    uint32_t n = (uint32_t)s_b.count;
    VkDeviceSize zero = 0;
    if (!n)
        return;
    s_b.count = 0;
    pass_begin();
    if (s_bound.pipe != s_b.pipe) {
        vkCmdBindPipeline(c, VK_PIPELINE_BIND_POINT_GRAPHICS, s_b.pipe);
        s_bound.pipe = s_b.pipe;
    }
    if (s_bound.tex != s_b.tex || s_bound.smp != s_b.smp) {
        VkDescriptorSet sets[2];
        sets[0] = s_b.tex;
        sets[1] = s_b.smp;
        vkCmdBindDescriptorSets(c, VK_PIPELINE_BIND_POINT_GRAPHICS, s_playout, 0, 2, sets, 0, NULL);
        s_bound.tex = s_b.tex;
        s_bound.smp = s_b.smp;
    }
    if (memcmp(&s_bound.sc, &s_b.sc, sizeof s_b.sc)) {
        vkCmdSetScissor(c, 0, 1, &s_b.sc);
        s_bound.sc = s_b.sc;
    }
    if (!s_bound.pc_set || memcmp(&s_bound.pc, &s_b.pc, sizeof s_b.pc)) {
        vkCmdPushConstants(c, s_playout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof s_b.pc, &s_b.pc);
        s_bound.pc = s_b.pc;
        s_bound.pc_set = 1;
    }
    if (s_bound.vbuf != s_b.vbuf) {
        vkCmdBindVertexBuffers(c, 0, 1, &s_b.vbuf, &zero);
        s_bound.vbuf = s_b.vbuf;
    }
    if (s_b.indexed) {
        if (s_bound.ibuf != s_b.ibuf) {
            vkCmdBindIndexBuffer(c, s_b.ibuf, 0, VK_INDEX_TYPE_UINT32);
            s_bound.ibuf = s_b.ibuf;
        }
        vkCmdDrawIndexed(c, n, 1, s_b.first, 0, 0);
    } else
        vkCmdDraw(c, n, 1, s_b.first, 0);
}

void rdr_draw(const rdr_state *s, int prim, const rdr_vertex *v, int nv, const uint32_t *index, int n)
{
    VkDeviceSize voff = 0, ioff = 0;
    chunk *vc, *ic;
    VkBuffer vbuf, ibuf = VK_NULL_HANDLE;
    uint32_t base, first, *o;
    int i, same;

    if (!s_recording || prim < RDR_TRIANGLES || prim > RDR_POINTS)
        return;
    if (prim == RDR_TRIANGLES)                      /* whole ones only: draws are joined */
        n -= n % 3;
    else if (prim == RDR_LINES)
        n -= n % 2;
    if (!index)
        nv = n;
    if (n <= 0 || nv <= 0)
        return;

    /* the same state as the draw before it, as most are: only the vertices are new */
    same = s_b.count && s_b.prim == prim && s_b.indexed == (index != NULL) && !memcmp(&s_b.st, s, sizeof *s);
    if (!same) {
        VkRect2D sc;
        VkPipeline p;
        vtex *t;
        if (!scissor(s->sx0, s->sy0, s->sx1, s->sy1, &sc) || !(p = pipe_for(s, prim)))
            return;
        flush();
        t = &s_tex[s->texture < (uint32_t)s_ntex && s_tex[s->texture].image ? s->texture : 0];
        t->drawn = s_serial;
        s_b.prim = prim;
        s_b.indexed = index != NULL;
        s_b.st = *s;
        s_b.pipe = p;
        s_b.tex = t->set;
        s_b.smp = s_set_smp[s->linear != 0][s->clamp != 0];
        s_b.sc = sc;
        memset(&s_b.pc, 0, sizeof s_b.pc);
        if (s->fog) {
            for (i = 0; i < 3; i++)
                s_b.pc.fog[i] = s->fog_rgb[i] / 255.0f;
            s_b.pc.fog[3] = 1.0f;
        }
        if (s->alpha_test)                          /* a hair over, so that an alpha equal to it fails for certain */
            s_b.pc.ref = (s->alpha_ref + 1.0f / 256) / 255.0f;
        s_b.pc.film = s->film;
        s_b.pc.film_size[0] = s->film_w;
        s_b.pc.film_size[1] = s->film_h;
        memcpy(s_b.pc.film_at, s->film_at, sizeof s_b.pc.film_at);
    }

    vc = arena_take(&s_fr->vtx, (VkDeviceSize)nv * sizeof *v, sizeof *v, &voff);
    if (!vc)
        return;
    memcpy(vc->map + voff, v, (size_t)nv * sizeof *v);
    vbuf = vc->buf;
    base = (uint32_t)(voff / sizeof *v);
    first = base;
    if (index) {
        ic = arena_take(&s_fr->idx, (VkDeviceSize)n * 4, 4, &ioff);
        if (!ic)
            return;
        o = (uint32_t *)(void *)(ic->map + ioff);
        for (i = 0; i < n; i++)
            o[i] = base + (index[i] < (uint32_t)nv ? index[i] : 0);
        ibuf = ic->buf;
        first = (uint32_t)(ioff / 4);
    }
    /* joined when they are one run in the same buffers */
    if (s_b.count && (vbuf != s_b.vbuf || ibuf != s_b.ibuf || first != s_b.first + (uint32_t)s_b.count))
        flush();
    if (!s_b.count) {
        s_b.vbuf = vbuf;
        s_b.ibuf = ibuf;
        s_b.first = first;
    }
    s_b.count += n;
}

uint32_t rdr_grab(uint32_t id)
{
    VkCommandBuffer c;
    VkImageCopy cp;
    vtex *t;
    if (!s_open_ok || s_lost || !(s_recording || s_col.drawn))
        return id;
    id = tex_slot(id);
    frame_open();
    if (s_recording)
        pass_end();                                 /* the next draw starts it again, colour and depth as they were */
    /* the copy is in order with the draws, so a picture of the same size can be written over */
    if (!tex_ready(id, s_col.w, s_col.h, s_recording))
        return 0;
    t = &s_tex[id];
    c = s_recording ? s_fr->cmd : up_begin();       /* between frames: the last one, whole */
    col_to_copy(c);
    tex_to_copy(c, t->image, 1);
    memset(&cp, 0, sizeof cp);
    cp.srcSubresource.aspectMask = cp.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    cp.srcSubresource.layerCount = cp.dstSubresource.layerCount = 1;
    cp.extent.width = (uint32_t)s_col.w;
    cp.extent.height = (uint32_t)s_col.h;
    cp.extent.depth = 1;
    vkCmdCopyImage(c, s_col.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, t->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                   1, &cp);
    tex_to_read(c, t->image);
    col_to_draw(c);
    if (s_recording)
        t->drawn = s_serial;                        /* what is written to it next comes after this */
    return id;
}

/* ---- the end of a frame ------------------------------------------------------------------------------------------------ */
/* the target onto the window's image */
static void show(VkCommandBuffer c, VkImage img)
{
    VkImageBlit b;
    int same = s_swap_w == (uint32_t)s_col.w && s_swap_h == (uint32_t)s_col.h;
    col_to_copy(c);
    barrier(c, img, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            VK_PIPELINE_STAGE_TRANSFER_BIT, 0, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_ACCESS_TRANSFER_WRITE_BIT);
    memset(&b, 0, sizeof b);
    b.srcSubresource.aspectMask = b.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    b.srcSubresource.layerCount = b.dstSubresource.layerCount = 1;
    b.srcOffsets[1].x = s_col.w;
    b.srcOffsets[1].y = s_col.h;
    b.srcOffsets[1].z = 1;
    b.dstOffsets[1].x = (int32_t)s_swap_w;
    b.dstOffsets[1].y = (int32_t)s_swap_h;
    b.dstOffsets[1].z = 1;
    if (same && s_swap_fmt == FMT) {
        VkImageCopy cp;
        memset(&cp, 0, sizeof cp);
        cp.srcSubresource = b.srcSubresource;
        cp.dstSubresource = b.dstSubresource;
        cp.extent.width = s_swap_w;
        cp.extent.height = s_swap_h;
        cp.extent.depth = 1;
        vkCmdCopyImage(c, s_col.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                       1, &cp);
    } else                                          /* another order of the channels, still pixel for pixel; or the
                                                     * window changed under this one frame, which is stretched to it */
        vkCmdBlitImage(c, s_col.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                       1, &b, same ? VK_FILTER_NEAREST : VK_FILTER_LINEAR);
    barrier(c, img, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
            VK_PIPELINE_STAGE_TRANSFER_BIT, VK_ACCESS_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, 0);
    col_to_draw(c);
}

void rdr_present(void)
{
    VkSubmitInfo si = { VK_STRUCTURE_TYPE_SUBMIT_INFO };
    VkPipelineStageFlags wait_st = VK_PIPELINE_STAGE_TRANSFER_BIT;
    VkCommandBuffer cmds[2];
    uint32_t n = 0, img = 0;
    int shown;
    if (!s_recording)
        return;
    pass_end();
    if (s_up_rec) {
        vkEndCommandBuffer(s_fr->upcmd);
        s_up_rec = 0;
        cmds[n++] = s_fr->upcmd;
    }
    vkEndCommandBuffer(s_fr->cmd);
    cmds[n++] = s_fr->cmd;
    s_recording = 0;

    /* the drawing goes to the GPU before the wait for an image of the window */
    si.commandBufferCount = n;
    si.pCommandBuffers = cmds;
    VK_OK(queue_submit(1, &si, VK_NULL_HANDLE));
    window_follow(host_window_take());
    shown = !s_lost && swap_acquire(&img);
    if (shown) {
        cmd_begin(s_fr->shcmd);
        show(s_fr->shcmd, s_swap_img[img]);
        vkEndCommandBuffer(s_fr->shcmd);
        si.commandBufferCount = 1;
        si.pCommandBuffers = &s_fr->shcmd;
        si.waitSemaphoreCount = 1;
        si.pWaitSemaphores = &s_fr->acquire;
        si.pWaitDstStageMask = &wait_st;
        si.signalSemaphoreCount = 1;
        si.pSignalSemaphores = &s_sem_done[img];
    }
    vkResetFences(s_dev, 1, &s_fr->fence);
    if (VK_OK(queue_submit(shown ? 1 : 0, shown ? &si : NULL, s_fr->fence)))
        s_fr->submitted = 1;
    else
        shown = 0;
    s_open = 0;
    s_col.drawn = s_serial++;                       /* (it has a picture to read back) */
    if (shown) {
        VkPresentInfoKHR pr = { VK_STRUCTURE_TYPE_PRESENT_INFO_KHR };
        VkResult r;
        pr.waitSemaphoreCount = 1;
        pr.pWaitSemaphores = &s_sem_done[img];
        pr.swapchainCount = 1;
        pr.pSwapchains = &s_swap;
        pr.pImageIndices = &img;
        r = queue_present(&pr);
        if (r == VK_ERROR_OUT_OF_DATE_KHR || r == VK_ERROR_SURFACE_LOST_KHR)
            s_swap_stale = 1;                       /* (a lost surface is found by the next acquire) */
        else if (r != VK_SUBOPTIMAL_KHR)
            vk_check(r, "vkQueuePresentKHR");
    }
    host_window_give();
    if (!shown && s_windowed) {                     /* nothing to wait for: do not spin behind a hidden window */
        uint64_t ms = (host_ticks_ns() - s_shown_ns) / 1000000;
        if (ms < 16)
            host_sleep_ms((uint32_t)(16 - ms));
    }
    s_shown_ns = host_ticks_ns();
}

/* The last frame's copy into the window waits for an image that the display has let go, and the fence for the copy. */
void rdr_wait(void)
{
    if (s_dev && !s_lost && !s_open && s_vsync)
        fence_wait(s_fr);
}

void rdr_looked(void) {}
int rdr_shown(uint64_t *ago, uint64_t *age) { *ago = *age = 0; return 0; }

/* The target still holds the last frame presented: a frame begun since has only been recorded. */
int rdr_read(uint8_t *rgba, int w, int h)
{
    VkCommandBufferAllocateInfo ai = { VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO };
    VkFenceCreateInfo fi = { VK_STRUCTURE_TYPE_FENCE_CREATE_INFO };
    VkSubmitInfo si = { VK_STRUCTURE_TYPE_SUBMIT_INFO };
    VkBufferMemoryBarrier bb = { VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER };
    VkBufferImageCopy cp;
    VkCommandBuffer c = VK_NULL_HANDLE;
    VkFence fence = VK_NULL_HANDLE;
    chunk b;
    size_t n = (size_t)w * (size_t)h * 4;
    int ok = 0;
    if (!s_open_ok || s_lost || !rgba || !s_col.image || w != s_col.w || h != s_col.h || !s_col.drawn)
        return 0;
    if (!chunk_make(&b, n, 1))
        return 0;
    ai.commandPool = s_pool;
    ai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    ai.commandBufferCount = 1;
    if (VK_OK(vkAllocateCommandBuffers(s_dev, &ai, &c)) && VK_OK(vkCreateFence(s_dev, &fi, NULL, &fence))) {
        cmd_begin(c);
        col_to_copy(c);
        memset(&cp, 0, sizeof cp);
        cp.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        cp.imageSubresource.layerCount = 1;
        cp.imageExtent.width = (uint32_t)w;
        cp.imageExtent.height = (uint32_t)h;
        cp.imageExtent.depth = 1;
        vkCmdCopyImageToBuffer(c, s_col.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, b.buf, 1, &cp);
        col_to_draw(c);
        bb.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        bb.dstAccessMask = VK_ACCESS_HOST_READ_BIT;
        bb.srcQueueFamilyIndex = bb.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        bb.buffer = b.buf;
        bb.size = VK_WHOLE_SIZE;
        vkCmdPipelineBarrier(c, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_HOST_BIT, 0, 0, NULL, 1, &bb, 0, NULL);
        vkEndCommandBuffer(c);
        si.commandBufferCount = 1;
        si.pCommandBuffers = &c;
        if (VK_OK(queue_submit(1, &si, fence)) &&
            VK_OK(vkWaitForFences(s_dev, 1, &fence, VK_TRUE, UINT64_MAX))) {
            memcpy(rgba, b.map, n);
            ok = 1;
        }
    }
    if (fence)
        vkDestroyFence(s_dev, fence, NULL);
    if (c)
        vkFreeCommandBuffers(s_dev, s_pool, 1, &c);
    chunk_free(&b);
    return ok;
}

#ifdef FF7_FILM_COMPUTE
#include "film_vk.inc"
#endif
