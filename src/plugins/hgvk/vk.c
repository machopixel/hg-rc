/*
 * Vulkan back end of HGVK: swapchain, dynamic rendering, pipelines for the
 * game's handful of render states, a texture cache and the 2D overlay.
 * SDL3 loads the Vulkan loader at run time and makes the window's surface, so the SDK is not needed to build.
 */
#define VK_NO_PROTOTYPES
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vulkan/vulkan.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#include "vk.h"
#include "../../platform/plat_sdl3.h"

#include "hgvk_frag.spv.h"
#include "hgvk_vert.spv.h"

#define SCREEN_W 640
#define SCREEN_H 480
#define FRAMES 2
#define VERTEX_BUFFER_BYTES (24u * 1024u * 1024u)
#define MAX_TEXTURES 3000
#define HASH_SIZE 4096

#define VK_FUNCTIONS(X) \
    X(vkDestroyInstance) X(vkEnumeratePhysicalDevices) X(vkGetPhysicalDeviceProperties) \
    X(vkGetPhysicalDeviceQueueFamilyProperties) X(vkGetPhysicalDeviceMemoryProperties) \
    X(vkCreateDevice) X(vkEnumerateDeviceExtensionProperties) X(vkDestroySurfaceKHR) \
    X(vkGetPhysicalDeviceSurfaceSupportKHR) X(vkGetPhysicalDeviceSurfaceCapabilitiesKHR) \
    X(vkGetPhysicalDeviceSurfaceFormatsKHR) X(vkGetPhysicalDeviceSurfacePresentModesKHR) \
    X(vkDestroyDevice) X(vkGetDeviceQueue) \
    X(vkCreateSwapchainKHR) X(vkDestroySwapchainKHR) X(vkGetSwapchainImagesKHR) \
    X(vkAcquireNextImageKHR) X(vkQueuePresentKHR) X(vkCreateImageView) X(vkDestroyImageView) \
    X(vkCreateShaderModule) X(vkDestroyShaderModule) \
    X(vkCreatePipelineLayout) X(vkDestroyPipelineLayout) X(vkCreateGraphicsPipelines) \
    X(vkDestroyPipeline) X(vkCreateDescriptorSetLayout) X(vkDestroyDescriptorSetLayout) \
    X(vkCreateDescriptorPool) X(vkDestroyDescriptorPool) X(vkAllocateDescriptorSets) \
    X(vkUpdateDescriptorSets) X(vkCreateSampler) X(vkDestroySampler) \
    X(vkCreateBuffer) X(vkDestroyBuffer) X(vkGetBufferMemoryRequirements) \
    X(vkAllocateMemory) X(vkFreeMemory) X(vkBindBufferMemory) X(vkMapMemory) \
    X(vkUnmapMemory) X(vkCreateImage) X(vkDestroyImage) X(vkGetImageMemoryRequirements) \
    X(vkBindImageMemory) X(vkCreateCommandPool) X(vkDestroyCommandPool) \
    X(vkAllocateCommandBuffers) X(vkBeginCommandBuffer) X(vkEndCommandBuffer) \
    X(vkResetCommandBuffer) X(vkCmdBeginRendering) X(vkCmdEndRendering) \
    X(vkCmdBindPipeline) X(vkCmdBindVertexBuffers) X(vkCmdBindDescriptorSets) X(vkCmdPushDescriptorSet) \
    X(vkCmdPushConstants) X(vkCmdDraw) X(vkCmdSetViewport) X(vkCmdSetScissor) X(vkCmdClearAttachments) \
    X(vkCmdPipelineBarrier2) X(vkCmdCopyBufferToImage) X(vkQueueSubmit2) X(vkQueueWaitIdle) \
    X(vkDeviceWaitIdle) X(vkCreateSemaphore) X(vkDestroySemaphore) X(vkCreateFence) \
    X(vkDestroyFence) X(vkWaitForFences) X(vkResetFences) \
    X(vkGetPhysicalDeviceFormatProperties) X(vkCmdCopyImageToBuffer)

static struct {
#define X(name) PFN_##name name;
    VK_FUNCTIONS(X)
#undef X
} vk;

struct HgvkTexture {
    const void *key;
    VkImage image;
    VkDeviceMemory memory;
    VkImageView view; /* pushed as set 0 at draw time (PushTexture) */
    int alpha;        /* made with HGVK_KEY_ALPHA */
    HgvkTexture *next; /* hash chain */
};

typedef struct Draw {
    uint32_t first, count;
    uint8_t topology, blend, sampler, keyed, painter;
    uint8_t clearDepth; /* not a draw: the depth buffer cleared at this point of the frame (Vk_ClearDepth) */
    HgvkTexture *tex;
} Draw;

/* Matches the push_constant block of both shaders. */
typedef struct PushConstants {
    uint32_t flags;   /* bit 0: colour-keyed texture */
    float depthScale; /* iz * depthScale = depth in 0..1 */
} PushConstants;

typedef struct FrameResources {
    VkCommandBuffer cmd;
    VkFence fence;
    VkSemaphore imageAvailable;
    VkBuffer vertexBuffer;
    VkDeviceMemory vertexMemory;
    HgvkVertex *vertexMapped;
    VkBuffer hudBuffer;
    VkDeviceMemory hudMemory;
    uint32_t *hudMapped;
    VkBuffer hud2Buffer; /* the full-resolution layer, sized by EnsureHud2 */
    VkDeviceMemory hud2Memory;
    uint32_t *hud2Mapped;
} FrameResources;

static struct {
    PFN_vkGetInstanceProcAddr getProc;
    void *native;       /* the game's window as the sim gave it */
    SDL_Window *window; /* SDL3's wrap of it, made with SDL's Vulkan flag (plat_window.c) */
    VkInstance instance;
    VkSurfaceKHR surface;
    VkPhysicalDevice gpu;
    VkPhysicalDeviceMemoryProperties memProps;
    VkDevice device;
    uint32_t queueFamily;
    VkQueue queue;

    VkSwapchainKHR swapchain;
    VkFormat format;
    VkExtent2D extent;
    int clientW, clientH;  /* window size the swapchain was made for */
    uint32_t imageCount;
    VkImage *images;
    VkImageView *views;
    VkSemaphore *renderFinished;

    /*
     * Optional W-buffer (hgrc.cfg "nozbuf" turns it off). The game only gives
     * a painter's order; the depth test corrects the overlaps it gets wrong,
     * and hgvk.c makes each later Render call slightly nearer so the game's
     * order still decides ties (decals on the ground and similar).
     */
    int depthOn;
    VkFormat depthFormat;
    VkImage depthImage;
    VkDeviceMemory depthMemory;
    VkImageView depthView;

    VkDescriptorSetLayout textureLayout, samplerLayout;
    VkPipelineLayout pipelineLayout;
    VkPipeline pipelines[3][2]; /* [topology][blend] */
    VkPipeline painterPipelines[3][2]; /* the same without depth test or write: 1.2's particles */
    VkPipeline overlayPipeline;  /* 2D overlay: blended, no depth test */
    VkSampler samplers[4];
    VkDescriptorSet samplerSets[4]; /* set 1; set 0 (the texture) is a push descriptor */
    VkDescriptorPool pool;          /* the four sampler sets only */
    VkShaderModule vert, frag;

    VkCommandPool cmdPool;
    VkCommandBuffer uploadCmd;
    FrameResources frames[FRAMES];
    unsigned frameIndex;

    HgvkTexture white;
    HgvkTexture hud;
    int hudReady;
    HgvkTexture hud2;
    int hud2Ready;
    int hud2W, hud2H;

    HgvkTexture *hash[HASH_SIZE];
    int textureCount;

    HgvkVertex *verts;
    uint32_t vertCount, vertCap;
    Draw *draws;
    uint32_t drawCount, drawCap;

    int ready;
} g;

static const char *VkName(VkResult r)
{
    switch (r) {
    case VK_SUCCESS: return "VK_SUCCESS";
    case VK_NOT_READY: return "VK_NOT_READY";
    case VK_TIMEOUT: return "VK_TIMEOUT";
    case VK_ERROR_OUT_OF_HOST_MEMORY: return "VK_ERROR_OUT_OF_HOST_MEMORY";
    case VK_ERROR_OUT_OF_DEVICE_MEMORY: return "VK_ERROR_OUT_OF_DEVICE_MEMORY";
    case VK_ERROR_INITIALIZATION_FAILED: return "VK_ERROR_INITIALIZATION_FAILED";
    case VK_ERROR_DEVICE_LOST: return "VK_ERROR_DEVICE_LOST";
    case VK_ERROR_EXTENSION_NOT_PRESENT: return "VK_ERROR_EXTENSION_NOT_PRESENT";
    case VK_ERROR_INCOMPATIBLE_DRIVER: return "VK_ERROR_INCOMPATIBLE_DRIVER";
    case VK_ERROR_SURFACE_LOST_KHR: return "VK_ERROR_SURFACE_LOST_KHR";
    case VK_ERROR_OUT_OF_DATE_KHR: return "VK_ERROR_OUT_OF_DATE_KHR";
    case VK_SUBOPTIMAL_KHR: return "VK_SUBOPTIMAL_KHR";
    default: return "VkResult(?)";
    }
}

