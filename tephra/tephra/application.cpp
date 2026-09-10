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

#include "application.hpp"

#include <algorithm>
#include <iostream>

#include "tphvk/vulkan_functions.hpp"

namespace tph
{

tph::version enumerate_instance_version(const vulkan::functions::loader& loader)
{
    std::uint32_t native_version{};
    vulkan::check(loader.global_functions().vkEnumerateInstanceVersion(&native_version));
    return tph::version{static_cast<std::uint16_t>(VK_VERSION_MAJOR(native_version)),
        static_cast<std::uint16_t>(VK_VERSION_MINOR(native_version)), VK_VERSION_PATCH(native_version)};
}

namespace
{

std::vector<VkLayerProperties> available_layers(const vulkan::functions::loader& loader)
{
    std::vector<VkLayerProperties> layers{};

    std::uint32_t count{};
    loader.global_functions().vkEnumerateInstanceLayerProperties(&count, nullptr);
    layers.resize(count);
    loader.global_functions().vkEnumerateInstanceLayerProperties(&count, std::data(layers));

    return layers;
}

std::string_view layer_name(application_layer layer)
{
    switch(layer)
    {
    case application_layer::validation:
        return "VK_LAYER_KHRONOS_validation";
    default:
        throw std::runtime_error{"Unknown value given to layer_name"};
    }
}

std::vector<const char*> filter_layers(const vulkan::functions::loader& loader, std::vector<application_layer>& asked)
{
    const std::vector<VkLayerProperties> available{available_layers(loader)};

    std::vector<const char*> output{};
    output.reserve(available.size());

    std::erase_if(asked, [&output, available](application_layer layer)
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

std::vector<VkExtensionProperties> available_extensions(const vulkan::functions::loader& loader, const std::vector<const char*>& layers)
{
    std::vector<VkExtensionProperties> extensions{};

    std::uint32_t count{};
    loader.global_functions().vkEnumerateInstanceExtensionProperties(nullptr, &count, nullptr);
    extensions.resize(count);
    loader.global_functions().vkEnumerateInstanceExtensionProperties(nullptr, &count, std::data(extensions));

    for(const char* layer : layers)
    {
        std::vector<VkExtensionProperties> layer_extensions{};

        loader.global_functions().vkEnumerateInstanceExtensionProperties(layer, &count, nullptr);
        layer_extensions.resize(count);
        loader.global_functions().vkEnumerateInstanceExtensionProperties(layer, &count, std::data(layer_extensions));

        extensions.insert(std::cend(extensions), std::cbegin(layer_extensions), std::cend(layer_extensions));
    }

    return extensions;
}

std::string_view extension_name(application_extension extension)
{
    switch(extension)
    {
    case application_extension::surface:
        return "VK_KHR_surface";
    case application_extension::debug_utils:
        return "VK_EXT_debug_utils";
    default:
        throw std::runtime_error{"Unknown extension given to extension_name"};
    }
}

// A single logical extension might map to multiple ones.
// e.g surface which has a commmon extension VK_KHR_surface,
// and then additional platform specific extensions for surface creation.
void add_additionnal_extensions(std::vector<const char*>& output, application_extension extension)
{
    switch(extension)
    {
    case application_extension::surface:
#ifdef TPH_PLATFORM_ANDROID
        output.emplace_back("VK_KHR_android_surface");
#endif
#ifdef TPH_PLATFORM_IOS
        output.emplace_back("VK_MVK_ios_surface");
#endif
#ifdef TPH_PLATFORM_WIN32
        output.emplace_back("VK_KHR_win32_surface");
#endif
#ifdef TPH_PLATFORM_MACOS
        output.emplace_back("VK_MVK_macos_surface");
#endif
#ifdef TPH_PLATFORM_XLIB
        output.emplace_back("VK_KHR_xlib_surface");
#endif
#ifdef TPH_PLATFORM_XCB
        output.emplace_back("VK_KHR_xcb_surface");
#endif
#ifdef TPH_PLATFORM_WAYLAND
        output.emplace_back("VK_KHR_wayland_surface");
#endif
        break;
    default:
        break;
    }
}

std::vector<const char*> filter_extensions(const vulkan::functions::loader& loader,
    const std::vector<const char*>& layers, std::vector<application_extension>& asked)
{
    const std::vector<VkExtensionProperties> available{available_extensions(loader, layers)};

    std::vector<const char*> output{};
    output.reserve(available.size());

    std::erase_if(asked, [&output, available](application_extension extension)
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
            add_additionnal_extensions(output, extension);
            return false;
        }

        return true;
    });

    return output;
}

std::vector<physical_device> make_physical_devices(const vulkan::instance_context& context, tph::version version)
{
    std::vector<VkPhysicalDevice> native_devices{};

    std::uint32_t count{};
    context->vkEnumeratePhysicalDevices(context.instance, &count, nullptr);
    native_devices.resize(count);
    context->vkEnumeratePhysicalDevices(context.instance, &count, std::data(native_devices));

    std::vector<physical_device> devices{};
    devices.reserve(count);

    for(auto&& native_device : native_devices)
    {
        devices.emplace_back(vulkan::make_physical_device(context, native_device, version));
    }

    return devices;
}

}

application::application() = default;

application::application(const std::string& name, version app_version, version api_version, std::span<const application_layer> layers, std::span<const application_extension> extensions)
: m_loader{std::make_unique<vulkan::functions::loader>()}
, m_version{enumerate_instance_version(*m_loader)}
, m_layers{layers.begin(), layers.end()}
, m_extensions{extensions.begin(), extensions.end()}
{
    if(api_version > m_version)
    {
        throw std::runtime_error{"Requested Vulkan API version is higher than available loader version!"};
    }

    const auto layer_names = filter_layers(*m_loader, m_layers);
    const auto extension_names = filter_extensions(*m_loader, layer_names, m_extensions);

    m_instance = vulkan::instance{*m_loader, name, app_version, api_version, layer_names, extension_names};
    m_physical_devices = make_physical_devices(m_instance.context(), m_version);
}

application::application(vulkan::functions::loader&& loader, vulkan::instance&& inst, tph::version api_version,
    std::span<const application_layer> layers, std::span<const application_extension> extensions)
: m_loader{std::make_unique<vulkan::functions::loader>(std::move(loader))}
, m_instance{std::move(inst)}
, m_version{api_version}
, m_layers{layers.begin(), layers.end()}
, m_extensions{extensions.begin(), extensions.end()}
{
    m_physical_devices = make_physical_devices(m_instance.context(), m_version);
}

application::~application() = default;
application::application(application&& other) noexcept = default;
application& application::operator=(application&& other) noexcept = default;

const physical_device& application::select_physical_device(
    const filter_type& required, const comparator_type& comparator) const
{
    std::vector<std::reference_wrapper<const physical_device>> suitable_devices{};

    for(const auto& device : m_physical_devices)
    {
        if(required(device))
        {
            suitable_devices.emplace_back(device);
        }
    }

    if(std::empty(suitable_devices))
    {
        throw std::runtime_error{"Can not find any suitable device."};
    }

    if(comparator)
    {
        std::sort(std::begin(suitable_devices), std::end(suitable_devices), comparator);
    }

    return suitable_devices[0];
}

const physical_device& application::default_physical_device() const
{
    const auto requirements = [](const physical_device&) -> bool
    {
        return true;
    };

    return select_physical_device(requirements, default_physical_device_comparator);
}

}
