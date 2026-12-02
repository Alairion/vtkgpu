// MIT License
//
// Copyright (c) 2021 Alexy Pellegrini
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#include "vulkan.hpp"

#include <memory>

#include "vulkan_functions.hpp"

namespace tph
{

namespace vulkan
{

instance::instance() = default;

instance::instance(const functions::loader& loader, const std::string& application_name, version application_version,
    version api_version, std::span<const char* const> layers, std::span<const char* const> extensions)
{
    VkApplicationInfo application_info{};
    application_info.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    application_info.pApplicationName = std::data(application_name);
    application_info.applicationVersion =
        VK_MAKE_VERSION(application_version.major, application_version.minor, application_version.patch);
    application_info.pEngineName = "Tephra";
    application_info.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    application_info.apiVersion = VK_MAKE_VERSION(api_version.major, api_version.minor, 0);

    VkInstanceCreateInfo create_info = {};
    create_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    create_info.pApplicationInfo = &application_info;
    create_info.enabledLayerCount = static_cast<std::uint32_t>(std::size(layers));
    create_info.ppEnabledLayerNames = std::data(layers);
    create_info.enabledExtensionCount = static_cast<std::uint32_t>(std::size(extensions));
    create_info.ppEnabledExtensionNames = std::data(extensions);

    vulkan::check(loader.global_functions().vkCreateInstance(&create_info, nullptr, &m_context.instance));
    m_functions = std::make_unique<functions::instance_level_functions>();
    load_instance_level_functions(m_context.instance, loader.external_functions(), *m_functions);
    m_context.functions = m_functions.get();
}

instance::instance(const functions::external_level_functions& external_functions, VkInstance instance) noexcept
{
    m_context.instance = instance;
    m_functions = std::make_unique<functions::instance_level_functions>();
    load_instance_level_functions(m_context.instance, external_functions, *m_functions);
    m_context.functions = m_functions.get();
}

instance::~instance()
{
    if(m_context.instance)
    {
        m_context->vkDestroyInstance(m_context.instance, nullptr);
    }
}

instance::instance(instance&& other) noexcept
: m_functions{std::move(other.m_functions)}
, m_context{std::exchange(other.m_context, instance_context{})}
{
}

instance& instance::operator=(instance&& other) noexcept
{
    m_functions = std::move(other.m_functions);
    m_context = std::exchange(other.m_context, m_context);

    return *this;
}

device::device() = default;

device::device(const instance_context& instance, VkPhysicalDevice physical_device, std::span<const char* const> layers,
    std::span<const char* const> extensions, std::span<const VkDeviceQueueCreateInfo> queues,
    const VkPhysicalDeviceFeatures& features, const void* feature_pnext)
{
    VkDeviceCreateInfo create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    create_info.pNext = feature_pnext;
    create_info.enabledLayerCount = static_cast<std::uint32_t>(std::size(layers));
    create_info.ppEnabledLayerNames = std::data(layers);
    create_info.enabledExtensionCount = static_cast<std::uint32_t>(std::size(extensions));
    create_info.ppEnabledExtensionNames = std::data(extensions);
    create_info.queueCreateInfoCount = static_cast<std::uint32_t>(std::size(queues));
    create_info.pQueueCreateInfos = std::data(queues);
    create_info.pEnabledFeatures = &features;

    vulkan::check(instance->vkCreateDevice(physical_device, &create_info, nullptr, &m_context.device));
    m_functions = std::make_unique<functions::device_level_functions>();
    load_device_level_functions(m_context.device, *instance.functions, *m_functions);
    m_context.functions = m_functions.get();
}

device::device(const instance_context& instance, VkDevice device) noexcept
{
    m_context.device = device;
    m_functions = std::make_unique<functions::device_level_functions>();
    load_device_level_functions(m_context.device, *instance.functions, *m_functions);
    m_context.functions = m_functions.get();
}

device::~device()
{
    if(m_context.device)
    {
        m_context->vkDestroyDevice(m_context.device, nullptr);
    }
}

device::device(device&& other) noexcept
: m_functions{std::move(other.m_functions)}
, m_context{std::exchange(other.m_context, device_context{})}
{
}

device& device::operator=(device&& other) noexcept
{
    m_functions = std::move(other.m_functions);
    m_context = std::exchange(other.m_context, m_context);

    return *this;
}

device_memory::device_memory(const device_context& context, std::uint32_t memory_type, std::uint64_t size)
: m_context{context}
{
    VkMemoryAllocateInfo allocation_info{};
    allocation_info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocation_info.memoryTypeIndex = memory_type;
    allocation_info.allocationSize = size;

    vulkan::check(m_context->vkAllocateMemory(m_context.device, &allocation_info, nullptr, &m_device_memory));
}

device_memory::~device_memory()
{
    if(m_device_memory)
    {
        m_context->vkFreeMemory(m_context.device, m_device_memory, nullptr);
    }
}


buffer::buffer(const device_context& context, std::uint64_t size, VkBufferUsageFlags usage): m_context{context}
{
    VkBufferCreateInfo create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    create_info.size = size;
    create_info.usage = usage;
    create_info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    vulkan::check(m_context->vkCreateBuffer(m_context.device, &create_info, nullptr, &m_buffer));
}

buffer::~buffer()
{
    if(m_buffer)
    {
        m_context->vkDestroyBuffer(m_context.device, m_buffer, nullptr);
    }
}


buffer_view::buffer_view(
    const device_context& context, VkBuffer buffer, VkFormat format, std::uint64_t offset, std::uint64_t size)
: m_context{context}
{
    VkBufferViewCreateInfo create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_BUFFER_VIEW_CREATE_INFO;
    create_info.buffer = buffer;
    create_info.format = format;
    create_info.offset = offset;
    create_info.range = size;

    vulkan::check(m_context->vkCreateBufferView(m_context.device, &create_info, nullptr, &m_buffer_view));
}

buffer_view::~buffer_view()
{
    if(m_buffer_view)
    {
        m_context->vkDestroyBufferView(m_context.device, m_buffer_view, nullptr);
    }
}


image::image(const device_context& context, const VkImageCreateInfo& info): m_context{context}
{
    vulkan::check(m_context->vkCreateImage(m_context.device, &info, nullptr, &m_image));
}

image::~image()
{
    if(m_context.device && m_image)
    {
        m_context->vkDestroyImage(m_context.device, m_image, nullptr);
    }
}


image_view::image_view(const device_context& context, const VkImageViewCreateInfo& info): m_context{context}
{
    vulkan::check(m_context->vkCreateImageView(m_context.device, &info, nullptr, &m_image_view));
}

image_view::~image_view()
{
    if(m_image_view)
    {
        m_context->vkDestroyImageView(m_context.device, m_image_view, nullptr);
    }
}


sampler::sampler(const device_context& context, const VkSamplerCreateInfo& info): m_context{context}
{
    vulkan::check(m_context->vkCreateSampler(m_context.device, &info, nullptr, &m_sampler));
}

sampler::~sampler()
{
    if(m_sampler)
    {
        m_context->vkDestroySampler(m_context.device, m_sampler, nullptr);
    }
}


framebuffer::framebuffer(const device_context& context, VkRenderPass render_pass,
    std::span<const VkImageView> attachments, VkExtent2D size, std::uint32_t layers)
: m_context{context}
{
    VkFramebufferCreateInfo create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    create_info.renderPass = render_pass;
    create_info.attachmentCount = static_cast<std::uint32_t>(std::size(attachments));
    create_info.pAttachments = std::data(attachments);
    create_info.width = size.width;
    create_info.height = size.height;
    create_info.layers = layers;

    vulkan::check(m_context->vkCreateFramebuffer(m_context.device, &create_info, nullptr, &m_framebuffer));
}

framebuffer::~framebuffer()
{
    if(m_framebuffer)
    {
        m_context->vkDestroyFramebuffer(m_context.device, m_framebuffer, nullptr);
    }
}


shader::shader(const device_context& context, std::size_t size, const std::uint32_t* code): m_context{context}
{
    VkShaderModuleCreateInfo create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    create_info.codeSize = static_cast<std::uint32_t>(size);
    create_info.pCode = code;

    vulkan::check(m_context->vkCreateShaderModule(m_context.device, &create_info, nullptr, &m_shader));
}

shader::~shader()
{
    if(m_shader)
    {
        m_context->vkDestroyShaderModule(m_context.device, m_shader, nullptr);
    }
}


semaphore::semaphore(const device_context& context, VkFlags type, std::uint64_t initial): m_context{context}
{
    VkSemaphoreCreateInfo create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

#ifdef VK_VERSION_1_2
    VkSemaphoreTypeCreateInfo type_info{};
    type_info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO;
    type_info.semaphoreType = static_cast<VkSemaphoreType>(type);
    type_info.initialValue = initial;

    create_info.pNext = &type_info;
#else
    if(type != 0 || initial != 0)
    {
        throw error{VK_ERROR_INCOMPATIBLE_DRIVER};
    }
#endif

    vulkan::check(m_context->vkCreateSemaphore(m_context.device, &create_info, nullptr, &m_semaphore));
}

semaphore::~semaphore()
{
    if(m_semaphore)
    {
        m_context->vkDestroySemaphore(m_context.device, m_semaphore, nullptr);
    }
}


fence::fence(const device_context& context, VkFenceCreateFlags flags): m_context{context}
{
    VkFenceCreateInfo create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    create_info.flags = flags;

    vulkan::check(m_context->vkCreateFence(m_context.device, &create_info, nullptr, &m_fence));
}

fence::~fence()
{
    if(m_fence)
    {
        m_context->vkDestroyFence(m_context.device, m_fence, nullptr);
    }
}


event::event(const device_context& context): m_context{context}
{
    VkEventCreateInfo create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_EVENT_CREATE_INFO;

    vulkan::check(m_context->vkCreateEvent(m_context.device, &create_info, nullptr, &m_event));
}

event::~event()
{
    if(m_event)
    {
        m_context->vkDestroyEvent(m_context.device, m_event, nullptr);
    }
}


command_pool::command_pool(const device_context& context, uint32_t queue_family, VkCommandPoolCreateFlags flags)
: m_context{context}
{
    VkCommandPoolCreateInfo create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    create_info.flags = flags;
    create_info.queueFamilyIndex = queue_family;

    vulkan::check(m_context->vkCreateCommandPool(m_context.device, &create_info, nullptr, &m_command_pool));
}

command_pool::~command_pool()
{
    if(m_command_pool)
    {
        m_context->vkDestroyCommandPool(m_context.device, m_command_pool, nullptr);
    }
}


command_buffer::command_buffer(const device_context& context, VkCommandPool command_pool, VkCommandBufferLevel level)
: m_context{context}, m_command_pool{command_pool}
{
    VkCommandBufferAllocateInfo allocate_info{};
    allocate_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocate_info.commandPool = command_pool;
    allocate_info.level = level;
    allocate_info.commandBufferCount = 1;

    vulkan::check(m_context->vkAllocateCommandBuffers(m_context.device, &allocate_info, &m_command_buffer));
}

command_buffer::~command_buffer()
{
    if(m_command_buffer)
    {
        m_context->vkFreeCommandBuffers(m_context.device, m_command_pool, 1, &m_command_buffer);
    }
}


descriptor_set_layout::descriptor_set_layout(const device_context& context,
    std::span<const VkDescriptorSetLayoutBinding> bindings, const void* pnext, VkDescriptorSetLayoutCreateFlags flags)
: m_context{context}
{
    VkDescriptorSetLayoutCreateInfo create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    create_info.pNext = pnext;
    create_info.flags = flags;
    create_info.bindingCount = static_cast<std::uint32_t>(std::size(bindings));
    create_info.pBindings = std::data(bindings);

    vulkan::check(
        m_context->vkCreateDescriptorSetLayout(m_context.device, &create_info, nullptr, &m_descriptor_set_layout));
}

descriptor_set_layout::~descriptor_set_layout()
{
    if(m_descriptor_set_layout)
    {
        m_context->vkDestroyDescriptorSetLayout(m_context.device, m_descriptor_set_layout, nullptr);
    }
}


descriptor_pool::descriptor_pool(const device_context& context, std::span<const VkDescriptorPoolSize> sizes,
    std::uint32_t max_sets, VkDescriptorPoolCreateFlags flags)
: m_context{context}
{
    VkDescriptorPoolCreateInfo create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    create_info.flags = flags;
    create_info.poolSizeCount = static_cast<std::uint32_t>(std::size(sizes));
    create_info.pPoolSizes = std::data(sizes);
    create_info.maxSets = max_sets;

    vulkan::check(m_context->vkCreateDescriptorPool(m_context.device, &create_info, nullptr, &m_descriptor_pool));
}

descriptor_pool::~descriptor_pool()
{
    if(m_descriptor_pool)
    {
        m_context->vkDestroyDescriptorPool(m_context.device, m_descriptor_pool, nullptr);
    }
}


descriptor_set::descriptor_set(const device_context& context, VkDescriptorPool descriptor_pool,
    VkDescriptorSetLayout descriptor_set_layout, const void* pnext)
: m_context{context}
{
    VkDescriptorSetAllocateInfo allocator_info{};
    allocator_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    allocator_info.pNext = pnext;
    allocator_info.descriptorPool = descriptor_pool;
    allocator_info.descriptorSetCount = 1;
    allocator_info.pSetLayouts = &descriptor_set_layout;

    vulkan::check(m_context->vkAllocateDescriptorSets(m_context.device, &allocator_info, &m_descriptor_set));
}


pipeline_layout::pipeline_layout(const device_context& context, std::span<const VkDescriptorSetLayout> layouts,
    std::span<const VkPushConstantRange> ranges)
: m_context{context}
{
    VkPipelineLayoutCreateInfo create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    create_info.setLayoutCount = static_cast<std::uint32_t>(std::size(layouts));
    create_info.pSetLayouts = std::data(layouts);
    create_info.pushConstantRangeCount = static_cast<std::uint32_t>(std::size(ranges));
    create_info.pPushConstantRanges = std::data(ranges);

    vulkan::check(m_context->vkCreatePipelineLayout(m_context.device, &create_info, nullptr, &m_pipeline_layout));
}

pipeline_layout::~pipeline_layout()
{
    if(m_pipeline_layout)
    {
        m_context->vkDestroyPipelineLayout(m_context.device, m_pipeline_layout, nullptr);
    }
}


render_pass::render_pass(const device_context& context, std::span<const VkAttachmentDescription> attachments,
    std::span<const VkSubpassDescription> subpasses, std::span<const VkSubpassDependency> dependencies)
: m_context{context}
{
    VkRenderPassCreateInfo create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    create_info.attachmentCount = static_cast<std::uint32_t>(std::size(attachments));
    create_info.pAttachments = std::data(attachments);
    create_info.subpassCount = static_cast<std::uint32_t>(std::size(subpasses));
    create_info.pSubpasses = std::data(subpasses);
    create_info.dependencyCount = static_cast<std::uint32_t>(std::size(dependencies));
    create_info.pDependencies = std::data(dependencies);

    vulkan::check(m_context->vkCreateRenderPass(m_context.device, &create_info, nullptr, &m_render_pass));
}

render_pass::~render_pass()
{
    if(m_render_pass)
    {
        m_context->vkDestroyRenderPass(m_context.device, m_render_pass, nullptr);
    }
}


pipeline::pipeline(
    const device_context& context, const VkGraphicsPipelineCreateInfo& create_info, VkPipelineCache cache)
: m_context{context}
{
    vulkan::check(m_context->vkCreateGraphicsPipelines(m_context.device, cache, 1, &create_info, nullptr, &m_pipeline));
}

pipeline::pipeline(const device_context& context, const VkComputePipelineCreateInfo& create_info, VkPipelineCache cache)
: m_context{context}
{
    vulkan::check(m_context->vkCreateComputePipelines(m_context.device, cache, 1, &create_info, nullptr, &m_pipeline));
}

pipeline::~pipeline()
{
    if(m_pipeline)
    {
        m_context->vkDestroyPipeline(m_context.device, m_pipeline, nullptr);
    }
}


pipeline_cache::pipeline_cache(const device_context& context, const void* initial_data, std::size_t size)
: m_context{context}
{
    VkPipelineCacheCreateInfo create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO;
    create_info.pInitialData = initial_data;
    create_info.initialDataSize = size;

    vulkan::check(m_context->vkCreatePipelineCache(m_context.device, &create_info, nullptr, &m_pipeline_cache));
}

pipeline_cache::~pipeline_cache()
{
    if(m_pipeline_cache)
    {
        m_context->vkDestroyPipelineCache(m_context.device, m_pipeline_cache, nullptr);
    }
}


query_pool::query_pool(
    const device_context& context, VkQueryType type, std::uint32_t count, VkQueryPipelineStatisticFlags statistics)
: m_context{context}
{
    VkQueryPoolCreateInfo create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO;
    create_info.queryType = type;
    create_info.queryCount = count;
    create_info.pipelineStatistics = statistics;

    vulkan::check(m_context->vkCreateQueryPool(m_context.device, &create_info, nullptr, &m_query_pool));
}

query_pool::~query_pool()
{
    if(m_query_pool)
    {
        m_context->vkDestroyQueryPool(m_context.device, m_query_pool, nullptr);
    }
}


debug_messenger::debug_messenger(const instance_context& instance, PFN_vkDebugUtilsMessengerCallbackEXT callback,
    VkDebugUtilsMessageSeverityFlagBitsEXT severity, VkDebugUtilsMessageTypeFlagBitsEXT type, void* userdata)
: m_context{instance}
{
    // Do not create the messenger if the extension is disabled, this will do nothing at runtime.
    if(m_context->vkCreateDebugUtilsMessengerEXT)
    {
        VkDebugUtilsMessengerCreateInfoEXT create_info{};
        create_info.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
        create_info.messageSeverity = severity;
        create_info.messageType = type;
        create_info.pfnUserCallback = callback;
        create_info.pUserData = userdata;

        vulkan::check(
            m_context->vkCreateDebugUtilsMessengerEXT(m_context.instance, &create_info, nullptr, &m_debug_messenger));
    }
}

debug_messenger::~debug_messenger()
{
    if(m_debug_messenger)
    {
        m_context->vkDestroyDebugUtilsMessengerEXT(m_context.instance, m_debug_messenger, nullptr);
    }
}


#ifdef TPH_PLATFORM_ANDROID
surface::surface(const instance_context& instance, const android_surface_info& info): m_context{instance}
{
    VkAndroidSurfaceCreateInfoKHR create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR;
    create_info.window = info.window;

    vulkan::check(m_context->vkCreateAndroidSurfaceKHR(m_context.instance, &create_info, nullptr, &m_surface));
}
#endif

#ifdef TPH_PLATFORM_IOS
surface::surface(const instance_context& instance, const ios_surface_info& info): m_context{instance}
{
    VkIOSSurfaceCreateInfoMVK create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR;
    create_info.pView = info.view;

    vulkan::check(m_context->vkCreateIOSSurfaceMVK(m_context.instance, &create_info, nullptr, &m_surface));
}
#endif

#ifdef TPH_PLATFORM_WIN32
surface::surface(const instance_context& instance, const win32_surface_info& info): m_context{instance}
{
    VkWin32SurfaceCreateInfoKHR create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
    create_info.hinstance = reinterpret_cast<HINSTANCE>(info.instance);
    create_info.hwnd = reinterpret_cast<HWND>(info.window);

    vulkan::check(m_context->vkCreateWin32SurfaceKHR(m_context.instance, &create_info, nullptr, &m_surface));
}
#endif

#ifdef TPH_PLATFORM_MACOS
surface::surface(const instance_context& instance, const macos_surface_info& info): m_context{instance}
{
    VkMacOSSurfaceCreateInfoMVK create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR;
    create_info.pView = info.view;

    vulkan::check(m_context->vkCreateMacOSSurfaceMVK(m_context.instance, &create_info, nullptr, &m_surface));
}
#endif

#ifdef TPH_PLATFORM_XLIB
surface::surface(const instance_context& instance, const xlib_surface_info& info): m_context{instance}
{
    VkXlibSurfaceCreateInfoKHR create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR;
    create_info.dpy = info.display;
    create_info.window = info.window;

    vulkan::check(m_context->vkCreateXlibSurfaceKHR(m_context.instance, &create_info, nullptr, &m_surface));
}
#endif

#ifdef TPH_PLATFORM_XCB
surface::surface(const instance_context& instance, const xcb_surface_info& info): m_context{instance}
{
    VkXcbSurfaceCreateInfoKHR create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR;
    create_info.connection = info.connection;
    create_info.window = info.window;

    vulkan::check(m_context->vkCreateXcbSurfaceKHR(m_context.instance, &create_info, nullptr, &m_surface));
}
#endif

#ifdef TPH_PLATFORM_WAYLAND
surface::surface(const instance_context& instance, const wayland_surface_info& info): m_context{instance}
{
    VkWaylandSurfaceCreateInfoKHR create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_ANDROID_SURFACE_CREATE_INFO_KHR;
    create_info.display = info.display;
    create_info.window = info.window;

    vulkan::check(m_context->vkCreateWaylandSurfaceKHR(m_context.instance, &create_info, nullptr, &m_surface));
}
#endif

surface::~surface()
{
    if(m_surface)
    {
        m_context->vkDestroySurfaceKHR(m_context.instance, m_surface, nullptr);
    }
}

swapchain::swapchain(const device_context& context, VkSurfaceKHR surface, VkExtent2D size, std::uint32_t image_count,
    VkSurfaceFormatKHR format, VkImageUsageFlags usage, std::span<const std::uint32_t> families,
    VkSurfaceTransformFlagBitsKHR transform, VkCompositeAlphaFlagBitsKHR composite, VkPresentModeKHR present_mode,
    VkBool32 clipped, VkSwapchainKHR old)
: m_context{context}
{
    VkSwapchainCreateInfoKHR create_info{};
    create_info.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    create_info.surface = surface;
    create_info.imageExtent = size;
    create_info.minImageCount = image_count;
    create_info.imageFormat = format.format;
    create_info.imageColorSpace = format.colorSpace;
    create_info.imageUsage = usage;
    create_info.imageArrayLayers = 1;

    if(std::empty(families))
    {
        create_info.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    }
    else
    {
        create_info.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
        create_info.queueFamilyIndexCount = static_cast<std::uint32_t>(std::size(families));
        create_info.pQueueFamilyIndices = std::data(families);
    }

    create_info.preTransform = transform;
    create_info.compositeAlpha = composite;
    create_info.presentMode = present_mode;
    create_info.clipped = clipped;
    create_info.oldSwapchain = old;

    vulkan::check(m_context->vkCreateSwapchainKHR(m_context.device, &create_info, nullptr, &m_swapchain));
}

swapchain::~swapchain()
{
    if(m_swapchain)
    {
        m_context->vkDestroySwapchainKHR(m_context.device, m_swapchain, nullptr);
    }
}

}

}
