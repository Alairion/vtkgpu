#ifndef vtkVulkanDevice_h
#define vtkVulkanDevice_h

#include "vtkGPURHIModule.h"
#include "vtkRHIBackend.h"

#include <tephra/device.hpp>

VTK_ABI_NAMESPACE_BEGIN

class vtkVulkanInstance;
class vtkVulkanPhysicalDevice;

class VTKGPURHI_EXPORT vtkVulkanDevice : public vtkRHIDeviceImpl
{
public:
  vtkVulkanDevice(vtkVulkanInstance* instance, const vtkVulkanPhysicalDevice* phydev);
  ~vtkVulkanDevice();
  vtkVulkanDevice(const vtkVulkanDevice&) = delete;
  vtkVulkanDevice& operator=(const vtkVulkanDevice&) = delete;
  vtkVulkanDevice(vtkVulkanDevice&&) noexcept = default;
  vtkVulkanDevice& operator=(vtkVulkanDevice&&) noexcept = default;

  tph::device& GetNative() { return this->Device; }
  const tph::device& GetNative() const { return this->Device; }

  void WaitIdle() override;

private:
  tph::device Device;
};

VTK_ABI_NAMESPACE_END
#endif
