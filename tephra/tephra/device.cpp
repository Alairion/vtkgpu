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

#include "device.hpp"

#include <algorithm>
#include <iostream>
#include <string_view>

#include "tphvk/vulkan_functions.hpp"
#include "application.hpp"
#include "bits.hpp"

using namespace tph::vulkan::functions;

namespace tph
{

namespace
{

std::vector<VkLayerProperties> available_layers(application& app, VkPhysicalDevice phydev)
{
    std::vector<VkLayerProperties> extensions{};

    std::uint32_t count{};
    app->vkEnumerateDeviceLayerProperties(phydev, &count, nullptr);
    extensions.resize(count);
    app->vkEnumerateDeviceLayerProperties(phydev, &count, std::data(extensions));

    return extensions;
}

std::string_view layer_name(device_layer layer)
{
    switch(layer)
    {
    case device_layer::validation:
        return "VK_LAYER_KHRONOS_validation";
    default:
        throw std::runtime_error{"Unknown value given to layer_name"};
    }
}

std::vector<const char*> filter_layers(application& app, VkPhysicalDevice phydev, std::vector<device_layer>& asked)
{
    const std::vector<VkLayerProperties> available{available_layers(app, phydev)};

    std::vector<const char*> output{};
    output.reserve(available.size());

    std::erase_if(asked, [&output, available](device_layer layer)
    {
        const auto name = layer_name(layer);
        const auto it = std::find_if(std::begin(available), std::end(available), [&name](const VkLayerProperties& prop)
        {
            return name == prop.layerName;
        });

        if(it != std::end(available))
        {
            // keep it
            output.emplace_back(name.data());
            return false;
        }

        return true;
    });

    return output;
}

std::vector<VkExtensionProperties> available_extensions(
    application& app, VkPhysicalDevice phydev, const std::vector<const char*>& layers)
{
    std::vector<VkExtensionProperties> extensions{};

    std::uint32_t count{};
    app->vkEnumerateDeviceExtensionProperties(phydev, nullptr, &count, nullptr);
    extensions.resize(count);
    app->vkEnumerateDeviceExtensionProperties(phydev, nullptr, &count, std::data(extensions));

    for(auto layer : layers)
    {
        std::vector<VkExtensionProperties> layer_extensions{};

        app->vkEnumerateDeviceExtensionProperties(phydev, layer, &count, nullptr);
        layer_extensions.resize(count);
        app->vkEnumerateDeviceExtensionProperties(phydev, layer, &count, std::data(layer_extensions));

        extensions.insert(std::cend(extensions), std::cbegin(layer_extensions), std::cend(layer_extensions));
    }

    return extensions;
}

std::string_view extension_name(device_extension extension)
{
    switch(extension)
    {
    case device_extension::swapchain:
        return "VK_KHR_swapchain";
    case device_extension::push_descriptor:
        return "VK_KHR_push_descriptor";
    case device_extension::mesh_shader:
        return "VK_EXT_mesh_shader";
    default:
        throw std::runtime_error{"Unknown extension given to extension_name"};
    }
}

std::vector<const char*> filter_extensions(application& app, VkPhysicalDevice phydev,
    const std::vector<const char*>& layers, std::vector<device_extension>& asked)
{
    const std::vector<VkExtensionProperties> available{available_extensions(app, phydev, layers)};

    std::vector<const char*> output{};
    output.reserve(available.size());

    std::erase_if(asked, [&output, available](device_extension extension)
    {
        const auto name = extension_name(extension);
        const auto it = std::find_if(std::begin(available), std::end(available), [&name](const VkExtensionProperties& prop)
        {
            return name == prop.extensionName;
        });

        if(it != std::end(available))
        {
            // keep it
            output.emplace_back(name.data());
            return false;
        }

        return true;
    });

    return output;
}

VkPhysicalDeviceFeatures parse_enabled_features(const physical_device_features& features)
{
    VkPhysicalDeviceFeatures output{};

    const auto vkbool = [](bool value)
    {
        return static_cast<VkBool32>(value);
    };

    output.robustBufferAccess = vkbool(features.robust_buffer_access);
    output.fullDrawIndexUint32 = vkbool(features.full_draw_index_uint32);
    output.imageCubeArray = vkbool(features.image_cube_array);
    output.independentBlend = vkbool(features.independent_blend);
    output.geometryShader = vkbool(features.geometry_shader);
    output.tessellationShader = vkbool(features.tessellation_shader);
    output.sampleRateShading = vkbool(features.sample_shading);
    output.dualSrcBlend = vkbool(features.dual_src_blend);
    output.logicOp = vkbool(features.logic_op);
    output.multiDrawIndirect = vkbool(features.multi_draw_indirect);
    output.drawIndirectFirstInstance = vkbool(features.draw_indirect_first_instance);
    output.depthClamp = vkbool(features.depth_clamp);
    output.depthBiasClamp = vkbool(features.depth_bias_clamp);
    output.fillModeNonSolid = vkbool(features.fill_mode_non_solid);
    output.depthBounds = vkbool(features.depth_bounds);
    output.wideLines = vkbool(features.wide_lines);
    output.largePoints = vkbool(features.large_points);
    output.alphaToOne = vkbool(features.alpha_to_one);
    output.multiViewport = vkbool(features.multi_viewport);
    output.samplerAnisotropy = vkbool(features.sampler_anisotropy);
    output.occlusionQueryPrecise = vkbool(features.occlusion_query_precise);
    output.pipelineStatisticsQuery = vkbool(features.pipeline_statistics_query);
    output.vertexPipelineStoresAndAtomics = vkbool(features.vertex_pipeline_stores_and_atomics);
    output.fragmentStoresAndAtomics = vkbool(features.fragment_stores_and_atomics);
    output.shaderTessellationAndGeometryPointSize = vkbool(features.shader_tessellation_and_geometry_point_size);
    output.shaderImageGatherExtended = vkbool(features.shader_image_gather_extended);
    output.shaderStorageImageExtendedFormats = vkbool(features.shader_storage_image_extended_formats);
    output.shaderStorageImageMultisample = vkbool(features.shader_storage_image_multisample);
    output.shaderStorageImageReadWithoutFormat = vkbool(features.shader_storage_image_read_without_format);
    output.shaderStorageImageWriteWithoutFormat = vkbool(features.shader_storage_image_write_without_format);
    output.shaderUniformBufferArrayDynamicIndexing = vkbool(features.shader_uniform_buffer_array_dynamic_indexing);
    output.shaderSampledImageArrayDynamicIndexing = vkbool(features.shader_sampled_image_array_dynamic_indexing);
    output.shaderStorageBufferArrayDynamicIndexing = vkbool(features.shader_storage_buffer_array_dynamic_indexing);
    output.shaderStorageImageArrayDynamicIndexing = vkbool(features.shader_storage_image_array_dynamic_indexing);
    output.shaderClipDistance = vkbool(features.shader_clip_distance);
    output.shaderCullDistance = vkbool(features.shader_cull_distance);
    output.shaderFloat64 = vkbool(features.shader_float64);
    output.shaderInt64 = vkbool(features.shader_int64);
    output.shaderInt16 = vkbool(features.shader_int16);
    output.shaderResourceResidency = vkbool(features.shader_resource_residency);
    output.shaderResourceMinLod = vkbool(features.shader_resource_min_lod);
    output.variableMultisampleRate = vkbool(features.variable_multisample_rate);
    output.inheritedQueries = vkbool(features.inherited_queries);

    return output;
}

std::uint32_t choose_generic_family(
    const std::vector<VkQueueFamilyProperties>& queue_families) // It's the one used for graphics
{
    for(std::size_t i{}; i < std::size(queue_families); ++i)
    {
        if((queue_families[i].queueFlags & (VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT)) ==
            (VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT))
        {
            return static_cast<std::uint32_t>(i);
        }
    }

    throw std::runtime_error{"Valid Vulkan implementation must offer a generic queue (graphics and compute)."};
}

std::uint32_t choose_present_family(application& app, VkPhysicalDevice phydev [[maybe_unused]],
    const std::vector<VkQueueFamilyProperties>& queue_families)
{
#if defined(TPH_PLATFORM_WIN32)

    for(std::size_t i{}; i < std::size(queue_families); ++i)
    {
        if(app->vkGetPhysicalDeviceWin32PresentationSupportKHR(phydev, static_cast<std::uint32_t>(i)) == VK_TRUE)
        {
            return static_cast<std::uint32_t>(i);
        }
    }

#elif defined(TPH_PLATFORM_XLIB)

    Display* display{XOpenDisplay(nullptr)};
    Visual* visual{XDefaultVisual(display, XDefaultScreen(display))};

    VisualID id{XVisualIDFromVisual(visual)};

    for(std::size_t i{}; i < std::size(queue_families); ++i)
    {
        if(app->vkGetPhysicalDeviceXlibPresentationSupportKHR(phydev, static_cast<std::uint32_t>(i), display, id) ==
            VK_TRUE)
        {
            XCloseDisplay(display);
            return static_cast<std::uint32_t>(i);
        }
    }

    XCloseDisplay(display);

#elif defined(TPH_PLATFORM_XCB)

    const auto screen_of_display = [](xcb_connection_t* connection, int screen) -> xcb_screen_t*
    {
        for(xcb_screen_iterator_t iter{xcb_setup_roots_iterator(xcb_get_setup(connection))}; iter.rem;
            --screen, xcb_screen_next(&iter))
        {
            if(!screen)
            {
                return iter.data;
            }
        }

        return nullptr;
    };

    int screen{};
    xcb_connection_t* connection{xcb_connect(nullptr, &screen)};
    xcb_screen_t* screen{screen_of_display(connection, screen)};

    xcb_visualid_t id{screen->root_visual};

    for(std::size_t i{}; i < std::size(queue_families); ++i)
    {
        if(app->vkGetPhysicalDeviceXcbPresentationSupportKHR(phydev, static_cast<std::uint32_t>(i), connection, id) ==
            VK_TRUE)
        {
            xcb_disconnect(connection);
            return static_cast<std::uint32_t>(i);
        }
    }

    xcb_disconnect(connection);

#elif defined(TPH_PLATFORM_WAYLAND)

    wl_display* display{wl_display_connect(nullptr)};

    for(std::size_t i{}; i < std::size(queue_families); ++i)
    {
        if(app->vkGetPhysicalDeviceWaylandPresentationSupportKHR(phydev, static_cast<std::uint32_t>(i), display) ==
            VK_TRUE)
        {
            wl_display_disconnect(connection);
            return static_cast<std::uint32_t>(i);
        }
    }

    wl_display_disconnect(connection);

#endif

    return choose_generic_family(queue_families);
}

std::uint32_t choose_transfer_family(const std::vector<VkQueueFamilyProperties>& queue_families)
{
    for(std::size_t i{}; i < std::size(queue_families); ++i)
    {
        const bool support_transfer = (queue_families[i].queueFlags & VK_QUEUE_TRANSFER_BIT) != 0;
        const bool support_other = (queue_families[i].queueFlags & (VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT)) != 0;

        if(support_transfer && !support_other)
        {
            return static_cast<std::uint32_t>(i);
        }
    }

    return choose_generic_family(queue_families);
}

std::uint32_t choose_compute_family(const std::vector<VkQueueFamilyProperties>& queue_families)
{
    for(std::size_t i{}; i < std::size(queue_families); ++i)
    {
        const bool support_compute = (queue_families[i].queueFlags & VK_QUEUE_COMPUTE_BIT) != 0;
        const bool support_other = (queue_families[i].queueFlags & (VK_QUEUE_GRAPHICS_BIT)) != 0;

        if(support_compute && !support_other)
        {
            return static_cast<std::uint32_t>(i);
        }
    }

    return choose_generic_family(queue_families);
}

device::queue_families_t choose_queue_families(application& app, VkPhysicalDevice phydev, device_options options,
    std::span<const device_extension> extensions, device::transfer_granularity& granularity)
{
    std::uint32_t count{};
    app->vkGetPhysicalDeviceQueueFamilyProperties(phydev, &count, nullptr);

    std::vector<VkQueueFamilyProperties> queue_family_properties{};
    queue_family_properties.resize(count);
    app->vkGetPhysicalDeviceQueueFamilyProperties(phydev, &count, std::data(queue_family_properties));

    device::queue_families_t output{};
    output[static_cast<std::size_t>(queue::generic)] = choose_generic_family(queue_family_properties);

    const bool need_present = std::find(extensions.begin(), extensions.end(), device_extension::swapchain) != extensions.end();
    if(need_present)
    {
        output[static_cast<std::size_t>(queue::present)] = choose_present_family(app, phydev, queue_family_properties);
    }

    if(static_cast<bool>(options & device_options::standalone_transfer_queue))
    {
        output[static_cast<std::size_t>(queue::transfer)] = choose_transfer_family(queue_family_properties);

        const VkExtent3D native_granularity{
            queue_family_properties[output[static_cast<std::size_t>(queue::transfer)]].minImageTransferGranularity};
        granularity.width = native_granularity.width;
        granularity.height = native_granularity.height;
        granularity.depth = native_granularity.depth;
    }
    else
    {
        output[static_cast<std::size_t>(queue::transfer)] = output[static_cast<std::size_t>(queue::generic)];
    }

    if(static_cast<bool>(options & device_options::standalone_compute_queue))
    {
        output[static_cast<std::size_t>(queue::compute)] = choose_compute_family(queue_family_properties);
    }
    else
    {
        output[static_cast<std::size_t>(queue::compute)] = output[static_cast<std::size_t>(queue::generic)];
    }

    return output;
}

std::vector<VkDeviceQueueCreateInfo> make_queue_create_info(
    const device::queue_families_t& families, device_options options)
{
    std::vector<std::uint32_t> unique_families{};
    unique_families.emplace_back(families[static_cast<std::size_t>(queue::generic)]);
    unique_families.emplace_back(families[static_cast<std::size_t>(queue::present)]);

    if(static_cast<bool>(options & device_options::standalone_transfer_queue))
    {
        unique_families.emplace_back(families[static_cast<std::size_t>(queue::transfer)]);
    }

    if(static_cast<bool>(options & device_options::standalone_compute_queue))
    {
        unique_families.emplace_back(families[static_cast<std::size_t>(queue::compute)]);
    }

    std::sort(std::begin(unique_families), std::end(unique_families));
    unique_families.erase(
        std::unique(std::begin(unique_families), std::end(unique_families)), std::end(unique_families));

    std::vector<VkDeviceQueueCreateInfo> queues{};
    queues.reserve(std::size(unique_families));

    for(auto family : unique_families)
    {
        VkDeviceQueueCreateInfo create_info{};
        create_info.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        create_info.queueFamilyIndex = family;
        create_info.queueCount = 1;

        queues.emplace_back(create_info);
    }

    return queues;
}

vulkan::memory_allocator::heap_sizes compute_heap_sizes(
    const physical_device& physical_device, device_options options)
{
    vulkan::memory_allocator::heap_sizes output{};

    if(physical_device.memory_properties().device_shared > physical_device.memory_properties().device_local)
    {
        // If we have more device shared memory than "pure" device local memory, it means that the device is probably
        // the host. In that case device shared memory will be a part of the system memory, so we reduce the heap size
        // to prevent overallocation.
        output.device_shared = upper_power_of_two(physical_device.memory_properties().device_shared / 128);
    }
    else
    {
        // Otherwise, it is probably a small part of the device memory that is accessible from the host, so we use a
        // bigger heap size.
        output.device_shared = upper_power_of_two(physical_device.memory_properties().device_shared / 16);
    }

    output.device_local = upper_power_of_two(physical_device.memory_properties().device_local / 64);
    output.host_shared = upper_power_of_two(physical_device.memory_properties().host_shared / 256);

    if(static_cast<bool>(options & device_options::tiny_memory_heaps))
    {
        output.device_shared /= 4;
        output.device_local /= 4;
        output.host_shared /= 4;
    }
    else if(static_cast<bool>(options & device_options::small_memory_heaps))
    {
        output.device_shared /= 2;
        output.device_local /= 2;
        output.host_shared /= 2;
    }
    else if(static_cast<bool>(options & device_options::large_memory_heaps))
    {
        output.device_shared *= 2;
        output.device_local *= 2;
        output.host_shared *= 2;
    }
    else if(static_cast<bool>(options & device_options::giant_memory_heaps))
    {
        output.device_shared *= 4;
        output.device_local *= 4;
        output.host_shared *= 4;
    }

    return output;
}

device::transfer_granularity compute_transfer_granularity(
    const vulkan::instance_context& context, VkPhysicalDevice phydev, std::uint32_t family)
{
    std::uint32_t count{};
    context->vkGetPhysicalDeviceQueueFamilyProperties(phydev, &count, nullptr);

    std::vector<VkQueueFamilyProperties> queue_family_properties{};
    queue_family_properties.resize(count);
    context->vkGetPhysicalDeviceQueueFamilyProperties(phydev, &count, std::data(queue_family_properties));

    const VkExtent3D native_granularity{queue_family_properties[family].minImageTransferGranularity};

    device::transfer_granularity output{};
    output.width = native_granularity.width;
    output.height = native_granularity.height;
    output.depth = native_granularity.depth;

    return output;
}

}

device::device(application& app, const physical_device& phydev, std::span<const device_layer> layers,
    std::span<const device_extension> extensions, const physical_device_features& enabled_features,
    device_options options)
    :m_layers{layers.begin(), layers.end()}
    ,m_extensions{extensions.begin(), extensions.end()}
{
    m_physical_device = underlying_cast<VkPhysicalDevice>(phydev);

    const auto layer_names = filter_layers(app, m_physical_device, m_layers);
    const auto extension_names = filter_extensions(app, m_physical_device, layer_names, m_extensions);

    m_queue_families = choose_queue_families(app, m_physical_device, options, m_extensions, m_transfer_queue_granularity);
    std::vector<VkDeviceQueueCreateInfo> queues{make_queue_create_info(m_queue_families, options)};
    const float priority{1.0f};
    for(auto& queue : queues)
    {
        queue.pQueuePriorities = &priority;
    }

    const VkPhysicalDeviceFeatures features = parse_enabled_features(enabled_features);

    VkPhysicalDeviceVulkan12Features supported_1_2{};
    supported_1_2.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES;
    VkPhysicalDeviceVulkan13Features supported_1_3{};
    supported_1_3.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;
    supported_1_3.pNext = &supported_1_2;
    VkPhysicalDeviceFeatures2 supported_features{};
    supported_features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
    supported_features.pNext = &supported_1_3;
    app->vkGetPhysicalDeviceFeatures2(m_physical_device, &supported_features);

    const auto enable = [](bool requested, VkBool32 supported)
    {
        return static_cast<VkBool32>(requested && supported == VK_TRUE);
    };

    VkPhysicalDeviceVulkan12Features features_1_2{};
    features_1_2.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES;
    features_1_2.timelineSemaphore =
        enable(enabled_features.vulkan_1_2.timeline_semaphore, supported_1_2.timelineSemaphore);
    features_1_2.bufferDeviceAddress =
        enable(enabled_features.vulkan_1_2.buffer_device_address, supported_1_2.bufferDeviceAddress);
    features_1_2.drawIndirectCount =
        enable(enabled_features.vulkan_1_2.draw_indirect_count, supported_1_2.drawIndirectCount);
    features_1_2.descriptorIndexing =
        enable(enabled_features.vulkan_1_2.descriptor_indexing, supported_1_2.descriptorIndexing);
    features_1_2.shaderUniformBufferArrayNonUniformIndexing = enable(
        enabled_features.vulkan_1_2.shader_uniform_buffer_array_non_uniform_indexing,
        supported_1_2.shaderUniformBufferArrayNonUniformIndexing);
    features_1_2.shaderSampledImageArrayNonUniformIndexing = enable(
        enabled_features.vulkan_1_2.shader_sampled_image_array_non_uniform_indexing,
        supported_1_2.shaderSampledImageArrayNonUniformIndexing);
    features_1_2.shaderStorageBufferArrayNonUniformIndexing = enable(
        enabled_features.vulkan_1_2.shader_storage_buffer_array_non_uniform_indexing,
        supported_1_2.shaderStorageBufferArrayNonUniformIndexing);
    features_1_2.shaderStorageImageArrayNonUniformIndexing = enable(
        enabled_features.vulkan_1_2.shader_storage_image_array_non_uniform_indexing,
        supported_1_2.shaderStorageImageArrayNonUniformIndexing);
    features_1_2.runtimeDescriptorArray =
        enable(enabled_features.vulkan_1_2.runtime_descriptor_array, supported_1_2.runtimeDescriptorArray);
    features_1_2.descriptorBindingSampledImageUpdateAfterBind = enable(
        enabled_features.vulkan_1_2.descriptor_binding_sampled_image_update_after_bind,
        supported_1_2.descriptorBindingSampledImageUpdateAfterBind);
    features_1_2.descriptorBindingStorageImageUpdateAfterBind = enable(
        enabled_features.vulkan_1_2.descriptor_binding_storage_image_update_after_bind,
        supported_1_2.descriptorBindingStorageImageUpdateAfterBind);
    features_1_2.descriptorBindingStorageBufferUpdateAfterBind = enable(
        enabled_features.vulkan_1_2.descriptor_binding_storage_buffer_update_after_bind,
        supported_1_2.descriptorBindingStorageBufferUpdateAfterBind);
    features_1_2.descriptorBindingUniformBufferUpdateAfterBind = enable(
        enabled_features.vulkan_1_2.descriptor_binding_uniform_buffer_update_after_bind,
        supported_1_2.descriptorBindingUniformBufferUpdateAfterBind);
    features_1_2.descriptorBindingPartiallyBound = enable(
        enabled_features.vulkan_1_2.descriptor_binding_partially_bound, supported_1_2.descriptorBindingPartiallyBound);
    features_1_2.descriptorBindingVariableDescriptorCount = enable(
        enabled_features.vulkan_1_2.descriptor_binding_variable_descriptor_count,
        supported_1_2.descriptorBindingVariableDescriptorCount);
    features_1_2.hostQueryReset = enable(enabled_features.vulkan_1_2.host_query_reset, supported_1_2.hostQueryReset);
    features_1_2.scalarBlockLayout =
        enable(enabled_features.vulkan_1_2.scalar_block_layout, supported_1_2.scalarBlockLayout);

    VkPhysicalDeviceVulkan13Features features_1_3{};
    features_1_3.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;
    features_1_3.pNext = &features_1_2;
    features_1_3.dynamicRendering =
        enable(enabled_features.vulkan_1_3.dynamic_rendering, supported_1_3.dynamicRendering);
    features_1_3.synchronization2 =
        enable(enabled_features.vulkan_1_3.synchronization2, supported_1_3.synchronization2);
    features_1_3.maintenance4 = enable(enabled_features.vulkan_1_3.maintenance4, supported_1_3.maintenance4);

    m_device = vulkan::device{app.context(), m_physical_device, layer_names, extension_names, queues, features,
        &features_1_3};
    for(std::uint32_t i{}; i < std::size(m_queue_families); ++i)
    {
        m_device->vkGetDeviceQueue(m_device, m_queue_families[i], 0, &m_queues[i]);
    }

    m_allocator = std::make_unique<vulkan::memory_allocator>(
        app.context(), m_device.context(), m_physical_device, compute_heap_sizes(phydev, options));
}

device::device(application& app, const physical_device& phydev, vulkan::device dev,
    std::span<const device_layer> layers, std::span<const device_extension> extensions,
    const queue_families_t& queue_families, const queues_t& queues, const vulkan::memory_allocator::heap_sizes& sizes)
: m_physical_device{underlying_cast<VkPhysicalDevice>(phydev)}
, m_device{std::move(dev)}
, m_layers{layers.begin(), layers.end()}
, m_extensions{extensions.begin(), extensions.end()}
, m_queue_families{queue_families}
, m_queues{queues}
, m_transfer_queue_granularity{compute_transfer_granularity(
      app.context(), m_physical_device, queue_family(queue::transfer))}
, m_allocator{std::make_unique<vulkan::memory_allocator>(app.context(), m_device.context(), m_physical_device, sizes)}
{
}

void device::wait()
{
    vulkan::check(m_device->vkDeviceWaitIdle(m_device));
}

void set_object_name(device& dev, const std::string& name)
{
    if(!dev->vkSetDebugUtilsObjectNameEXT)
    {
        return;
    }

    VkDebugUtilsObjectNameInfoEXT info{};
    info.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT;
    info.objectType = VK_OBJECT_TYPE_DEVICE;
    info.objectHandle = reinterpret_cast<std::uint64_t>(underlying_cast<VkDevice>(dev));
    info.pObjectName = std::data(name);

    vulkan::check(dev->vkSetDebugUtilsObjectNameEXT(underlying_cast<VkDevice>(dev), &info));
}

void begin_queue_label(
    device& dev, queue q, const std::string& name, float red, float green, float blue, float alpha) noexcept
{
    if(!dev->vkQueueBeginDebugUtilsLabelEXT)
    {
        return;
    }

    VkDebugUtilsLabelEXT label{};
    label.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT;
    label.pLabelName = std::data(name);
    label.color[0] = red;
    label.color[1] = green;
    label.color[2] = blue;
    label.color[3] = alpha;

    dev->vkQueueBeginDebugUtilsLabelEXT(underlying_cast<VkQueue>(dev, q), &label);
}

void end_queue_label(device& dev, queue q) noexcept
{
    if(!dev->vkQueueEndDebugUtilsLabelEXT)
    {
        return;
    }

    dev->vkQueueEndDebugUtilsLabelEXT(underlying_cast<VkQueue>(dev, q));
}

void insert_queue_label(
    device& dev, queue q, const std::string& name, float red, float green, float blue, float alpha) noexcept
{
    if(!dev->vkQueueInsertDebugUtilsLabelEXT)
    {
        return;
    }

    VkDebugUtilsLabelEXT label{};
    label.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT;
    label.pLabelName = std::data(name);
    label.color[0] = red;
    label.color[1] = green;
    label.color[2] = blue;
    label.color[3] = alpha;

    dev->vkQueueInsertDebugUtilsLabelEXT(underlying_cast<VkQueue>(dev, q), &label);
}

}
