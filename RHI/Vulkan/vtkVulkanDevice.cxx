#include "vtkVulkanDevice.h"

#include "vtkVulkanInstance.h"
#include "vtkVulkanPhysicalDevice.h"

#include <tephra/tphvk/vulkan_functions.hpp>

VTK_ABI_NAMESPACE_BEGIN

namespace
{

tph::device MakeDevice(vtkVulkanInstance* instance, const vtkVulkanPhysicalDevice* phydev)
{
  std::vector<tph::device_extension> extensions{ tph::device_extension::swapchain };
  std::vector<tph::device_layer> layers{};
  if (instance->GetDebugEnabled())
  {
    layers.emplace_back(tph::device_layer::validation);
  }

  return tph::device{ instance->GetNative(), phydev->GetNative(), layers, extensions };
}

}

vtkVulkanDevice::vtkVulkanDevice(vtkVulkanInstance* instance, const vtkVulkanPhysicalDevice* phydev)
  : Device{ MakeDevice(instance, phydev) }
{
}

void vtkVulkanDevice::WaitIdle()
{
    this->Device.wait();
}

VTK_ABI_NAMESPACE_END