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

#ifndef TEPHRA_DESCRIPTOR_HPP_INCLUDED
#define TEPHRA_DESCRIPTOR_HPP_INCLUDED

#include <tephra_export.hpp>

#include <optional>
#include <variant>

#include "tphvk/vulkan.hpp"
#include "enumerations.hpp"

namespace tph
{

class device;
class buffer;
class image;
class image_view;
class sampler;

enum class descriptor_binding_flags : std::uint32_t
{
    none = 0,
    update_after_bind = VK_DESCRIPTOR_BINDING_UPDATE_AFTER_BIND_BIT,
    update_unused_while_pending = VK_DESCRIPTOR_BINDING_UPDATE_UNUSED_WHILE_PENDING_BIT,
    partially_bound = VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT,
    variable_descriptor_count = VK_DESCRIPTOR_BINDING_VARIABLE_DESCRIPTOR_COUNT_BIT,
};

enum class descriptor_set_layout_create_flags : std::uint32_t
{
    none = 0,
    update_after_bind_pool = VK_DESCRIPTOR_SET_LAYOUT_CREATE_UPDATE_AFTER_BIND_POOL_BIT,
    push_descriptor = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR,
};

enum class descriptor_pool_create_flags : std::uint32_t
{
    none = 0,
    free_descriptor_set = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT,
    update_after_bind = VK_DESCRIPTOR_POOL_CREATE_UPDATE_AFTER_BIND_BIT,
};

struct descriptor_set_layout_binding
{
    shader_stage stages{};
    std::uint32_t binding{};
    descriptor_type type{};
    std::uint32_t count{1};
    descriptor_binding_flags flags{descriptor_binding_flags::none};
};

class TEPHRA_API descriptor_set_layout
{
    template<typename VulkanObject, typename... Args> friend VulkanObject underlying_cast(const Args&...) noexcept;

public:
    constexpr descriptor_set_layout() = default;
    explicit descriptor_set_layout(device& dev, std::span<const descriptor_set_layout_binding> bindings,
        descriptor_set_layout_create_flags flags = descriptor_set_layout_create_flags::none);

    explicit descriptor_set_layout(vulkan::descriptor_set_layout layout) noexcept: m_layout{std::move(layout)}
    {
    }

    ~descriptor_set_layout() = default;
    descriptor_set_layout(const descriptor_set_layout&) = delete;
    descriptor_set_layout& operator=(const descriptor_set_layout&) = delete;
    descriptor_set_layout(descriptor_set_layout&&) noexcept = default;
    descriptor_set_layout& operator=(descriptor_set_layout&&) noexcept = default;

private:
    vulkan::descriptor_set_layout m_layout{};
};

TEPHRA_API void set_object_name(device& dev, const descriptor_set_layout& object, const std::string& name);

template<> inline VkDevice underlying_cast(const descriptor_set_layout& layout) noexcept
{
    return layout.m_layout.device();
}

template<> inline VkDescriptorSetLayout underlying_cast(const descriptor_set_layout& layout) noexcept
{
    return layout.m_layout;
}

struct descriptor_pool_size
{
    descriptor_type type{};
    std::uint32_t count{1};
};

class TEPHRA_API descriptor_pool
{
    template<typename VulkanObject, typename... Args> friend VulkanObject underlying_cast(const Args&...) noexcept;

public:
    constexpr descriptor_pool() = default;
    explicit descriptor_pool(device& dev, std::span<const descriptor_pool_size> sizes,
        std::optional<std::uint32_t> max_sets = std::nullopt,
        descriptor_pool_create_flags flags = descriptor_pool_create_flags::none);

    explicit descriptor_pool(vulkan::descriptor_pool descriptor_pool) noexcept
    : m_descriptor_pool{std::move(descriptor_pool)}
    {
    }

    ~descriptor_pool() = default;
    descriptor_pool(const descriptor_pool&) = delete;
    descriptor_pool& operator=(const descriptor_pool&) = delete;
    descriptor_pool(descriptor_pool&&) noexcept = default;
    descriptor_pool& operator=(descriptor_pool&&) noexcept = default;

