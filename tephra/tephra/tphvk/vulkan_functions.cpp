//MIT License
//
//Copyright (c) 2021 Alexy Pellegrini
//
//Permission is hereby granted, free of charge, to any person obtaining a copy
//of this software and associated documentation files (the "Software"), to deal
//in the Software without restriction, including without limitation the rights
//to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
//copies of the Software, and to permit persons to whom the Software is
//furnished to do so, subject to the following conditions:
//
//The above copyright notice and this permission notice shall be included in all
//copies or substantial portions of the Software.
//
//THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
//IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
//FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
//AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
//LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
//OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
//SOFTWARE.

#include "vulkan_functions.hpp"

#include "nes/shared_library.hpp"

namespace tph::vulkan::functions
{

namespace
{

#ifdef _WIN32
static constexpr const char vulkan_path[] = "vulkan-1.dll";
#elif defined(__APPLE__)
static constexpr const char* vulkan_path[] = "libvulkan.dylib";
#else
static constexpr const char* vulkan_path[] = "libvulkan.so";
#endif

void load_external_level_functions(nes::shared_library& vulkan_library, external_level_functions& external_functions)
{
#define TEPHRA_EXTERNAL_LEVEL_FUNCTION(function) \
    external_functions.function = vulkan_library.load<PFN_##function>(#function);
#include "vulkan_functions_list"
}

void load_global_level_functions(
    const external_level_functions& external_functions, global_level_functions& global_functions)
{
#define TEPHRA_GLOBAL_LEVEL_FUNCTION(function) \
    global_functions.function =                \
        reinterpret_cast<PFN_##function>(external_functions.vkGetInstanceProcAddr(nullptr, #function));
#include "vulkan_functions_list"
}

}

struct loader::impl
{
    nes::shared_library vulkan_library{vulkan_path};
};

loader::loader(): m_impl{std::make_unique<impl>()}
{
    load_external_level_functions(m_impl->vulkan_library, m_external_level_functions);
    load_global_level_functions(m_external_level_functions, m_global_level_functions);
}

loader::~loader() = default;
loader::loader(loader&&) = default;
loader& loader::operator=(loader&&) = default;

void load_instance_level_functions(VkInstance instance, const external_level_functions& external_functions,
    instance_level_functions& instance_functions) noexcept
{
#define TEPHRA_INSTANCE_LEVEL_FUNCTION(function) \
    instance_functions.function =                \
        reinterpret_cast<PFN_##function>(external_functions.vkGetInstanceProcAddr(instance, #function));
#include "vulkan_functions_list"
}

void load_device_level_functions(VkDevice device, const instance_level_functions& instance_functions,
    device_level_functions& device_functions) noexcept
{
#define TEPHRA_DEVICE_LEVEL_FUNCTION(function) \
    device_functions.function =                \
        reinterpret_cast<PFN_##function>(instance_functions.vkGetDeviceProcAddr(device, #function));
#include "vulkan_functions_list"
}

}
