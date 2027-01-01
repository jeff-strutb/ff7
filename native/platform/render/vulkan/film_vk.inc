/* The film's net on the renderer's device, with buffers of its own for each decoder. It has a queue of its own where the
 * device has one to spare. Where it must share the renderer's, it goes there part by part, so
 * that a picture of the game can be drawn between two. */
#include "../../movie/film_compute.h"
#define FILM_SPIRV
#include "../../movie/shaders/film_shader.h"

#define FILM_PATIENCE_NS 4000000000ull    /* a driver resets a GPU that hangs well before this */

typedef struct film_vk {
    chunk buffers[FILM_BUFFERS];
    VkDescriptorSetLayout layout;
    VkPipelineLayout pipeline_layout;
    VkPipeline pipeline[FILM_PASSES];
    VkDescriptorPool pool;
    VkCommandPool commands;
    VkCommandBuffer cmd[FILM_BATCHES];
    VkFence done;
    int stuck;                           /* the GPU did not come back: what it may still use is left alone */
} film_vk;

static void film_release(film_model *m)
{
    film_vk *g = m->backend;
    if (g->stuck && vkWaitForFences(s_dev,1,&g->done,VK_TRUE,0) == VK_TIMEOUT)
        return;
    vkDestroyFence(s_dev,g->done,NULL);
    vkDestroyCommandPool(s_dev,g->commands,NULL);
    vkDestroyDescriptorPool(s_dev,g->pool,NULL);
    for (int i=0; i<FILM_PASSES; i++)
        vkDestroyPipeline(s_dev,g->pipeline[i],NULL);
    vkDestroyPipelineLayout(s_dev,g->pipeline_layout,NULL);
    vkDestroyDescriptorSetLayout(s_dev,g->layout,NULL);
    for (int i=0; i<FILM_BUFFERS; i++)
        chunk_free(&g->buffers[i]);
    free(g);
}

