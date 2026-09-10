// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#ifndef vtkVulkanInstancePrivate_h
#define vtkVulkanInstancePrivate_h

#include "vtkVulkanContextPrivateModule.h" // For export macro

#include <tephra/application.hpp>

VTK_ABI_NAMESPACE_BEGIN

/**
 * @class   vtkVulkanInstancePrivate
 * 
 * PIMPL of vtkVulkanInstance, see vtkVulkanInstance doc for more information.
 */
class VTKVULKANCONTEXTPRIVATE_EXPORT vtkVulkanInstancePrivate
{
public:
    vtkVulkanInstancePrivate(
        const std::string& name, tph::version app_version,
        tph::version api_version, std::span<const tph::application_layer> layers,
        std::span<const tph::application_extension> extensions);

    ~vtkVulkanInstancePrivate();
    vtkVulkanInstancePrivate(const vtkVulkanInstancePrivate&) = delete;
    vtkVulkanInstancePrivate& operator=(const vtkVulkanInstancePrivate&) = delete;
    vtkVulkanInstancePrivate(vtkVulkanInstancePrivate&&) noexcept = delete;
    vtkVulkanInstancePrivate& operator=(vtkVulkanInstancePrivate&&) noexcept = delete;

    static bool CheckVulkanLoaderAvailability() noexcept;

private:
    tph::application Application;
};

VTK_ABI_NAMESPACE_END

#endif
