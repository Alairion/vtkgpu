#ifndef vtkVulkanInstance_h
#define vtkVulkanInstance_h

#include "vtkGPURHIModule.h"
#include "vtkRHIBackend.h"

#include <tephra/application.hpp>

VTK_ABI_NAMESPACE_BEGIN

class vtkRHIPhysicalDevice;
class vtkRHIDevice;

class VTKGPURHI_EXPORT vtkVulkanInstance : public vtkRHIInstanceImpl
{
public:
  // Checks that we can load a vulkan implementation and that it supports at least Vulkan 1.3.
  static bool CheckVulkanLoaderAvailability() noexcept;

  vtkVulkanInstance(bool enable_debug);
  ~vtkVulkanInstance();
  vtkVulkanInstance(const vtkVulkanInstance&) = delete;
  vtkVulkanInstance& operator=(const vtkVulkanInstance&) = delete;
  vtkVulkanInstance(vtkVulkanInstance&&) noexcept = default;
  vtkVulkanInstance& operator=(vtkVulkanInstance&&) noexcept = default;

  tph::application& GetNative() { return this->Application; }
  const tph::application& GetNative() const { return this->Application; }

  std::size_t GetNumberOfPhysicalDevice() const override;
  std::unique_ptr<vtkRHIPhysicalDeviceImpl> CreatePhysicalDevice(std::size_t index) const override;

  int GetMajorVersion() const override { return static_cast<int>(this->Application.api_version().major); }
  int GetMinorVersion() const override { return static_cast<int>(this->Application.api_version().minor); }
  int GetPatchVersion() const override { return static_cast<int>(this->Application.api_version().patch); }
  bool GetDebugEnabled() const override;

  std::unique_ptr<vtkRHIDeviceImpl> CreateDevice(const vtkRHIPhysicalDeviceImpl* phydev) const override;

private:
  tph::application Application;
};

VTK_ABI_NAMESPACE_END
#endif
