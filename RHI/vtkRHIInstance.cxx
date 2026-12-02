// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#include "vtkRHIInstance.h"

#include "vtkRHIPhysicalDevice.h"
#include "vtkRHIDevice.h"

#include <vtkLogger.h>

#ifdef VTK_GPU_ENABLE_VULKAN
#include "Vulkan/vtkVulkanInstance.h"
#endif

namespace
{
const char* ToString(vtkRHIBackend backend) noexcept
{
  switch (backend)
  {
    case vtkRHIBackend::Auto:
      return "Auto";
    case vtkRHIBackend::Vulkan:
      return "Vulkan";
    default:
      return "Unknown";
  }
}

}

vtkRHIInstance* vtkRHIInstance::New(
  vtkRHIBackend backend, bool enable_debug)
{
  if (backend == vtkRHIBackend::Auto)
  {
    const auto candidates = GetAvailableBackends();
    if (candidates.empty())
    {
      vtkLog(ERROR,
        "vtkRHIInstance has no available backend to instantiate. Make sure VTK::RHI has been built "
        "with at least one backend.");
      return nullptr;
    }
    backend = candidates[0];
  }

  try
  {
    auto output = vtkSmartPointer<vtkRHIInstance>::Take(new vtkRHIInstance{});
    output->InitializeObjectBase();
    output->Backend = backend;

    switch(backend)
    {
#ifdef VTK_GPU_ENABLE_VULKAN
    case vtkRHIBackend::Vulkan:
        output->Impl = std::make_unique<vtkVulkanInstance>(enable_debug);
        break;
#endif
    default:
        vtkLog(ERROR,
            "vtkRHIInstance has no available backend to instantiate."
            "Make sure VTK::RHI has been built with at least one backend.");
        return nullptr;
    }

    const auto device_count = output->Impl->GetNumberOfPhysicalDevice();
    output->PhysicalDevices.reserve(device_count);
    for (std::size_t i{}; i < device_count; ++i)
    {
      output->PhysicalDevices.emplace_back(
        vtkSmartPointer<vtkRHIPhysicalDevice>::New(output->Impl->CreatePhysicalDevice(i)));
    }

    // this function must return an object with a ref-count set to 1.
    // The smart pointer will eat the initial ref.
    output->Register(nullptr);
    return output.Get();
  }
  catch (const std::exception& e)
  {
    vtkLogF(ERROR, "vtkRHIInstance failed to instantiate requested backend \"%s\".\n Error:%s\n.",
      ToString(backend), e.what());
    return nullptr;
  }
}

std::vector<vtkRHIBackend> vtkRHIInstance::GetEnabledBackends()
{
    std::vector<vtkRHIBackend> output;
#ifdef VTK_GPU_ENABLE_VULKAN
    output.emplace_back(vtkRHIBackend::Vulkan);
#endif
    return output;
}

std::vector<vtkRHIBackend> vtkRHIInstance::GetAvailableBackends()
{
  std::vector<vtkRHIBackend> output;
#ifdef VTK_GPU_ENABLE_VULKAN
  if (vtkVulkanInstance::CheckVulkanLoaderAvailability())
  {
    output.emplace_back(vtkRHIBackend::Vulkan);
  }
#endif
  return output;
}

vtkSmartPointer<vtkRHIDevice> vtkRHIInstance::CreateDevice(const vtkRHIPhysicalDevice* phydev)
{
  auto impl = this->Impl->CreateDevice(phydev ? phydev->GetImpl() : nullptr);
  if (!impl)
  {
    vtkLog(ERROR, "Failed to create device.");
    return nullptr;
  }

  return vtkSmartPointer<vtkRHIDevice>::New(std::move(impl));
}

vtkRHIInstance::vtkRHIInstance() = default;
vtkRHIInstance::~vtkRHIInstance() = default;
