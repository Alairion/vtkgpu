// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause

#include "vtkVulkanInstance.h"

#include <vtkVulkanInstancePrivate.h>

vtkParametrizedNewMacro(vtkVulkanInstance, const std::string&)

vtkVulkanInstance::vtkVulkanInstance(const std::string& application_name)
{
    const std::array layers = {tph::application_layer::validation};
    const std::array extensions = {tph::application_extension::surface};
    this->Impl = std::make_unique<vtkVulkanInstancePrivate>(application_name, tph::version{0, 1, 0}, tph::version{1, 1, 0}, layers, extensions);
}

vtkVulkanInstance::~vtkVulkanInstance() = default;

bool vtkVulkanInstance::CheckVulkanLoaderAvailability() noexcept
{
    return vtkVulkanInstancePrivate::CheckVulkanLoaderAvailability();
}

void vtkVulkanInstance::PrintSelf(std::ostream& os, vtkIndent indent)
{
    os << indent << "vtkVulkanInstance" << std::endl;
}
