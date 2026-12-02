// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#ifndef vtkRHIInstance_h
#define vtkRHIInstance_h

#include "vtkGPURHIModule.h"
#include "vtkObjectBase.h"

#include "vtkRHIBackend.h"
#include "vtkRHITypes.h"

#include <memory>
#include <string>

VTK_ABI_NAMESPACE_BEGIN

class vtkRHIPhysicalDevice;
class vtkRHIDevice;

class VTKGPURHI_EXPORT vtkRHIInstance final : public vtkObjectBase
{
public:
  vtkBaseTypeMacro(vtkRHIInstance, vtkObjectBase);
  // Adopt an existing implementation.
  static vtkRHIInstance* New(std::unique_ptr<vtkRHIInstanceImpl> impl);

  // Creates a new instance with specified backend and options.
  static vtkRHIInstance* New(
    vtkRHIBackend backend = vtkRHIBackend::Auto, bool enable_debug = false);
  // List of built backends in current VTK::RHI build.
  // Backends listed here may not be available at runtime, use GetAvailableBackends to list them.
  static std::vector<vtkRHIBackend> GetEnabledBackends();
  // List of backends that can be instantiated.
  // A backend being available does not imply that any device might be constructed from it.
  // Note that this function might have a significant runtime cost and should be called only once if
  // possible.
  static std::vector<vtkRHIBackend> GetAvailableBackends();

  vtkRHIInstanceImpl* GetImpl() const { return this->Impl.get(); }

  // If phydev == nullptr, use a default selected device.
  vtkSmartPointer<vtkRHIDevice> CreateDevice(const vtkRHIPhysicalDevice* phydev = nullptr);

  const std::vector<vtkSmartPointer<vtkRHIPhysicalDevice>>& GetPhysicalDevices() const
  {
    return this->PhysicalDevices;
  }

  vtkRHIBackend GetBackend() const { return this->Backend; }
  int GetBackendMajorVersion() const { return this->Impl->GetMajorVersion(); }
  int GetBackendAPIMinorVersion() const { return this->Impl->GetMinorVersion(); }
  int GetBackendAPIPatchVersion() const { return this->Impl->GetPatchVersion(); }
  bool GetDebugEnabled() const { return this->Impl->GetDebugEnabled(); }

protected:
  vtkRHIInstance();
  ~vtkRHIInstance() override;

private:
  std::unique_ptr<vtkRHIInstanceImpl> Impl{};
  std::vector<vtkSmartPointer<vtkRHIPhysicalDevice>> PhysicalDevices{};
  vtkRHIBackend Backend{};
};

VTK_ABI_NAMESPACE_END
#endif