#define TRY(call)                                                              \
    do {                                                                       \
        VkResult r_ = (call);                                                  \
        if (r_ != VK_SUCCESS) {                                                \
            HgvkLog("Vulkan: %s failed: %s (%d)", #call, VkName(r_), (int)r_); \
            goto fail;                                                         \
        }                                                                      \
    } while (0)

static int FindMemoryType(uint32_t typeBits, VkMemoryPropertyFlags want)
{
    uint32_t i;

    for (i = 0; i < g.memProps.memoryTypeCount; i++) {
        if ((typeBits & (1u << i)) &&
            (g.memProps.memoryTypes[i].propertyFlags & want) == want)
            return (int)i;
    }
    return -1;
}

static int CreateBuffer(VkDeviceSize size, VkBufferUsageFlags usage, VkBuffer *buffer,
                        VkDeviceMemory *memory, void **mapped)
{
    VkBufferCreateInfo bi = {VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
    VkMemoryRequirements req;
    VkMemoryAllocateInfo ai = {VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    int type;

    bi.size = size;
    bi.usage = usage;
    bi.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    TRY(vk.vkCreateBuffer(g.device, &bi, NULL, buffer));
    vk.vkGetBufferMemoryRequirements(g.device, *buffer, &req);
    type = FindMemoryType(req.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                                                  VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    if (type < 0) {
        HgvkLog("Vulkan: no host-visible memory type");
        goto fail;
    }
    ai.allocationSize = req.size;
    ai.memoryTypeIndex = (uint32_t)type;
    TRY(vk.vkAllocateMemory(g.device, &ai, NULL, memory));
    TRY(vk.vkBindBufferMemory(g.device, *buffer, *memory, 0));
    TRY(vk.vkMapMemory(g.device, *memory, 0, VK_WHOLE_SIZE, 0, mapped));
    return 0;
fail:
    return 1;
}

static void DestroyBuffer(VkBuffer *buffer, VkDeviceMemory *memory, void **mapped)
{
    if (*mapped != NULL)
        vk.vkUnmapMemory(g.device, *memory);
    if (*buffer != VK_NULL_HANDLE)
        vk.vkDestroyBuffer(g.device, *buffer, NULL);
    if (*memory != VK_NULL_HANDLE)
        vk.vkFreeMemory(g.device, *memory, NULL);
    *buffer = VK_NULL_HANDLE;
    *memory = VK_NULL_HANDLE;
    *mapped = NULL;
}

/* Synchronization2: each image barrier carries its own stages and accesses. */
static VkImageMemoryBarrier2 MakeImageBarrier(VkImage image, VkImageAspectFlags aspect, VkImageLayout from,
                                              VkImageLayout to, VkPipelineStageFlags2 srcStage,
                                              VkAccessFlags2 srcAccess, VkPipelineStageFlags2 dstStage,
                                              VkAccessFlags2 dstAccess)
{
    VkImageMemoryBarrier2 b = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};

    b.srcStageMask = srcStage;
    b.dstStageMask = dstStage;
    b.srcAccessMask = srcAccess;
    b.dstAccessMask = dstAccess;
    b.oldLayout = from;
    b.newLayout = to;
    b.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.image = image;
    b.subresourceRange.aspectMask = aspect;
    b.subresourceRange.levelCount = 1;
    b.subresourceRange.layerCount = 1;
    return b;
}

/* One vkCmdPipelineBarrier2 over `count` image barriers (no memory or buffer barriers, no dependency flags). */
static void ImageBarriers(VkCommandBuffer cmd, uint32_t count, const VkImageMemoryBarrier2 *barriers)
{
    VkDependencyInfo dep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};

    dep.imageMemoryBarrierCount = count;
    dep.pImageMemoryBarriers = barriers;
    vk.vkCmdPipelineBarrier2(cmd, &dep);
}

static void ImageBarrier(VkCommandBuffer cmd, VkImage image, VkImageLayout from, VkImageLayout to,
                         VkPipelineStageFlags2 srcStage, VkAccessFlags2 srcAccess,
                         VkPipelineStageFlags2 dstStage, VkAccessFlags2 dstAccess)
{
    VkImageMemoryBarrier2 b = MakeImageBarrier(image, VK_IMAGE_ASPECT_COLOR_BIT, from, to, srcStage, srcAccess,
                                               dstStage, dstAccess);

    ImageBarriers(cmd, 1, &b);
}

/* vkQueueSubmit2 of one command buffer. `wait` (or VK_NULL_HANDLE) is waited on at `waitStage`; `signal` (or
   VK_NULL_HANDLE) is signalled once every command is done (ALL_COMMANDS, the scope vkQueueSubmit gave its signal
   semaphores). Binary semaphores: value 0, device index 0. */
static VkResult SubmitOne(VkCommandBuffer cmd, VkSemaphore wait, VkPipelineStageFlags2 waitStage,
                          VkSemaphore signal, VkFence fence)
{
    VkSubmitInfo2 si = {VK_STRUCTURE_TYPE_SUBMIT_INFO_2};
    VkCommandBufferSubmitInfo ci = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO};
    VkSemaphoreSubmitInfo wi = {VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO};
    VkSemaphoreSubmitInfo sg = {VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO};

    ci.commandBuffer = cmd;
    si.commandBufferInfoCount = 1;
    si.pCommandBufferInfos = &ci;
    if (wait != VK_NULL_HANDLE) {
        wi.semaphore = wait;
        wi.stageMask = waitStage;
        si.waitSemaphoreInfoCount = 1;
        si.pWaitSemaphoreInfos = &wi;
    }
    if (signal != VK_NULL_HANDLE) {
        sg.semaphore = signal;
        sg.stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
        si.signalSemaphoreInfoCount = 1;
        si.pSignalSemaphoreInfos = &sg;
    }
    return vk.vkQueueSubmit2(g.queue, 1, &si, fence);
}

/* An RGBA8 sampled image with its view (pushed as set 0 at draw time: no descriptor set of its own). */
static int CreateImageTexture(HgvkTexture *t, int w, int h, const uint32_t *rgba,
                              int uploadNow)
{
    VkImageCreateInfo ii = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    VkMemoryRequirements req;
    VkMemoryAllocateInfo ai = {VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    VkImageViewCreateInfo vi = {VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
    VkBuffer staging = VK_NULL_HANDLE;
    VkDeviceMemory stagingMemory = VK_NULL_HANDLE;
    void *stagingMapped = NULL;
    int type;

    ii.imageType = VK_IMAGE_TYPE_2D;
    ii.format = VK_FORMAT_R8G8B8A8_UNORM;
    ii.extent.width = (uint32_t)w;
    ii.extent.height = (uint32_t)h;
    ii.extent.depth = 1;
    ii.mipLevels = 1;
    ii.arrayLayers = 1;
    ii.samples = VK_SAMPLE_COUNT_1_BIT;
    ii.tiling = VK_IMAGE_TILING_OPTIMAL;
    ii.usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    ii.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    ii.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    TRY(vk.vkCreateImage(g.device, &ii, NULL, &t->image));
    vk.vkGetImageMemoryRequirements(g.device, t->image, &req);
    type = FindMemoryType(req.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (type < 0)
        type = FindMemoryType(req.memoryTypeBits, 0);
    if (type < 0)
        goto fail;
    ai.allocationSize = req.size;
    ai.memoryTypeIndex = (uint32_t)type;
    TRY(vk.vkAllocateMemory(g.device, &ai, NULL, &t->memory));
    TRY(vk.vkBindImageMemory(g.device, t->image, t->memory, 0));

    vi.image = t->image;
    vi.viewType = VK_IMAGE_VIEW_TYPE_2D;
    vi.format = VK_FORMAT_R8G8B8A8_UNORM;
    vi.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    vi.subresourceRange.levelCount = 1;
    vi.subresourceRange.layerCount = 1;
    TRY(vk.vkCreateImageView(g.device, &vi, NULL, &t->view));

    if (uploadNow) {
        VkCommandBufferBeginInfo bi = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
        VkBufferImageCopy copy;

        if (CreateBuffer((VkDeviceSize)w * h * 4, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, &staging,
                         &stagingMemory, &stagingMapped))
            goto fail;
        memcpy(stagingMapped, rgba, (size_t)w * h * 4);

        bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        TRY(vk.vkResetCommandBuffer(g.uploadCmd, 0));
        TRY(vk.vkBeginCommandBuffer(g.uploadCmd, &bi));
        ImageBarrier(g.uploadCmd, t->image, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                     VK_PIPELINE_STAGE_2_NONE, VK_ACCESS_2_NONE, VK_PIPELINE_STAGE_2_TRANSFER_BIT,
                     VK_ACCESS_2_TRANSFER_WRITE_BIT);
        memset(&copy, 0, sizeof(copy));
        copy.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        copy.imageSubresource.layerCount = 1;
        copy.imageExtent.width = (uint32_t)w;
        copy.imageExtent.height = (uint32_t)h;
        copy.imageExtent.depth = 1;
        vk.vkCmdCopyBufferToImage(g.uploadCmd, staging, t->image,
                                  VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &copy);
        ImageBarrier(g.uploadCmd, t->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                     VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_PIPELINE_STAGE_2_TRANSFER_BIT,
                     VK_ACCESS_2_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
                     VK_ACCESS_2_SHADER_READ_BIT);
        TRY(vk.vkEndCommandBuffer(g.uploadCmd));
        TRY(SubmitOne(g.uploadCmd, VK_NULL_HANDLE, VK_PIPELINE_STAGE_2_NONE, VK_NULL_HANDLE, VK_NULL_HANDLE));
        TRY(vk.vkQueueWaitIdle(g.queue));
        DestroyBuffer(&staging, &stagingMemory, &stagingMapped);
    }
    return 0;
fail:
    DestroyBuffer(&staging, &stagingMemory, &stagingMapped);
    return 1;
}

static void DestroyImageTexture(HgvkTexture *t)
{
    if (t->view != VK_NULL_HANDLE)
        vk.vkDestroyImageView(g.device, t->view, NULL);
    if (t->image != VK_NULL_HANDLE)
        vk.vkDestroyImage(g.device, t->image, NULL);
    if (t->memory != VK_NULL_HANDLE)
        vk.vkFreeMemory(g.device, t->memory, NULL);
    t->view = VK_NULL_HANDLE;
    t->image = VK_NULL_HANDLE;
    t->memory = VK_NULL_HANDLE;
}

/* ---- Texture cache ------------------------------------------------------ */

static unsigned HashKey(const void *key)
{
    return (unsigned)(((uintptr_t)key >> 3) * 2654435761u) % HASH_SIZE;
}

HgvkTexture *Vk_FindTexture(const void *key)
{
    HgvkTexture *t;

    if (!g.ready)
        return NULL;
    for (t = g.hash[HashKey(key)]; t != NULL; t = t->next) {
        if (t->key == key)
            return t;
    }
    return NULL;
}

int Vk_TextureHasAlpha(const HgvkTexture *t)
{
    return t != NULL && t->alpha;
}

HgvkTexture *Vk_CreateTexture(const void *key, int w, int h, const uint8_t *pixels,
                              const uint32_t *palette, int keyIndex)
{
    HgvkTexture *t;
    uint32_t *rgba;
    int i;

    if (!g.ready || w <= 0 || h <= 0 || w > 4096 || h > 4096 || g.textureCount >= MAX_TEXTURES)
        return NULL;
    rgba = (uint32_t *)malloc((size_t)w * h * 4);
    t = (HgvkTexture *)calloc(1, sizeof(*t));
    if (rgba == NULL || t == NULL) {
        free(rgba);
        free(t);
        return NULL;
    }
    for (i = 0; i < w * h; i++) {
        unsigned idx = pixels[i];
        uint32_t c = palette[idx];

        if (keyIndex == HGVK_KEY_ALPHA)
            rgba[i] = ((c >> 16) & 0xff) | (c & 0xff00) | ((c & 0xff) << 16) |
                      ((15u - ((c >> 28) & 15u)) * 17u << 24);
        else
            rgba[i] = ((c >> 16) & 0xff) | (c & 0xff00) | ((c & 0xff) << 16) |
                      (idx == (unsigned)keyIndex ? 0u : 0xff000000u);
    }
    t->key = key;
    t->alpha = keyIndex == HGVK_KEY_ALPHA;
    if (CreateImageTexture(t, w, h, rgba, 1)) {
        DestroyImageTexture(t);
        free(t);
        free(rgba);
        return NULL;
    }
    free(rgba);
    t->next = g.hash[HashKey(key)];
    g.hash[HashKey(key)] = t;
    g.textureCount++;
    return t;
}

static void FreeTexture(HgvkTexture *t)
{
    DestroyImageTexture(t);
    free(t);
    g.textureCount--;
}

void Vk_DropTexture(const void *key)
{
    HgvkTexture **link;

    if (!g.ready)
        return;
    vk.vkDeviceWaitIdle(g.device);
    for (link = &g.hash[HashKey(key)]; *link != NULL; link = &(*link)->next) {
        if ((*link)->key == key) {
            HgvkTexture *dead = *link;

            *link = dead->next;
            FreeTexture(dead);
            return;
        }
    }
}

static int g_dropAll;

void Vk_RequestDropAllTextures(void)
{
    g_dropAll = 1;
}

static void DropAllTextures(void)
{
    int i;

    for (i = 0; i < HASH_SIZE; i++) {
        while (g.hash[i] != NULL) {
            HgvkTexture *dead = g.hash[i];

            g.hash[i] = dead->next;
            FreeTexture(dead);
        }
    }
}

/* ---- Swapchain ---------------------------------------------------------- */

static void DestroyDepth(void)
{
    if (g.depthView != VK_NULL_HANDLE)
        vk.vkDestroyImageView(g.device, g.depthView, NULL);
    if (g.depthImage != VK_NULL_HANDLE)
        vk.vkDestroyImage(g.device, g.depthImage, NULL);
    if (g.depthMemory != VK_NULL_HANDLE)
        vk.vkFreeMemory(g.device, g.depthMemory, NULL);
    g.depthView = VK_NULL_HANDLE;
    g.depthImage = VK_NULL_HANDLE;
    g.depthMemory = VK_NULL_HANDLE;
}

static int CreateDepth(void)
{
    VkImageCreateInfo ii = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    VkMemoryRequirements req;
    VkMemoryAllocateInfo ai = {VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    VkImageViewCreateInfo vi = {VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
    int type;

    ii.imageType = VK_IMAGE_TYPE_2D;
    ii.format = g.depthFormat;
    ii.extent.width = g.extent.width;
    ii.extent.height = g.extent.height;
    ii.extent.depth = 1;
    ii.mipLevels = 1;
    ii.arrayLayers = 1;
    ii.samples = VK_SAMPLE_COUNT_1_BIT;
    ii.tiling = VK_IMAGE_TILING_OPTIMAL;
    ii.usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
    ii.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    ii.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    TRY(vk.vkCreateImage(g.device, &ii, NULL, &g.depthImage));
    vk.vkGetImageMemoryRequirements(g.device, g.depthImage, &req);
    type = FindMemoryType(req.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (type < 0)
        type = FindMemoryType(req.memoryTypeBits, 0);
    if (type < 0)
        goto fail;
    ai.allocationSize = req.size;
    ai.memoryTypeIndex = (uint32_t)type;
    TRY(vk.vkAllocateMemory(g.device, &ai, NULL, &g.depthMemory));
    TRY(vk.vkBindImageMemory(g.device, g.depthImage, g.depthMemory, 0));
    vi.image = g.depthImage;
    vi.viewType = VK_IMAGE_VIEW_TYPE_2D;
    vi.format = g.depthFormat;
    vi.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
    vi.subresourceRange.levelCount = 1;
    vi.subresourceRange.layerCount = 1;
    TRY(vk.vkCreateImageView(g.device, &vi, NULL, &g.depthView));
    return 0;
fail:
    return 1;
}

/* The first depth format the GPU can render to, or VK_FORMAT_UNDEFINED. */
static VkFormat PickDepthFormat(void)
{
    static const VkFormat candidates[3] = {VK_FORMAT_D32_SFLOAT, VK_FORMAT_X8_D24_UNORM_PACK32,
                                           VK_FORMAT_D16_UNORM};
    int i;

    for (i = 0; i < 3; i++) {
        VkFormatProperties fp;

        vk.vkGetPhysicalDeviceFormatProperties(g.gpu, candidates[i], &fp);
        if (fp.optimalTilingFeatures & VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT)
            return candidates[i];
    }
    return VK_FORMAT_UNDEFINED;
}

static void DestroySwapchain(int keepHandle)
{
    uint32_t i;

    for (i = 0; i < g.imageCount; i++) {
        if (g.views != NULL && g.views[i] != VK_NULL_HANDLE)
            vk.vkDestroyImageView(g.device, g.views[i], NULL);
        if (g.renderFinished != NULL && g.renderFinished[i] != VK_NULL_HANDLE)
            vk.vkDestroySemaphore(g.device, g.renderFinished[i], NULL);
    }
    DestroyDepth();
    free(g.views);
    free(g.renderFinished);
    free(g.images);
    g.views = NULL;
    g.renderFinished = NULL;
    g.images = NULL;
    g.imageCount = 0;
    if (!keepHandle && g.swapchain != VK_NULL_HANDLE) {
        vk.vkDestroySwapchainKHR(g.device, g.swapchain, NULL);
        g.swapchain = VK_NULL_HANDLE;
    }
}

static int CreateSwapchain(void)
{
    VkSurfaceCapabilitiesKHR caps;
    VkSurfaceFormatKHR formats[32];
    uint32_t formatCount = 32, i, wantImages;
    VkSwapchainCreateInfoKHR sci = {VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR};
    VkSwapchainKHR old = g.swapchain;
    VkSurfaceFormatKHR chosen;

    Vk_WindowSize(g.native, &g.clientW, &g.clientH);
    TRY(vk.vkGetPhysicalDeviceSurfaceCapabilitiesKHR(g.gpu, g.surface, &caps));
    TRY(vk.vkGetPhysicalDeviceSurfaceFormatsKHR(g.gpu, g.surface, &formatCount, formats));
    chosen = formats[0];
    for (i = 0; i < formatCount; i++) {
        if (formats[i].format == VK_FORMAT_B8G8R8A8_UNORM &&
            formats[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
            chosen = formats[i];
            break;
        }
    }
    if (caps.currentExtent.width != 0xffffffffu) {
        g.extent = caps.currentExtent;
    } else {
        g.extent.width = (uint32_t)g.clientW;
        g.extent.height = (uint32_t)g.clientH;
    }
    if (g.extent.width == 0 || g.extent.height == 0)
        return 2; /* minimised: try again next frame */

    wantImages = caps.minImageCount + 1;
    if (caps.maxImageCount != 0 && wantImages > caps.maxImageCount)
        wantImages = caps.maxImageCount;
    sci.surface = g.surface;
    sci.minImageCount = wantImages;
    sci.imageFormat = chosen.format;
    sci.imageColorSpace = chosen.colorSpace;
    sci.imageExtent = g.extent;
    sci.imageArrayLayers = 1;
    sci.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    sci.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    sci.preTransform = caps.currentTransform;
    sci.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    sci.presentMode = VK_PRESENT_MODE_FIFO_KHR;
    sci.clipped = VK_TRUE;
    sci.oldSwapchain = old;
    TRY(vk.vkCreateSwapchainKHR(g.device, &sci, NULL, &g.swapchain));
    if (old != VK_NULL_HANDLE)
        vk.vkDestroySwapchainKHR(g.device, old, NULL);
    g.format = chosen.format;

    TRY(vk.vkGetSwapchainImagesKHR(g.device, g.swapchain, &g.imageCount, NULL));
    g.images = (VkImage *)calloc(g.imageCount, sizeof(VkImage));
    g.views = (VkImageView *)calloc(g.imageCount, sizeof(VkImageView));
    g.renderFinished = (VkSemaphore *)calloc(g.imageCount, sizeof(VkSemaphore));
    TRY(vk.vkGetSwapchainImagesKHR(g.device, g.swapchain, &g.imageCount, g.images));

    if (g.depthOn && CreateDepth())
        goto fail;
    for (i = 0; i < g.imageCount; i++) {
        VkImageViewCreateInfo vi = {VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
        VkSemaphoreCreateInfo si = {VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};

        vi.image = g.images[i];
        vi.viewType = VK_IMAGE_VIEW_TYPE_2D;
        vi.format = g.format;
        vi.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        vi.subresourceRange.levelCount = 1;
        vi.subresourceRange.layerCount = 1;
        TRY(vk.vkCreateImageView(g.device, &vi, NULL, &g.views[i]));
        TRY(vk.vkCreateSemaphore(g.device, &si, NULL, &g.renderFinished[i]));
    }
    HgvkLog("Vulkan: swapchain %ux%u, %u images, format %d", g.extent.width, g.extent.height,
            g.imageCount, (int)g.format);
    return 0;
fail:
    return 1;
}

static int RecreateSwapchain(void)
{
    vk.vkDeviceWaitIdle(g.device);
    DestroySwapchain(1);
    return CreateSwapchain();
}

/* ---- Setup and teardown ------------------------------------------------- */

static int LoadFunctions(void)
{
#define X(name)                                                                 \
    vk.name = (PFN_##name)g.getProc(g.instance, #name);                         \
    if (vk.name == NULL) {                                                      \
        HgvkLog("Vulkan: missing function %s", #name);                          \
        return 1;                                                               \
    }
    VK_FUNCTIONS(X)
#undef X
    return 0;
}

static int CreatePipelines(void)
{
    VkPipelineShaderStageCreateInfo stages[2];
    VkVertexInputBindingDescription binding;
    VkVertexInputAttributeDescription attrs[4];
    VkPipelineVertexInputStateCreateInfo vin = {
        VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    VkPipelineInputAssemblyStateCreateInfo ia = {
        VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
    VkPipelineViewportStateCreateInfo vp = {VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
    VkPipelineRasterizationStateCreateInfo rs = {
        VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
    VkPipelineMultisampleStateCreateInfo ms = {
        VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
    VkPipelineColorBlendAttachmentState blendAtt;
    VkPipelineColorBlendStateCreateInfo cb = {
        VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
    VkDynamicState dynStates[2] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
    VkPipelineDynamicStateCreateInfo dyn = {VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
    VkPipelineDepthStencilStateCreateInfo ds = {
        VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
    /* dynamic rendering: the attachments' formats instead of a render pass, the same for every pipeline (Vk_Present
       and Vk_RenderView render to the swapchain's colour format, with g.depthFormat when the depth buffer is on) */
    VkPipelineRenderingCreateInfo pri = {VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
    static const VkPrimitiveTopology topo[3] = {VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
                                                VK_PRIMITIVE_TOPOLOGY_LINE_LIST,
                                                VK_PRIMITIVE_TOPOLOGY_POINT_LIST};
    int t, b;

    memset(stages, 0, sizeof(stages));
    stages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    stages[0].module = g.vert;
    stages[0].pName = "main";
    stages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    stages[1].module = g.frag;
    stages[1].pName = "main";

    binding.binding = 0;
    binding.stride = sizeof(HgvkVertex);
    binding.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
    attrs[0].location = 0;
    attrs[0].binding = 0;
    attrs[0].format = VK_FORMAT_R32G32B32_SFLOAT;
    attrs[0].offset = offsetof(HgvkVertex, x);
    attrs[1].location = 1;
    attrs[1].binding = 0;
    attrs[1].format = VK_FORMAT_R8G8B8A8_UNORM;
    attrs[1].offset = offsetof(HgvkVertex, rgba);
    attrs[2].location = 2;
    attrs[2].binding = 0;
    attrs[2].format = VK_FORMAT_R32G32_SFLOAT;
    attrs[2].offset = offsetof(HgvkVertex, u);
    attrs[3].location = 3;
    attrs[3].binding = 0;
    attrs[3].format = VK_FORMAT_R32_SFLOAT;
    attrs[3].offset = offsetof(HgvkVertex, iz);
    vin.vertexBindingDescriptionCount = 1;
    vin.pVertexBindingDescriptions = &binding;
    vin.vertexAttributeDescriptionCount = 4;
    vin.pVertexAttributeDescriptions = attrs;

    vp.viewportCount = 1;
    vp.scissorCount = 1;
    rs.polygonMode = VK_POLYGON_MODE_FILL;
    rs.cullMode = VK_CULL_MODE_NONE;
    rs.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    rs.lineWidth = 1.0f;
    ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    dyn.dynamicStateCount = 2;
    dyn.pDynamicStates = dynStates;

    memset(&blendAtt, 0, sizeof(blendAtt));
    blendAtt.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
                              VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    cb.attachmentCount = 1;
    cb.pAttachments = &blendAtt;

    /* Larger depth = nearer (depth is rhw scaled), so the clear is 0. */
    ds.depthCompareOp = VK_COMPARE_OP_GREATER_OR_EQUAL;

    pri.viewMask = 0;
    pri.colorAttachmentCount = 1;
    pri.pColorAttachmentFormats = &g.format;
    pri.depthAttachmentFormat = g.depthOn ? g.depthFormat : VK_FORMAT_UNDEFINED;
    pri.stencilAttachmentFormat = VK_FORMAT_UNDEFINED;

    for (t = 0; t < 4; t++) {
        for (b = 0; b < 2; b++) {
            VkGraphicsPipelineCreateInfo pi = {VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
            int overlay = t == 3;

            if (overlay && !b)
                continue;

            ia.topology = topo[overlay ? 0 : t];
            ds.depthTestEnable = g.depthOn && !overlay ? VK_TRUE : VK_FALSE;
            /* Translucent polygons are tested but do not hide what follows. */
            ds.depthWriteEnable = g.depthOn && !overlay && !b ? VK_TRUE : VK_FALSE;
            blendAtt.blendEnable = b ? VK_TRUE : VK_FALSE;
            /* The overlays hold premultiplied colours. */
            blendAtt.srcColorBlendFactor =
                overlay ? VK_BLEND_FACTOR_ONE : VK_BLEND_FACTOR_SRC_ALPHA;
            blendAtt.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
            blendAtt.colorBlendOp = VK_BLEND_OP_ADD;
            blendAtt.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
            blendAtt.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
            blendAtt.alphaBlendOp = VK_BLEND_OP_ADD;
            pi.stageCount = 2;
            pi.pStages = stages;
            pi.pVertexInputState = &vin;
            pi.pInputAssemblyState = &ia;
            pi.pViewportState = &vp;
            pi.pRasterizationState = &rs;
            pi.pMultisampleState = &ms;
            pi.pColorBlendState = &cb;
            pi.pDepthStencilState = &ds;
            pi.pDynamicState = &dyn;
            pi.pNext = &pri;
            pi.layout = g.pipelineLayout;
            pi.renderPass = VK_NULL_HANDLE;
            TRY(vk.vkCreateGraphicsPipelines(g.device, VK_NULL_HANDLE, 1, &pi, NULL,
                                             overlay ? &g.overlayPipeline : &g.pipelines[t][b]));
            if (!overlay) {
                /* painter's order, as 1.2's renderer drew everything (it had no depth buffer): for 1.2's particle
                   squares, which carry no depth */
                ds.depthTestEnable = VK_FALSE;
                ds.depthWriteEnable = VK_FALSE;
                TRY(vk.vkCreateGraphicsPipelines(g.device, VK_NULL_HANDLE, 1, &pi, NULL, &g.painterPipelines[t][b]));
            }
        }
    }
    return 0;
fail:
    return 1;
}

static int PickDevice(void)
{
    VkPhysicalDevice gpus[16];
    uint32_t count = 16, i, q;
    int best = -1, bestScore = -1;
    uint32_t bestFamily = 0;

    TRY(vk.vkEnumeratePhysicalDevices(g.instance, &count, gpus));
    for (i = 0; i < count; i++) {
        VkPhysicalDeviceProperties props;
        VkQueueFamilyProperties fam[16];
        uint32_t famCount = 16;
        VkExtensionProperties exts[256];
        uint32_t extCount = 256, e;
        int hasSwapchain = 0, score;

        vk.vkGetPhysicalDeviceProperties(gpus[i], &props);
        /* Vulkan 1.4 is the minimum: a GPU whose driver offers less is not used */
        if (props.apiVersion < VK_API_VERSION_1_4) {
            HgvkLog("Vulkan: GPU %u '%s' offers Vulkan %u.%u only (1.4 needed)", i, props.deviceName,
                    VK_API_VERSION_MAJOR(props.apiVersion), VK_API_VERSION_MINOR(props.apiVersion));
            continue;
        }
        vk.vkEnumerateDeviceExtensionProperties(gpus[i], NULL, &extCount, exts);
        for (e = 0; e < extCount; e++) {
            if (strcmp(exts[e].extensionName, VK_KHR_SWAPCHAIN_EXTENSION_NAME) == 0)
                hasSwapchain = 1;
        }
        vk.vkGetPhysicalDeviceQueueFamilyProperties(gpus[i], &famCount, fam);
        for (q = 0; q < famCount && hasSwapchain; q++) {
            VkBool32 present = VK_FALSE;

            vk.vkGetPhysicalDeviceSurfaceSupportKHR(gpus[i], q, g.surface, &present);
            if ((fam[q].queueFlags & VK_QUEUE_GRAPHICS_BIT) && present) {
                score = props.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU ? 2 : 1;
                HgvkLog("Vulkan: GPU %u '%s' type %d queue family %u", i, props.deviceName,
                        (int)props.deviceType, q);
                if (score > bestScore) {
                    bestScore = score;
                    best = (int)i;
                    bestFamily = q;
                }
                break;
            }
        }
    }
    if (best < 0) {
        HgvkLog("Vulkan: no GPU with Vulkan 1.4, graphics, present and swapchain support");
        return 1;
    }
    g.gpu = gpus[best];
    g.queueFamily = bestFamily;
    vk.vkGetPhysicalDeviceMemoryProperties(g.gpu, &g.memProps);
    return 0;
fail:
    return 1;
}

static void DestroyView(void);

void Vk_Shutdown(void)
{
    unsigned i;

    if (g.device != VK_NULL_HANDLE) {
        vk.vkDeviceWaitIdle(g.device);
        DestroyView();
        DropAllTextures();
        for (i = 0; i < FRAMES; i++) {
            FrameResources *f = &g.frames[i];
            void *vm = f->vertexMapped, *hm = f->hudMapped, *h2m = f->hud2Mapped;

            DestroyBuffer(&f->vertexBuffer, &f->vertexMemory, &vm);
            DestroyBuffer(&f->hudBuffer, &f->hudMemory, &hm);
            DestroyBuffer(&f->hud2Buffer, &f->hud2Memory, &h2m);
            f->hud2Mapped = NULL;
            if (f->fence != VK_NULL_HANDLE)
                vk.vkDestroyFence(g.device, f->fence, NULL);
            if (f->imageAvailable != VK_NULL_HANDLE)
                vk.vkDestroySemaphore(g.device, f->imageAvailable, NULL);
        }
        DestroyImageTexture(&g.white);
        DestroyImageTexture(&g.hud);
        DestroyImageTexture(&g.hud2);
        DestroySwapchain(0);
        for (i = 0; i < 6; i++) {
            if (g.pipelines[i / 2][i % 2] != VK_NULL_HANDLE)
                vk.vkDestroyPipeline(g.device, g.pipelines[i / 2][i % 2], NULL);
            if (g.painterPipelines[i / 2][i % 2] != VK_NULL_HANDLE)
                vk.vkDestroyPipeline(g.device, g.painterPipelines[i / 2][i % 2], NULL);
        }
        if (g.overlayPipeline != VK_NULL_HANDLE)
            vk.vkDestroyPipeline(g.device, g.overlayPipeline, NULL);
        for (i = 0; i < 4; i++) {
            if (g.samplers[i] != VK_NULL_HANDLE)
                vk.vkDestroySampler(g.device, g.samplers[i], NULL);
        }
        if (g.pool != VK_NULL_HANDLE)
            vk.vkDestroyDescriptorPool(g.device, g.pool, NULL);
        if (g.pipelineLayout != VK_NULL_HANDLE)
            vk.vkDestroyPipelineLayout(g.device, g.pipelineLayout, NULL);
        if (g.textureLayout != VK_NULL_HANDLE)
            vk.vkDestroyDescriptorSetLayout(g.device, g.textureLayout, NULL);
        if (g.samplerLayout != VK_NULL_HANDLE)
            vk.vkDestroyDescriptorSetLayout(g.device, g.samplerLayout, NULL);
        if (g.vert != VK_NULL_HANDLE)
            vk.vkDestroyShaderModule(g.device, g.vert, NULL);
        if (g.frag != VK_NULL_HANDLE)
            vk.vkDestroyShaderModule(g.device, g.frag, NULL);
        if (g.cmdPool != VK_NULL_HANDLE)
            vk.vkDestroyCommandPool(g.device, g.cmdPool, NULL);
        vk.vkDestroyDevice(g.device, NULL);
    }
    if (g.instance != VK_NULL_HANDLE) {
        if (g.surface != VK_NULL_HANDLE)
            vk.vkDestroySurfaceKHR(g.instance, g.surface, NULL);
        vk.vkDestroyInstance(g.instance, NULL);
    }
    free(g.verts);
    free(g.draws);
    memset(&g, 0, sizeof(g));
}

int Vk_IsReady(void)
{
    return g.ready;
}

int Vk_WindowSize(void *window, int *w, int *h)
{
    SDL_Window *wnd = PlatSdl_Window(window);

    *w = *h = 0;
    return wnd != NULL && SDL_GetWindowSizeInPixels(wnd, w, h);
}

int Vk_Init(void *window, int depthBuffer)
{
    VkApplicationInfo app = {VK_STRUCTURE_TYPE_APPLICATION_INFO};
    VkInstanceCreateInfo ici = {VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    const char *const *instExts;
    Uint32 instExtCount = 0;
    PFN_vkCreateInstance createInstance;
    float priority = 1.0f;
    VkDeviceQueueCreateInfo qci = {VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};
    const char *devExts[1] = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};
    VkDeviceCreateInfo dci = {VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
    VkPhysicalDeviceVulkan13Features features13 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES};
    VkPhysicalDeviceVulkan14Features features14 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES};
    VkCommandPoolCreateInfo cpi = {VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
    VkCommandBufferAllocateInfo cai = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
    VkDescriptorSetLayoutBinding lb;
    VkDescriptorSetLayoutCreateInfo lci = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
    VkPushConstantRange pcr;
    unsigned i;
    int rc;

    memset(&g, 0, sizeof(g));
    g.native = window;
    g.window = PlatSdl_Window(window);
    if (g.window == NULL || (SDL_GetWindowFlags(g.window) & SDL_WINDOW_VULKAN) == 0) {
        HgvkLog("Vulkan: no Vulkan window from SDL3 (%s)", SDL_GetError());
        return 1;
    }
    g.getProc = (PFN_vkGetInstanceProcAddr)SDL_Vulkan_GetVkGetInstanceProcAddr();
    instExts = SDL_Vulkan_GetInstanceExtensions(&instExtCount);
    if (g.getProc == NULL || instExts == NULL) {
        HgvkLog("Vulkan: the Vulkan loader is not available (%s)", SDL_GetError());
        return 1;
    }
    createInstance = (PFN_vkCreateInstance)g.getProc(NULL, "vkCreateInstance");
    if (createInstance == NULL) {
        HgvkLog("Vulkan: vkCreateInstance not available");
        goto fail;
    }
    {
        /* Vulkan 1.4 is the minimum: the loader must offer it */
        PFN_vkEnumerateInstanceVersion instanceVersion =
            (PFN_vkEnumerateInstanceVersion)g.getProc(NULL, "vkEnumerateInstanceVersion");
        uint32_t version = VK_API_VERSION_1_0;

        if (instanceVersion != NULL)
            instanceVersion(&version);
        if (version < VK_API_VERSION_1_4) {
            HgvkLog("Vulkan: the Vulkan loader offers %u.%u only (1.4 needed)", VK_API_VERSION_MAJOR(version),
                    VK_API_VERSION_MINOR(version));
            goto fail;
        }
    }
    app.pApplicationName = "Heavy Gear";
    app.apiVersion = VK_API_VERSION_1_4;
    ici.pApplicationInfo = &app;
    ici.enabledExtensionCount = instExtCount;
    ici.ppEnabledExtensionNames = instExts;
    HgvkLog("Vulkan: creating instance");
    TRY(createInstance(&ici, NULL, &g.instance));
    if (LoadFunctions())
        goto fail;

    HgvkLog("Vulkan: creating surface");
    if (!SDL_Vulkan_CreateSurface(g.window, g.instance, NULL, &g.surface)) {
        HgvkLog("Vulkan: SDL_Vulkan_CreateSurface: %s", SDL_GetError());
        goto fail;
    }
    if (PickDevice())
        goto fail;
    if (depthBuffer) {
        g.depthFormat = PickDepthFormat();
        g.depthOn = g.depthFormat != VK_FORMAT_UNDEFINED;
        HgvkLog("Vulkan: depth buffer %s (format %d)", g.depthOn ? "on" : "unavailable",
                (int)g.depthFormat);
    } else {
        HgvkLog("Vulkan: depth buffer off (nozbuf)");
    }

    HgvkLog("Vulkan: creating device");
    qci.queueFamilyIndex = g.queueFamily;
    qci.queueCount = 1;
    qci.pQueuePriorities = &priority;
    dci.queueCreateInfoCount = 1;
    dci.pQueueCreateInfos = &qci;
    dci.enabledExtensionCount = 1;
    dci.ppEnabledExtensionNames = devExts;
    /* dynamic rendering instead of render passes, synchronization2 for the barriers and submits (both core and
       required since 1.3), push descriptors for the texture set 0 (core and required since 1.4, but its use and the
       layout's PUSH_DESCRIPTOR flag need the feature enabled); nothing else is turned on */
    features13.dynamicRendering = VK_TRUE;
    features13.synchronization2 = VK_TRUE;
    features14.pushDescriptor = VK_TRUE;
    features13.pNext = &features14;
    dci.pNext = &features13;
    TRY(vk.vkCreateDevice(g.gpu, &dci, NULL, &g.device));
    vk.vkGetDeviceQueue(g.device, g.queueFamily, 0, &g.queue);

    HgvkLog("Vulkan: device created, setting up pools and shaders");
    cpi.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    cpi.queueFamilyIndex = g.queueFamily;
    TRY(vk.vkCreateCommandPool(g.device, &cpi, NULL, &g.cmdPool));
    cai.commandPool = g.cmdPool;
    cai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    cai.commandBufferCount = 1;
    TRY(vk.vkAllocateCommandBuffers(g.device, &cai, &g.uploadCmd));

    {
        VkShaderModuleCreateInfo smi = {VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};

        smi.codeSize = sizeof(hgvk_vert_spv);
        smi.pCode = hgvk_vert_spv;
        TRY(vk.vkCreateShaderModule(g.device, &smi, NULL, &g.vert));
        smi.codeSize = sizeof(hgvk_frag_spv);
        smi.pCode = hgvk_frag_spv;
        TRY(vk.vkCreateShaderModule(g.device, &smi, NULL, &g.frag));
    }

    memset(&lb, 0, sizeof(lb));
    lb.binding = 0;
    lb.descriptorCount = 1;
    lb.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
    lb.descriptorType = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
    lci.bindingCount = 1;
    lci.pBindings = &lb;
    /* set 0, the texture: pushed at draw time (PushTexture), no sets allocated for it */
    lci.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT;
    TRY(vk.vkCreateDescriptorSetLayout(g.device, &lci, NULL, &g.textureLayout));
    /* set 1, the sampler: one ordinary set per sampler (g.samplerSets) */
    lci.flags = 0;
    lb.descriptorType = VK_DESCRIPTOR_TYPE_SAMPLER;
    TRY(vk.vkCreateDescriptorSetLayout(g.device, &lci, NULL, &g.samplerLayout));
    {
        VkDescriptorSetLayout layouts[2];
        VkPipelineLayoutCreateInfo pli = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};

        layouts[0] = g.textureLayout;
        layouts[1] = g.samplerLayout;
        pcr.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        pcr.offset = 0;
        pcr.size = sizeof(PushConstants);
        pli.setLayoutCount = 2;
        pli.pSetLayouts = layouts;
        pli.pushConstantRangeCount = 1;
        pli.pPushConstantRanges = &pcr;
        TRY(vk.vkCreatePipelineLayout(g.device, &pli, NULL, &g.pipelineLayout));
    }
    {
        /* the four sampler sets, never freed one by one (they go with the pool) */
        VkDescriptorPoolSize size;
        VkDescriptorPoolCreateInfo dpi = {VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};

        size.type = VK_DESCRIPTOR_TYPE_SAMPLER;
        size.descriptorCount = 4;
        dpi.maxSets = 4;
        dpi.poolSizeCount = 1;
        dpi.pPoolSizes = &size;
        TRY(vk.vkCreateDescriptorPool(g.device, &dpi, NULL, &g.pool));
    }
    for (i = 0; i < 4; i++) {
        VkSamplerCreateInfo sci = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        VkDescriptorSetAllocateInfo dai = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
        VkDescriptorImageInfo info;
        VkWriteDescriptorSet w = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};

        sci.magFilter = sci.minFilter = (i & 2) ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
        sci.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
        sci.addressModeU = sci.addressModeV = sci.addressModeW =
            (i & 1) ? VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE : VK_SAMPLER_ADDRESS_MODE_REPEAT;
        TRY(vk.vkCreateSampler(g.device, &sci, NULL, &g.samplers[i]));
        dai.descriptorPool = g.pool;
        dai.descriptorSetCount = 1;
        dai.pSetLayouts = &g.samplerLayout;
        TRY(vk.vkAllocateDescriptorSets(g.device, &dai, &g.samplerSets[i]));
        info.sampler = g.samplers[i];
        info.imageView = VK_NULL_HANDLE;
        info.imageLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        w.dstSet = g.samplerSets[i];
        w.descriptorCount = 1;
        w.descriptorType = VK_DESCRIPTOR_TYPE_SAMPLER;
        w.pImageInfo = &info;
        vk.vkUpdateDescriptorSets(g.device, 1, &w, 0, NULL);
    }

    HgvkLog("Vulkan: creating swapchain");
    rc = CreateSwapchain();
    if (rc == 2)
        rc = 0; /* minimised at start: the swapchain is made on the first frame */
    if (rc)
        goto fail;
    if (g.format == VK_FORMAT_UNDEFINED) {
        /* the pipelines need the swapchain's colour format */
        HgvkLog("Vulkan: window has no size yet, cannot create the pipelines");
        goto fail;
    }
    HgvkLog("Vulkan: creating pipelines");
    if (CreatePipelines())
        goto fail;

    for (i = 0; i < FRAMES; i++) {
        FrameResources *f = &g.frames[i];
        VkCommandBufferAllocateInfo fai = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
        VkFenceCreateInfo fci = {VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
        VkSemaphoreCreateInfo sei = {VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
        void *mapped = NULL;

        fai.commandPool = g.cmdPool;
        fai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        fai.commandBufferCount = 1;
        TRY(vk.vkAllocateCommandBuffers(g.device, &fai, &f->cmd));
        fci.flags = VK_FENCE_CREATE_SIGNALED_BIT;
        TRY(vk.vkCreateFence(g.device, &fci, NULL, &f->fence));
        TRY(vk.vkCreateSemaphore(g.device, &sei, NULL, &f->imageAvailable));
        if (CreateBuffer(VERTEX_BUFFER_BYTES, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
                         &f->vertexBuffer, &f->vertexMemory, &mapped))
            goto fail;
        f->vertexMapped = (HgvkVertex *)mapped;
        mapped = NULL;
        if (CreateBuffer((VkDeviceSize)SCREEN_W * SCREEN_H * 4, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                         &f->hudBuffer, &f->hudMemory, &mapped))
            goto fail;
        f->hudMapped = (uint32_t *)mapped;
    }

    HgvkLog("Vulkan: creating per-frame resources done, uploading helper textures");
    {
        uint32_t whitePixel = 0xffffffffu;

        if (CreateImageTexture(&g.white, 1, 1, &whitePixel, 1))
            goto fail;
        if (CreateImageTexture(&g.hud, SCREEN_W, SCREEN_H, NULL, 0))
            goto fail;
    }
    g.ready = 1;
    HgvkLog("Vulkan: ready");
    return 0;
fail:
    HgvkLog("Vulkan: initialisation failed");
    Vk_Shutdown();
    return 1;
}

/* ---- Frame -------------------------------------------------------------- */

static int g_fogOn;
static uint32_t g_fogColour;

void Vk_SetFog(int enabled, uint32_t colour)
{
    g_fogOn = enabled != 0;
    g_fogColour = colour;
}

void Vk_AddDraw(int topology, int blend, int sampler, int keyed, int painter, HgvkTexture *tex,
                const HgvkVertex *verts, int count)
{
    Draw *last;
    const uint32_t maxVerts = VERTEX_BUFFER_BYTES / sizeof(HgvkVertex) - 16;

    if (!g.ready || count <= 0)
        return;
    if (g.vertCount + (uint32_t)count > maxVerts)
        return; /* more than one frame can hold: drop the rest */
    if (g.vertCount + (uint32_t)count > g.vertCap) {
        uint32_t cap = g.vertCap ? g.vertCap * 2 : 65536;
        HgvkVertex *grown;

        while (cap < g.vertCount + (uint32_t)count)
            cap *= 2;
        if (cap > maxVerts)
            cap = maxVerts;
        grown = (HgvkVertex *)realloc(g.verts, (size_t)cap * sizeof(HgvkVertex));
        if (grown == NULL)
            return;
        g.verts = grown;
        g.vertCap = cap;
    }
    memcpy(g.verts + g.vertCount, verts, (size_t)count * sizeof(HgvkVertex));

    last = g.drawCount ? &g.draws[g.drawCount - 1] : NULL;
    if (last != NULL && !last->clearDepth && last->topology == topology && last->blend == blend &&
        last->sampler == sampler && last->keyed == keyed && last->painter == painter && last->tex == tex) {
        last->count += (uint32_t)count;
    } else {
        Draw *d;

        if (g.drawCount == g.drawCap) {
            uint32_t cap = g.drawCap ? g.drawCap * 2 : 4096;
            Draw *grown = (Draw *)realloc(g.draws, (size_t)cap * sizeof(Draw));

            if (grown == NULL)
                return;
            g.draws = grown;
            g.drawCap = cap;
        }
        d = &g.draws[g.drawCount++];
        d->first = g.vertCount;
        d->count = (uint32_t)count;
        d->topology = (uint8_t)topology;
        d->blend = (uint8_t)blend;
        d->sampler = (uint8_t)sampler;
        d->keyed = (uint8_t)keyed;
        d->painter = (uint8_t)(painter != 0);
        d->clearDepth = 0;
        d->tex = tex;
    }
    g.vertCount += (uint32_t)count;
}

void Vk_ClearDepth(void)
{
    Draw *d;

    if (!g.ready || !g.depthOn)
        return;
    if (g.drawCount == g.drawCap) {
        uint32_t cap = g.drawCap ? g.drawCap * 2 : 4096;
        Draw *grown = (Draw *)realloc(g.draws, (size_t)cap * sizeof(Draw));

        if (grown == NULL)
            return;
        g.draws = grown;
        g.drawCap = cap;
    }
    d = &g.draws[g.drawCount++];
    memset(d, 0, sizeof(*d));
    d->first = g.vertCount;
    d->clearDepth = 1;
}

static void ResetBatch(void)
{
    g.vertCount = 0;
    g.drawCount = 0;
}

/* Records the batch's draws (Vk_AddDraw, Vk_ClearDepth) inside begun (dynamic) rendering whose vertex buffer holds the
   batch's vertices from 0; a depth clear covers clearExtent. Vk_Present and Vk_RenderView (the shell's 3D views)
   share it. */
/* Set 0 (the texture) is a push descriptor (Vulkan 1.4): the texture's view goes straight into the command buffer,
   as the one sampled-image binding the per-texture descriptor set held before. */
static void PushTexture(VkCommandBuffer cmd, const HgvkTexture *tex)
{
    VkDescriptorImageInfo imageInfo;
    VkWriteDescriptorSet write = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};

    imageInfo.sampler = VK_NULL_HANDLE;
    imageInfo.imageView = tex->view;
    imageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    write.dstSet = VK_NULL_HANDLE; /* ignored for a push */
    write.dstBinding = 0;
    write.dstArrayElement = 0;
    write.descriptorCount = 1;
    write.descriptorType = VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
    write.pImageInfo = &imageInfo;
    vk.vkCmdPushDescriptorSet(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, g.pipelineLayout, 0, 1, &write);
}

static void RecordDraws(VkCommandBuffer cmd, VkExtent2D clearExtent, PushConstants *pc)
{
    VkPipeline bound = VK_NULL_HANDLE;
    HgvkTexture *boundTex = NULL;
    int boundSampler = -1;
    uint32_t i;

    for (i = 0; i < g.drawCount; i++) {
        const Draw *d = &g.draws[i];
        VkPipeline pipe;
        HgvkTexture *tex;

        if (d->clearDepth) {
            VkClearAttachment ca;
            VkClearRect cr;

            memset(&ca, 0, sizeof(ca));
            ca.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
            ca.clearValue.depthStencil.depth = 0.0f; /* farthest, as at the frame's start */
            memset(&cr, 0, sizeof(cr));
            cr.rect.extent = clearExtent;
            cr.layerCount = 1;
            vk.vkCmdClearAttachments(cmd, 1, &ca, 1, &cr);
            continue;
        }
        pipe = d->painter ? g.painterPipelines[d->topology][d->blend] : g.pipelines[d->topology][d->blend];
        tex = d->tex != NULL ? d->tex : &g.white;

        if (pipe != bound) {
            vk.vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipe);
            bound = pipe;
        }
        if (tex != boundTex) {
            PushTexture(cmd, tex);
            boundTex = tex;
        }
        if (d->sampler != boundSampler) {
            vk.vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, g.pipelineLayout,
                                       1, 1, &g.samplerSets[d->sampler], 0, NULL);
            boundSampler = d->sampler;
        }
        pc->flags = d->keyed ? 1u : 0u;
        vk.vkCmdPushConstants(cmd, g.pipelineLayout,
                              VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0,
                              sizeof(*pc), pc);
        vk.vkCmdDraw(cmd, d->count, 1, d->first, 0);
    }
}

static uint8_t expand5[32], expand6[64];
static int expandReady;
/* The proportions the frame is laid out in (the viewport): the game's 4:3, or a whole picture's (Vk_PresentPicture). */
static int g_aspectW = SCREEN_W, g_aspectH = SCREEN_H;

/* (Re)creates the full-resolution layer's image and upload buffers for w x h. 0: ready. */
static int EnsureHud2(int w, int h)
{
    unsigned i;

    if (g.hud2W == w && g.hud2H == h && g.hud2.image != VK_NULL_HANDLE)
        return 0;
    vk.vkDeviceWaitIdle(g.device);
    DestroyImageTexture(&g.hud2);
    for (i = 0; i < FRAMES; i++) {
        FrameResources *f = &g.frames[i];
        void *m = f->hud2Mapped;

        DestroyBuffer(&f->hud2Buffer, &f->hud2Memory, &m);
        f->hud2Mapped = NULL;
    }
    g.hud2W = g.hud2H = 0;
    g.hud2Ready = 0;
    if (CreateImageTexture(&g.hud2, w, h, NULL, 0))
        goto fail;
    for (i = 0; i < FRAMES; i++) {
        FrameResources *f = &g.frames[i];
        void *m = NULL;

        if (CreateBuffer((VkDeviceSize)w * (VkDeviceSize)h * 4, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                         &f->hud2Buffer, &f->hud2Memory, &m))
            goto fail;
        f->hud2Mapped = (uint32_t *)m;
    }
    g.hud2W = w;
    g.hud2H = h;
    HgvkLog("Vulkan: full-resolution HUD layer %dx%d", w, h);
    return 0;
fail:
    HgvkLog("Vulkan: full-resolution HUD layer %dx%d could not be created", w, h);
    DestroyImageTexture(&g.hud2);
    for (i = 0; i < FRAMES; i++) {
        FrameResources *f = &g.frames[i];
        void *m = f->hud2Mapped;

        DestroyBuffer(&f->hud2Buffer, &f->hud2Memory, &m);
        f->hud2Mapped = NULL;
    }
    return 1;
}

void Vk_Present(const uint16_t *hud, int hudStrideBytes, const uint32_t *hud2, int hud2W,
                int hud2H)
{
    FrameResources *f = &g.frames[g.frameIndex];
    uint32_t imageIndex, i, quadFirst;
    VkResult r;
    VkCommandBufferBeginInfo bi = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
    VkRenderingAttachmentInfo colorAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    VkRenderingAttachmentInfo depthAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    VkRenderingInfo ri = {VK_STRUCTURE_TYPE_RENDERING_INFO};
    VkImageMemoryBarrier2 toAttach[2];
    PushConstants pc;
    float maxIz = 0.0f;
    VkViewport viewport;
    VkRect2D scissor;
    VkDeviceSize zero = 0;
    int cw, ch;
    uint32_t drawVerts = g.vertCount;
    VkPresentInfoKHR pi = {VK_STRUCTURE_TYPE_PRESENT_INFO_KHR};
    VkBufferImageCopy copy;
    uint32_t px, py;
    float scale, vw, vh;
    int useHud2 = 0;

    if (!g.ready)
        return;

    /* Follow window size changes. */
    Vk_WindowSize(g.native, &cw, &ch);
    if (g.swapchain == VK_NULL_HANDLE || cw != g.clientW || ch != g.clientH) {
        if (g.swapchain != VK_NULL_HANDLE) {
            int rcs = RecreateSwapchain();

            if (rcs == 1) {
                ResetBatch();
                return;
            }
        } else if (CreateSwapchain() != 0) {
            ResetBatch();
            return;
        }
    }
    if (g.imageCount == 0) {
        ResetBatch();
        return;
    }

    r = vk.vkWaitForFences(g.device, 1, &f->fence, VK_TRUE, UINT64_MAX);
    if (r != VK_SUCCESS) {
        HgvkLog("Vulkan: vkWaitForFences: %s", VkName(r));
        ResetBatch();
        return;
    }
    r = vk.vkAcquireNextImageKHR(g.device, g.swapchain, UINT64_MAX, f->imageAvailable,
                                 VK_NULL_HANDLE, &imageIndex);
    if (r == VK_ERROR_OUT_OF_DATE_KHR) {
        RecreateSwapchain();
        ResetBatch();
        return;
    }
    if (r != VK_SUCCESS && r != VK_SUBOPTIMAL_KHR) {
        HgvkLog("Vulkan: vkAcquireNextImageKHR: %s", VkName(r));
        ResetBatch();
        return;
    }
    vk.vkResetFences(g.device, 1, &f->fence);

    /* Vertices, then the two overlay quads (sim's 2D, full-resolution 2D) after them. */
    memcpy(f->vertexMapped, g.verts, (size_t)drawVerts * sizeof(HgvkVertex));
    quadFirst = drawVerts;
    {
        static const float qx[6] = {0, 640, 640, 0, 640, 0};
        static const float qy[6] = {0, 0, 480, 0, 480, 480};

        for (i = 0; i < 12; i++) {
            HgvkVertex *v = &f->vertexMapped[quadFirst + i];

            v->x = qx[i % 6];
            v->y = qy[i % 6];
            v->rhw = -1.0f; /* screen space */
            v->iz = -1.0f;  /* no depth */
            v->rgba = 0xffffffffu;
            v->u = qx[i % 6] / 640.0f;
            v->v = qy[i % 6] / 480.0f;
        }
    }
    if (hud2 != NULL && hud2W > 0 && hud2H > 0 && EnsureHud2(hud2W, hud2H) == 0) {
        memcpy(f->hud2Mapped, hud2, (size_t)hud2W * (size_t)hud2H * 4);
        useHud2 = 1;
    }

    /* RGB565 overlay to RGBA8, 0x0000 is transparent. */
    if (!expandReady) {
        for (px = 0; px < 64; px++) {
            expand5[px & 31] = (uint8_t)((px & 31) * 255 / 31);
            expand6[px] = (uint8_t)(px * 255 / 63);
        }
        expandReady = 1;
    }
    for (py = 0; py < SCREEN_H; py++) {
        const uint16_t *src = (const uint16_t *)((const uint8_t *)hud + (size_t)py * hudStrideBytes);
        uint32_t *dst = f->hudMapped + (size_t)py * SCREEN_W;

        for (px = 0; px < SCREEN_W; px++) {
            uint32_t p = src[px];

            if (p == 0) {
                dst[px] = 0;
            } else {
                dst[px] = expand5[p >> 11] | ((uint32_t)expand6[(p >> 5) & 63] << 8) |
                          ((uint32_t)expand5[p & 31] << 16) | 0xff000000u;
            }
        }
    }

    bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    vk.vkResetCommandBuffer(f->cmd, 0);
    vk.vkBeginCommandBuffer(f->cmd, &bi);

    ImageBarrier(f->cmd, g.hud.image, g.hudReady ? VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
                                                 : VK_IMAGE_LAYOUT_UNDEFINED,
                 VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                 g.hudReady ? VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT : VK_PIPELINE_STAGE_2_NONE,
                 g.hudReady ? VK_ACCESS_2_SHADER_READ_BIT : VK_ACCESS_2_NONE, VK_PIPELINE_STAGE_2_TRANSFER_BIT,
                 VK_ACCESS_2_TRANSFER_WRITE_BIT);
    memset(&copy, 0, sizeof(copy));
    copy.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    copy.imageSubresource.layerCount = 1;
    copy.imageExtent.width = SCREEN_W;
    copy.imageExtent.height = SCREEN_H;
    copy.imageExtent.depth = 1;
    vk.vkCmdCopyBufferToImage(f->cmd, f->hudBuffer, g.hud.image,
                              VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &copy);
    ImageBarrier(f->cmd, g.hud.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                 VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_PIPELINE_STAGE_2_TRANSFER_BIT,
                 VK_ACCESS_2_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
                 VK_ACCESS_2_SHADER_READ_BIT);
    g.hudReady = 1;
    if (useHud2) {
        ImageBarrier(f->cmd, g.hud2.image, g.hud2Ready ? VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
                                                       : VK_IMAGE_LAYOUT_UNDEFINED,
                     VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                     g.hud2Ready ? VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT : VK_PIPELINE_STAGE_2_NONE,
                     g.hud2Ready ? VK_ACCESS_2_SHADER_READ_BIT : VK_ACCESS_2_NONE,
                     VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT);
        copy.imageExtent.width = (uint32_t)g.hud2W;
        copy.imageExtent.height = (uint32_t)g.hud2H;
        vk.vkCmdCopyBufferToImage(f->cmd, f->hud2Buffer, g.hud2.image,
                                  VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &copy);
        ImageBarrier(f->cmd, g.hud2.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                     VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, VK_PIPELINE_STAGE_2_TRANSFER_BIT,
                     VK_ACCESS_2_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
                     VK_ACCESS_2_SHADER_READ_BIT);
        g.hud2Ready = 1;
    }

    /* Dynamic rendering. What the render pass did at its start, as one barrier: the swapchain image from UNDEFINED
       (its old contents dropped, the colour is cleared) to COLOR_ATTACHMENT_OPTIMAL and the depth buffer from
       UNDEFINED (cleared) to DEPTH_STENCIL_ATTACHMENT_OPTIMAL, with the stages and accesses of its EXTERNAL -> 0
       dependency (the colour output stage chains onto the acquire semaphore's wait; the depth buffer's writes of
       the frame before finish first). Synchronization2 puts the stages on each barrier: with depth both carry the
       union the one vkCmdPipelineBarrier call had (colour output and early/late fragment tests, both sides). */
    {
        VkPipelineStageFlags2 stages =
            g.depthOn ? VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT |
                            VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT
                      : VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;

        toAttach[0] = MakeImageBarrier(g.images[imageIndex], VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_UNDEFINED,
                                       VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, stages, VK_ACCESS_2_NONE, stages,
                                       VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT);
        if (g.depthOn)
            toAttach[1] = MakeImageBarrier(g.depthImage, VK_IMAGE_ASPECT_DEPTH_BIT, VK_IMAGE_LAYOUT_UNDEFINED,
                                           VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL, stages,
                                           VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT, stages,
                                           VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT |
                                               VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT);
        ImageBarriers(f->cmd, g.depthOn ? 2u : 1u, toAttach);
    }
    /* the render pass's attachments: colour cleared to opaque black and stored, depth cleared to 0 (farthest) and
       not stored */
    colorAtt.imageView = g.views[imageIndex];
    colorAtt.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    colorAtt.resolveMode = VK_RESOLVE_MODE_NONE;
    colorAtt.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    colorAtt.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    colorAtt.clearValue.color.float32[3] = 1.0f;
    depthAtt.imageView = g.depthView;
    depthAtt.imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
    depthAtt.resolveMode = VK_RESOLVE_MODE_NONE;
    depthAtt.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    depthAtt.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    depthAtt.clearValue.depthStencil.depth = 0.0f; /* farthest */
    ri.renderArea.extent = g.extent;
    ri.layerCount = 1;
    ri.colorAttachmentCount = 1;
    ri.pColorAttachments = &colorAtt;
    ri.pDepthAttachment = g.depthOn ? &depthAtt : NULL;

    /* Scale this frame's depth range to 0..1. */
    for (i = 0; i < drawVerts; i++) {
        if (g.verts[i].iz > maxIz)
            maxIz = g.verts[i].iz;
    }
    pc.depthScale = maxIz > 0.0f ? 1.0f / (maxIz * 1.0001f) : 1.0f;
    vk.vkCmdBeginRendering(f->cmd, &ri);

    /* 4:3 picture centred in the window (or the proportions of Vk_PresentPicture's picture). */
    scale = (float)g.extent.width / (float)g_aspectW;
    if ((float)g.extent.height / (float)g_aspectH < scale)
        scale = (float)g.extent.height / (float)g_aspectH;
    vw = (float)g_aspectW * scale;
    vh = (float)g_aspectH * scale;
    viewport.x = ((float)g.extent.width - vw) * 0.5f;
    viewport.y = ((float)g.extent.height - vh) * 0.5f;
    viewport.width = vw;
    viewport.height = vh;
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;
    scissor.offset.x = (int32_t)viewport.x;
    scissor.offset.y = (int32_t)viewport.y;
    scissor.extent.width = (uint32_t)vw;
    scissor.extent.height = (uint32_t)vh;
    vk.vkCmdSetViewport(f->cmd, 0, 1, &viewport);
    vk.vkCmdSetScissor(f->cmd, 0, 1, &scissor);
    vk.vkCmdBindVertexBuffers(f->cmd, 0, 1, &f->vertexBuffer, &zero);

    RecordDraws(f->cmd, g.extent, &pc);

    /* Overlay. */
    {
        pc.flags = 0;
        vk.vkCmdBindPipeline(f->cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, g.overlayPipeline);
        PushTexture(f->cmd, &g.hud);
        vk.vkCmdBindDescriptorSets(f->cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, g.pipelineLayout, 1,
                                   1, &g.samplerSets[1], 0, NULL);
        vk.vkCmdPushConstants(f->cmd, g.pipelineLayout,
                              VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0,
                              sizeof(pc), &pc);
        vk.vkCmdDraw(f->cmd, 6, 1, quadFirst, 0);
    }
    /* Full-resolution layer, 1:1 over the picture. */
    if (useHud2) {
        PushTexture(f->cmd, &g.hud2);
        vk.vkCmdBindDescriptorSets(f->cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, g.pipelineLayout, 1,
                                   1, &g.samplerSets[1], 0, NULL);
        vk.vkCmdDraw(f->cmd, 6, 1, quadFirst + 6, 0);
    }
    vk.vkCmdEndRendering(f->cmd);
    /* What the render pass did at its end (its final layout): the swapchain image to PRESENT_SRC_KHR once its colour
       writes are done; the present waits on the renderFinished semaphore signalled after it. The depth buffer stays
       in DEPTH_STENCIL_ATTACHMENT_OPTIMAL, as the render pass's final layout left it. The destination is NONE / NONE
       (the old bottom of pipe / 0: nothing in the command buffer waits on it). */
    ImageBarrier(f->cmd, g.images[imageIndex], VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                 VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
                 VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT, VK_PIPELINE_STAGE_2_NONE, VK_ACCESS_2_NONE);
    vk.vkEndCommandBuffer(f->cmd);

    /* waits on the acquire at colour output, signals renderFinished when done, the frame's fence */
    r = SubmitOne(f->cmd, f->imageAvailable, VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
                  g.renderFinished[imageIndex], f->fence);
    if (r != VK_SUCCESS)
        HgvkLog("Vulkan: vkQueueSubmit2: %s", VkName(r));

    pi.waitSemaphoreCount = 1;
    pi.pWaitSemaphores = &g.renderFinished[imageIndex];
    pi.swapchainCount = 1;
    pi.pSwapchains = &g.swapchain;
    pi.pImageIndices = &imageIndex;
    r = vk.vkQueuePresentKHR(g.queue, &pi);
    if (r == VK_ERROR_OUT_OF_DATE_KHR || r == VK_SUBOPTIMAL_KHR)
        RecreateSwapchain();
    else if (r != VK_SUCCESS)
        HgvkLog("Vulkan: vkQueuePresentKHR: %s", VkName(r));

    g.frameIndex = (g.frameIndex + 1) % FRAMES;
    ResetBatch();

    /* Keep the texture count bounded; also after a palette change (Vk_RequestDropAllTextures). */
    if (g.textureCount >= MAX_TEXTURES - 8 || g_dropAll) {
        g_dropAll = 0;
        HgvkLog("Vulkan: dropping %d cached textures", g.textureCount);
        vk.vkDeviceWaitIdle(g.device);
        DropAllTextures();
    }
}

/*
 * The loading screen (picture_api.h): a whole picture alone, scaled to the window keeping its own proportions. It
 * goes up as the full-resolution layer over an empty game layer, with no 3D.
 */
void Vk_PresentPicture(const uint32_t *rgba, int width, int height)
{
    static uint16_t empty[SCREEN_W * SCREEN_H];   /* 0x0000: transparent */

    if (rgba == NULL || width <= 0 || height <= 0)
        return;
    g_aspectW = width;
    g_aspectH = height;
    Vk_Present(empty, SCREEN_W * (int)sizeof(uint16_t), rgba, width, height);
    g_aspectW = SCREEN_W;
    g_aspectH = SCREEN_H;
}

/*
 * The shell's 3D views (the render path). 1.2's shell drew a 3D view's polygons in
 * software into its 8-bit menu picture, over what was drawn there before, at the moment the view drew; the menu
 * items drawn after it came on top. Here the polygons the batch holds (the sim's library hands them to Render, as
 * in a mission) are drawn off screen over a copy of the 32-bit menu picture, and the view's rectangle is copied
 * back into the picture: the picture's pixels under no polygon stay as they were, and what the shell draws after
 * comes on top, as in 1.2. The batch is emptied.
 */
static struct {
    int w, h;
    VkImage image;
    VkDeviceMemory memory;
    VkImageView imageView;
    VkImage depthImage;
    VkDeviceMemory depthMemory;
    VkImageView depthView;
    VkBuffer buffer; /* the picture up and back, w x h x 4 bytes */
    VkDeviceMemory bufferMemory;
    uint32_t *bufferMapped;
    VkCommandBuffer cmd;
} g_view;

static void DestroyView(void)
{
    void *m = g_view.bufferMapped;

    if (g.device == VK_NULL_HANDLE)
        return;
    if (g_view.imageView != VK_NULL_HANDLE)
        vk.vkDestroyImageView(g.device, g_view.imageView, NULL);
    if (g_view.image != VK_NULL_HANDLE)
        vk.vkDestroyImage(g.device, g_view.image, NULL);
    if (g_view.memory != VK_NULL_HANDLE)
        vk.vkFreeMemory(g.device, g_view.memory, NULL);
    if (g_view.depthView != VK_NULL_HANDLE)
        vk.vkDestroyImageView(g.device, g_view.depthView, NULL);
    if (g_view.depthImage != VK_NULL_HANDLE)
        vk.vkDestroyImage(g.device, g_view.depthImage, NULL);
    if (g_view.depthMemory != VK_NULL_HANDLE)
        vk.vkFreeMemory(g.device, g_view.depthMemory, NULL);
    DestroyBuffer(&g_view.buffer, &g_view.bufferMemory, &m);
    /* the command buffer goes with the pool */
    memset(&g_view, 0, sizeof(g_view));
}

/* A device-local image of the size with its view (colour or depth). 0: made. */
static int CreateViewImage(VkFormat format, VkImageUsageFlags usage, VkImageAspectFlags aspect, VkImage *image,
                           VkDeviceMemory *memory, VkImageView *view)
{
    VkImageCreateInfo ii = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    VkMemoryRequirements req;
    VkMemoryAllocateInfo ai = {VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    VkImageViewCreateInfo vi = {VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
    int type;

    ii.imageType = VK_IMAGE_TYPE_2D;
    ii.format = format;
    ii.extent.width = (uint32_t)g_view.w;
    ii.extent.height = (uint32_t)g_view.h;
    ii.extent.depth = 1;
    ii.mipLevels = 1;
    ii.arrayLayers = 1;
    ii.samples = VK_SAMPLE_COUNT_1_BIT;
    ii.tiling = VK_IMAGE_TILING_OPTIMAL;
    ii.usage = usage;
    ii.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    ii.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    TRY(vk.vkCreateImage(g.device, &ii, NULL, image));
    vk.vkGetImageMemoryRequirements(g.device, *image, &req);
    type = FindMemoryType(req.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (type < 0)
        type = FindMemoryType(req.memoryTypeBits, 0);
    if (type < 0)
        goto fail;
    ai.allocationSize = req.size;
    ai.memoryTypeIndex = (uint32_t)type;
    TRY(vk.vkAllocateMemory(g.device, &ai, NULL, memory));
    TRY(vk.vkBindImageMemory(g.device, *image, *memory, 0));
    vi.image = *image;
    vi.viewType = VK_IMAGE_VIEW_TYPE_2D;
    vi.format = format;
    vi.subresourceRange.aspectMask = aspect;
    vi.subresourceRange.levelCount = 1;
    vi.subresourceRange.layerCount = 1;
    TRY(vk.vkCreateImageView(g.device, &vi, NULL, view));
    return 0;
fail:
    return 1;
}

/* The off-screen target of w x h: the swapchain's colour format and the depth format, the formats the pipelines are
   made for (CreatePipelines). Vk_RenderView keeps the picture it is given (load) and leaves it ready to be read back.
   The command buffer is made last: with it the target is complete. 0: ready. */
static int EnsureView(int w, int h)
{
    VkCommandBufferAllocateInfo cai = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
    void *m = NULL;

    if (g_view.w == w && g_view.h == h && g_view.cmd != VK_NULL_HANDLE)
        return 0;
    vk.vkDeviceWaitIdle(g.device);
    DestroyView();
    g_view.w = w;
    g_view.h = h;
    if (CreateViewImage(g.format,
                        VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT |
                            VK_IMAGE_USAGE_TRANSFER_DST_BIT,
                        VK_IMAGE_ASPECT_COLOR_BIT, &g_view.image, &g_view.memory, &g_view.imageView))
        goto fail;
    if (g.depthOn && CreateViewImage(g.depthFormat, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
                                     VK_IMAGE_ASPECT_DEPTH_BIT, &g_view.depthImage, &g_view.depthMemory,
                                     &g_view.depthView))
        goto fail;

    if (CreateBuffer((VkDeviceSize)w * (VkDeviceSize)h * 4,
                     VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT, &g_view.buffer,
                     &g_view.bufferMemory, &m))
        goto fail;
    g_view.bufferMapped = (uint32_t *)m;
    cai.commandPool = g.cmdPool;
    cai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    cai.commandBufferCount = 1;
    TRY(vk.vkAllocateCommandBuffers(g.device, &cai, &g_view.cmd));
    HgvkLog("Vulkan: 3D view target %dx%d", w, h);
    return 0;
fail:
    HgvkLog("Vulkan: 3D view target %dx%d could not be created", w, h);
    DestroyView();
    return 1;
}

/* bytes R, G, B, A <-> the target's format: B8G8R8A8 swaps red and blue */
static uint32_t ViewSwap(uint32_t p, int bgra)
{
    return bgra ? (p & 0xff00ff00u) | (p >> 16 & 0xffu) | (p & 0xffu) << 16 : p;
}

void Vk_RenderView(uint32_t *rgba, int width, int height, int left, int top, int right, int bottom)
{
    VkCommandBufferBeginInfo bi = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
    VkRenderingAttachmentInfo colorAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    VkRenderingAttachmentInfo depthAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    VkRenderingInfo ri = {VK_STRUCTURE_TYPE_RENDERING_INFO};
    VkBufferImageCopy copy;
    VkViewport viewport;
    VkRect2D scissor;
    VkExtent2D extent;
    VkDeviceSize zero = 0;
    PushConstants pc;
    FrameResources *f;
    float maxIz = 0.0f;
    size_t n;
    uint32_t i;
    int x, y, bgra;

    if (!g.ready || rgba == NULL || width <= 0 || height <= 0 || g.drawCount == 0) {
        ResetBatch();
        return;
    }
    bgra = g.format == VK_FORMAT_B8G8R8A8_UNORM || g.format == VK_FORMAT_B8G8R8A8_SRGB;
    if ((!bgra && g.format != VK_FORMAT_R8G8B8A8_UNORM && g.format != VK_FORMAT_R8G8B8A8_SRGB) ||
        EnsureView(width, height) != 0) {
        ResetBatch();
        return;
    }
    if (left < 0)
        left = 0;
    if (top < 0)
        top = 0;
    if (right > width)
        right = width;
    if (bottom > height)
        bottom = height;
    if (left >= right || top >= bottom) {
        ResetBatch();
        return;
    }
    /* every frame's buffers are free once the device is idle: the batch goes into the current frame's vertices */
    vk.vkDeviceWaitIdle(g.device);
    f = &g.frames[g.frameIndex];
    memcpy(f->vertexMapped, g.verts, (size_t)g.vertCount * sizeof(HgvkVertex));
    n = (size_t)width * (size_t)height;
    for (i = 0; i < n; i++)
        g_view.bufferMapped[i] = ViewSwap(rgba[i], bgra);

    bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    vk.vkResetCommandBuffer(g_view.cmd, 0);
    vk.vkBeginCommandBuffer(g_view.cmd, &bi);
    ImageBarrier(g_view.cmd, g_view.image, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                 VK_PIPELINE_STAGE_2_NONE, VK_ACCESS_2_NONE, VK_PIPELINE_STAGE_2_TRANSFER_BIT,
                 VK_ACCESS_2_TRANSFER_WRITE_BIT);
    memset(&copy, 0, sizeof(copy));
    copy.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    copy.imageSubresource.layerCount = 1;
    copy.imageExtent.width = (uint32_t)width;
    copy.imageExtent.height = (uint32_t)height;
    copy.imageExtent.depth = 1;
    vk.vkCmdCopyBufferToImage(g_view.cmd, g_view.buffer, g_view.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1,
                              &copy);
    ImageBarrier(g_view.cmd, g_view.image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                 VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_PIPELINE_STAGE_2_TRANSFER_BIT,
                 VK_ACCESS_2_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
                 VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT);

    /* Dynamic rendering. The depth buffer from UNDEFINED (cleared) to DEPTH_STENCIL_ATTACHMENT_OPTIMAL, as the
       render pass did at its start (its implicit EXTERNAL -> 0 dependency: from the top of the pipe, nothing to make
       available). The picture is already in COLOR_ATTACHMENT_OPTIMAL (the barrier above), the render pass's
       initial layout for it. */
    if (g.depthOn) {
        VkImageMemoryBarrier2 db = MakeImageBarrier(g_view.depthImage, VK_IMAGE_ASPECT_DEPTH_BIT,
                                                    VK_IMAGE_LAYOUT_UNDEFINED,
                                                    VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
                                                    VK_PIPELINE_STAGE_2_NONE, VK_ACCESS_2_NONE,
                                                    VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT |
                                                        VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT,
                                                    VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT |
                                                        VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT);

        ImageBarriers(g_view.cmd, 1, &db);
    }
    extent.width = (uint32_t)width;
    extent.height = (uint32_t)height;
    /* the render pass's attachments: the picture loaded and stored, depth cleared to 0 (farthest) and not stored */
    colorAtt.imageView = g_view.imageView;
    colorAtt.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    colorAtt.resolveMode = VK_RESOLVE_MODE_NONE;
    colorAtt.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    colorAtt.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    depthAtt.imageView = g_view.depthView;
    depthAtt.imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
    depthAtt.resolveMode = VK_RESOLVE_MODE_NONE;
    depthAtt.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    depthAtt.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    depthAtt.clearValue.depthStencil.depth = 0.0f; /* farthest */
    ri.renderArea.extent = extent;
    ri.layerCount = 1;
    ri.colorAttachmentCount = 1;
    ri.pColorAttachments = &colorAtt;
    ri.pDepthAttachment = g.depthOn ? &depthAtt : NULL;
    for (i = 0; i < g.vertCount; i++) {
        if (g.verts[i].iz > maxIz)
            maxIz = g.verts[i].iz;
    }
    pc.flags = 0;
    pc.depthScale = maxIz > 0.0f ? 1.0f / (maxIz * 1.0001f) : 1.0f;
    vk.vkCmdBeginRendering(g_view.cmd, &ri);
    /* the vertices are in 640x480 picture pixels: the whole picture is the viewport, the view's rectangle the
       scissor */
    viewport.x = 0.0f;
    viewport.y = 0.0f;
    viewport.width = (float)width;
    viewport.height = (float)height;
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;
    scissor.offset.x = left;
    scissor.offset.y = top;
    scissor.extent.width = (uint32_t)(right - left);
    scissor.extent.height = (uint32_t)(bottom - top);
    vk.vkCmdSetViewport(g_view.cmd, 0, 1, &viewport);
    vk.vkCmdSetScissor(g_view.cmd, 0, 1, &scissor);
    vk.vkCmdBindVertexBuffers(g_view.cmd, 0, 1, &f->vertexBuffer, &zero);
    RecordDraws(g_view.cmd, extent, &pc);
    vk.vkCmdEndRendering(g_view.cmd);
    /* the render pass's final layout and the read-back barrier after it, in one: the picture to TRANSFER_SRC_OPTIMAL
       once its colour writes are done, before the copy reads it. The depth buffer stays as it is (the render pass's
       final layout was its attachment layout). */
    ImageBarrier(g_view.cmd, g_view.image, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                 VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
                 VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT, VK_PIPELINE_STAGE_2_TRANSFER_BIT,
                 VK_ACCESS_2_TRANSFER_READ_BIT);
    vk.vkCmdCopyImageToBuffer(g_view.cmd, g_view.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, g_view.buffer, 1,
                              &copy);
    vk.vkEndCommandBuffer(g_view.cmd);
    if (SubmitOne(g_view.cmd, VK_NULL_HANDLE, VK_PIPELINE_STAGE_2_NONE, VK_NULL_HANDLE, VK_NULL_HANDLE) ==
        VK_SUCCESS)
        vk.vkQueueWaitIdle(g.queue);
    else
        HgvkLog("Vulkan: the 3D view could not be drawn");

    /* the view's rectangle back into the picture, opaque */
    for (y = top; y < bottom; y++) {
        for (x = left; x < right; x++) {
            size_t at = (size_t)y * (size_t)width + (size_t)x;

            rgba[at] = ViewSwap(g_view.bufferMapped[at], bgra) | 0xff000000u;
        }
    }
    ResetBatch();
}
