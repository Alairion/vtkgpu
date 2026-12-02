#include "vtkVulkanInstance.h"

#include "vtkVulkanPhysicalDevice.h"
#include "vtkVulkanDevice.h"

#include <tephra/tphvk/vulkan_functions.hpp>

#include <cassert>

VTK_ABI_NAMESPACE_BEGIN

bool vtkVulkanInstance::CheckVulkanLoaderAvailability() noexcept
{
  try
  {
    // This will try to load the native library and grab the external and global level functions.
    tph::vulkan::functions::loader loader{};
    return tph::enumerate_instance_version(loader) >= tph::version{ 1, 3 };
  }
  catch (const std::exception&)
  {
    return false;
  }
}

namespace
{

tph::application MakeApplication(bool enable_debug)
{
  tph::vulkan::functions::loader loader{};

  std::vector<tph::application_extension> extensions{ tph::application_extension::surface };
  std::vector<tph::application_layer> layers{};

  if (enable_debug)
  {
    extensions.emplace_back(tph::application_extension::debug_utils);
    layers.emplace_back(tph::application_layer::validation);
  }

  return tph::application{ "VTK", tph::version{ 1 }, tph::version{ 1, 3 }, layers, extensions };
}

}

vtkVulkanInstance::vtkVulkanInstance(bool enable_debug)
  : Application{ MakeApplication(enable_debug) }
{
}

std::size_t vtkVulkanInstance::GetNumberOfPhysicalDevice() const
{
  return this->Application.physical_devices().size();
}

std::unique_ptr<vtkRHIPhysicalDeviceImpl> vtkVulkanInstance::CreatePhysicalDevice(std::size_t i) const
{
  return std::make_unique<vtkVulkanPhysicalDevice>(this->Application.physical_devices()[i]);
}

std::unique_ptr<vtkRHIDeviceImpl> vtkVulkanInstance::CreateDevice(
  const vtkRHIPhysicalDeviceImpl* phydev) const
{
  return std::make_unique<vtkVulkanDevice>(
    this, static_cast<const vtkVulkanPhysicalDevice*>(phydev));
}

bool vtkVulkanInstance::GetDebugEnabled() const
{
    const auto extensions = this->Application.enabled_extensions();
    return std::find(extensions.begin(), extensions.end(), tph::application_extension::debug_utils) != extensions.end();
}

VTK_ABI_NAMESPACE_END