static int film_buffer(chunk *b, VkDeviceSize size, int slot)
{
    VkBufferCreateInfo info = {VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
    info.size = size;
    info.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    if (vkCreateBuffer(s_dev,&info,NULL,&b->buf) != VK_SUCCESS)
        return 0;
    VkMemoryRequirements req;
    vkGetBufferMemoryRequirements(s_dev,b->buf,&req);
    int mapped = slot==FILM_X || slot==FILM_Y || slot==FILM_WEIGHTS;
    VkMemoryPropertyFlags flags = mapped ? VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
        VK_MEMORY_PROPERTY_HOST_COHERENT_BIT : VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
    /* the CPU reads the result, so that is best cached; the rest is read by the GPU, and best near it */
    uint32_t type = mem_type(req.memoryTypeBits, flags |
        (slot==FILM_Y ? VK_MEMORY_PROPERTY_HOST_CACHED_BIT : VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT)), plain = mem_type(req.memoryTypeBits,flags);
    if (type==UINT32_MAX || !mem_new(req.size,type,&b->mem)) {
        if (plain==type || !mem_new(req.size,plain,&b->mem))
            return 0;
    }
    if (vkBindBufferMemory(s_dev,b->buf,b->mem,0)!=VK_SUCCESS)
        return 0;
    b->size = size;
    return !mapped || vkMapMemory(s_dev,b->mem,0,VK_WHOLE_SIZE,0,(void **)&b->map)==VK_SUCCESS;
}

/* A phone does not refuse memory it lacks: it ends the program. So a net may take a quarter of the graphics memory. */
static int film_fits(const film_model *m)
{
    VkDeviceSize need = 0, most = 0;
    for (int i=0; i<FILM_BUFFERS; i++)
        need += m->bytes[i];
#ifdef FILM_TEST_HEAP
    most = (VkDeviceSize)FILM_TEST_HEAP<<20;
#else
    for (uint32_t i=0; i<s_memprops.memoryHeapCount; i++)
        if (s_memprops.memoryHeaps[i].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT && s_memprops.memoryHeaps[i].size > most)
            most = s_memprops.memoryHeaps[i].size;
#endif
    return need <= most/4;
}

static int film_allocate(film_model *m)
{
    if (!s_can_compute || s_lost || !film_fits(m))
        return 0;
    film_vk *g = m->backend = calloc(1,sizeof *g);
    if (!g)
        return 0;
    for (int i=0; i<FILM_BUFFERS; i++)
        if (m->bytes[i] && !film_buffer(&g->buffers[i],m->bytes[i],i))
            return 0;
    memcpy(g->buffers[FILM_WEIGHTS].map,m->weights,m->bytes[FILM_WEIGHTS]);
    m->input = (float *)g->buffers[FILM_X].map;

    VkDescriptorSetLayoutBinding bindings[4];
    for (int i=0; i<4; i++)
        bindings[i] = (VkDescriptorSetLayoutBinding){i,VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL};
    VkDescriptorSetLayoutCreateInfo layout = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
    layout.bindingCount = 4;
    layout.pBindings = bindings;
    if (vkCreateDescriptorSetLayout(s_dev,&layout,NULL,&g->layout)!=VK_SUCCESS)
        return 0;
    VkPushConstantRange range = {VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof(film_step)};
    VkPipelineLayoutCreateInfo pl = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
    pl.setLayoutCount = pl.pushConstantRangeCount = 1;
    pl.pSetLayouts = &g->layout;
    pl.pPushConstantRanges = &range;
    if (vkCreatePipelineLayout(s_dev,&pl,NULL,&g->pipeline_layout)!=VK_SUCCESS)
        return 0;
    static const struct { const uint32_t *code; size_t size; } spirv[FILM_PASSES] = {
        {film_transform,sizeof film_transform}, {film_multiply,sizeof film_multiply}, {film_gather,sizeof film_gather},
        {film_point1,sizeof film_point1}, {film_join,sizeof film_join}, {film_finish,sizeof film_finish}
    };
    for (int i=0; i<FILM_PASSES; i++) {
        VkShaderModuleCreateInfo shader = {VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
        shader.codeSize = spirv[i].size;
        shader.pCode = spirv[i].code;
        VkShaderModule module;
        if (vkCreateShaderModule(s_dev,&shader,NULL,&module)!=VK_SUCCESS)
            return 0;
        VkComputePipelineCreateInfo pipe = {VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO};
        pipe.stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        pipe.stage.stage = VK_SHADER_STAGE_COMPUTE_BIT;
        pipe.stage.module = module;
        pipe.stage.pName = film_entry[i];
        pipe.layout = g->pipeline_layout;
        VkResult result = vkCreateComputePipelines(s_dev,VK_NULL_HANDLE,1,&pipe,NULL,&g->pipeline[i]);
        vkDestroyShaderModule(s_dev,module,NULL);
        if (result!=VK_SUCCESS)
            return 0;
    }

    enum { SETS = 64 };                  /* so many combinations of buffers at most */
    VkDescriptorPoolSize size = {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,4*SETS};
    VkDescriptorPoolCreateInfo pool = {VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
    pool.maxSets = SETS;
    pool.poolSizeCount = 1;
    pool.pPoolSizes = &size;
    if (vkCreateDescriptorPool(s_dev,&pool,NULL,&g->pool)!=VK_SUCCESS)
        return 0;
    VkCommandPoolCreateInfo commands = {VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
    commands.queueFamilyIndex = s_film_family;
    if (vkCreateCommandPool(s_dev,&commands,NULL,&g->commands)!=VK_SUCCESS)
        return 0;
    VkCommandBufferAllocateInfo alloc = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
    alloc.commandPool = g->commands;
    alloc.commandBufferCount = (uint32_t)m->batches;
    alloc.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    if (vkAllocateCommandBuffers(s_dev,&alloc,g->cmd)!=VK_SUCCESS)
        return 0;
    VkDescriptorSet sets[SETS];
    unsigned slots[SETS][4];
    int have = 0;
    for (int i=0; i<m->count; i++) {
        const film_work *o = &m->works[i];
        VkCommandBuffer cmd = g->cmd[o->batch];
        int own = 0;
        if (!i || o->batch != o[-1].batch) {
            VkCommandBufferBeginInfo begin = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
            if (vkBeginCommandBuffer(cmd,&begin)!=VK_SUCCESS)
                return 0;
        }
        while (own<have && memcmp(slots[own],o->slot,sizeof o->slot))
            own++;
        if (own==have) {
            VkDescriptorSetAllocateInfo desc = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
            desc.descriptorPool = g->pool;
            desc.descriptorSetCount = 1;
            desc.pSetLayouts = &g->layout;
            if (have==SETS || vkAllocateDescriptorSets(s_dev,&desc,&sets[have])!=VK_SUCCESS)
                return 0;
            memcpy(slots[have++],o->slot,sizeof o->slot);
            VkDescriptorBufferInfo buffers[4];
            VkWriteDescriptorSet writes[4];
            for (int j=0; j<4; j++) {
                chunk *b = &g->buffers[o->slot[j]];
                buffers[j] = (VkDescriptorBufferInfo){b->buf,0,b->size};
                writes[j] = (VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                    .dstSet=sets[own],.dstBinding=j,.descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
                    .pBufferInfo=&buffers[j]};
            }
            vkUpdateDescriptorSets(s_dev,4,writes,0,NULL);
        }
        unsigned n[3];
        film_groups(o,n);
        vkCmdBindPipeline(cmd,VK_PIPELINE_BIND_POINT_COMPUTE,g->pipeline[o->pass]);
        vkCmdBindDescriptorSets(cmd,VK_PIPELINE_BIND_POINT_COMPUTE,g->pipeline_layout,0,1,&sets[own],0,NULL);
        vkCmdPushConstants(cmd,g->pipeline_layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof o->step,&o->step);
        if (!film_left_out(o->pass))
            vkCmdDispatch(cmd,n[0],n[1],n[2]);
        /* the next work reads what this one wrote, or writes over it */
        int end = i==m->count-1;
        VkMemoryBarrier barrier = {VK_STRUCTURE_TYPE_MEMORY_BARRIER};
        barrier.srcAccessMask = VK_ACCESS_SHADER_WRITE_BIT;
        barrier.dstAccessMask = end ? VK_ACCESS_HOST_READ_BIT : VK_ACCESS_SHADER_READ_BIT|VK_ACCESS_SHADER_WRITE_BIT;
        vkCmdPipelineBarrier(cmd,VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
            end ? VK_PIPELINE_STAGE_HOST_BIT : VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,0,1,&barrier,0,NULL,0,NULL);
        if ((end || o[1].batch != o->batch) && vkEndCommandBuffer(cmd)!=VK_SUCCESS)
            return 0;
    }
    VkFenceCreateInfo fence = {VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
    return vkCreateFence(s_dev,&fence,NULL,&g->done)==VK_SUCCESS;
}

static const float *film_dispatch(film_model *m)
{
    film_vk *g = m->backend;
    int at_once = s_film_queue == s_queue ? 1 : m->batches;
    if (g->stuck || s_lost)
        return NULL;
    for (int i=0; i<m->batches; i+=at_once) {
        VkSubmitInfo submit = {VK_STRUCTURE_TYPE_SUBMIT_INFO};
        submit.commandBufferCount = at_once;
        submit.pCommandBuffers = &g->cmd[i];
        if (!VK_OK(vkResetFences(s_dev,1,&g->done)) || !VK_OK(film_submit(&submit,g->done)))
            return NULL;
        VkResult r = vkWaitForFences(s_dev,1,&g->done,VK_TRUE,FILM_PATIENCE_NS);
        if (r != VK_SUCCESS) {
            g->stuck = r == VK_TIMEOUT;
            VK_OK(r);
            return NULL;
        }
    }
    return (const float *)g->buffers[FILM_Y].map;
}
