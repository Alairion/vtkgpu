#ifndef vtkVulkanPhysicalDevice_h
#define vtkVulkanPhysicalDevice_h

#include "vtkGPURHIModule.h"
#include "vtkRHIBackend.h"

#include <tephra/hardware.hpp>

VTK_ABI_NAMESPACE_BEGIN

class VTKGPURHI_EXPORT vtkVulkanPhysicalDevice : public vtkRHIPhysicalDeviceImpl
{
public:
  vtkVulkanPhysicalDevice(const tph::physical_device& device)
    : PhysicalDevice{ &device }
  {
  }

  ~vtkVulkanPhysicalDevice();
  vtkVulkanPhysicalDevice(const vtkVulkanPhysicalDevice&) = delete;
  vtkVulkanPhysicalDevice& operator=(const vtkVulkanPhysicalDevice&) = delete;
  vtkVulkanPhysicalDevice(vtkVulkanPhysicalDevice&&) noexcept = default;
  vtkVulkanPhysicalDevice& operator=(vtkVulkanPhysicalDevice&&) noexcept = default;

  const tph::physical_device& GetNative() const { return *this->PhysicalDevice; }

  std::string GetDeviceName() const override
  {
      return this->PhysicalDevice->properties().name;
  }

private:
  const tph::physical_device* PhysicalDevice;
};

VTK_ABI_NAMESPACE_END
#endif