    vulkan::device_context context() const noexcept
    {
        return m_descriptor_pool.context();
    }

private:
    vulkan::descriptor_pool m_descriptor_pool{};
};

TEPHRA_API void set_object_name(device& dev, const descriptor_pool& object, const std::string& name);

template<> inline VkDevice underlying_cast(const descriptor_pool& desc_pool) noexcept
{
    return desc_pool.m_descriptor_pool.device();
}

template<> inline VkDescriptorPool underlying_cast(const descriptor_pool& desc_pool) noexcept
{
    return desc_pool.m_descriptor_pool;
}

class TEPHRA_API descriptor_set
{
    template<typename VulkanObject, typename... Args> friend VulkanObject underlying_cast(const Args&...) noexcept;

public:
    constexpr descriptor_set() = default;
    explicit descriptor_set(device& dev, descriptor_pool& pool, descriptor_set_layout& layout,
        std::uint32_t variable_descriptor_count = 0);

    explicit descriptor_set(vulkan::descriptor_set desc_set) noexcept: m_descriptor_set{std::move(desc_set)}
    {
    }

    ~descriptor_set() = default;
    descriptor_set(const descriptor_set&) = delete;
    descriptor_set& operator=(const descriptor_set&) = delete;
    descriptor_set(descriptor_set&&) noexcept = default;
    descriptor_set& operator=(descriptor_set&&) noexcept = default;

    vulkan::device_context context() const noexcept
    {
        return m_descriptor_set.context();
    }

private:
    vulkan::descriptor_set m_descriptor_set{};
};

TEPHRA_API void set_object_name(device& dev, const descriptor_set& object, const std::string& name);

template<> inline VkDevice underlying_cast(const descriptor_set& desc_set) noexcept
{
    return desc_set.m_descriptor_set.device();
}

template<> inline VkDescriptorSet underlying_cast(const descriptor_set& desc_set) noexcept
{
    return desc_set.m_descriptor_set;
}

struct descriptor_image_info
{
    tph::sampler* sampler{};
    tph::image_view* image_view{};
    tph::image_layout layout{};
};

struct descriptor_buffer_info
{
    std::reference_wrapper<tph::buffer> buffer;
    std::uint64_t offset{};
    std::uint64_t size{};
};

using descriptor_info = std::variant<std::monostate, descriptor_image_info, descriptor_buffer_info>;

struct descriptor_write
{
    std::reference_wrapper<tph::descriptor_set> descriptor_set;
    std::uint32_t binding{};
    std::uint32_t array_index{};
    descriptor_type type{};
    descriptor_info info{};
};

struct descriptor_push
{
    std::uint32_t binding{};
    std::uint32_t array_index{};
    descriptor_type type{};
    descriptor_info info{};
};

struct descriptor_copy
{
    std::reference_wrapper<tph::descriptor_set> source_set;
    std::uint32_t source_binding{};
    std::uint32_t source_array_index{};
    std::reference_wrapper<tph::descriptor_set> dest_set;
    std::uint32_t dest_binding{};
    std::uint32_t dest_array_index{};
    std::uint32_t count{1};
};

TEPHRA_API void write_descriptors(device& dev, std::span<const descriptor_write> writes);
TEPHRA_API void copy_descriptors(device& dev, std::span<const descriptor_copy> copies);
TEPHRA_API void update_descriptors(
    device& dev, std::span<const descriptor_write> writes, std::span<const descriptor_copy> copies);

}

template<> struct tph::enable_enum_operations<tph::descriptor_binding_flags> {static constexpr bool value{true};};
template<> struct tph::enable_enum_operations<tph::descriptor_set_layout_create_flags> {static constexpr bool value{true};};
template<> struct tph::enable_enum_operations<tph::descriptor_pool_create_flags> {static constexpr bool value{true};};

#endif
