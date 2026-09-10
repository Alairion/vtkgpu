// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#include "vtkVulkanInstancePrivate.h"

#include <tephra/tphvk/vulkan_functions.hpp>

vtkVulkanInstancePrivate::vtkVulkanInstancePrivate(
    const std::string &name, tph::version app_version, tph::version api_version,
    std::span<const tph::application_layer> layers,
    std::span<const tph::application_extension> extensions)
    : Application{name, app_version, api_version, layers, extensions} {}

vtkVulkanInstancePrivate::~vtkVulkanInstancePrivate() = default;

bool vtkVulkanInstancePrivate::CheckVulkanLoaderAvailability() noexcept
{
    try
    {
        // this will try to load the native library and grab the external and global level functions.
        tph::vulkan::functions::loader loader{};
        return true;
    }
    catch(const std::exception&)
    {
        return false;
    }
}
