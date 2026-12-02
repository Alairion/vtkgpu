#ifndef vtkRHIDevice_h
#define vtkRHIDevice_h

#include "vtkGPURHIModule.h"
#include "vtkObjectBase.h"
#include "vtkRHIBackend.h"
#include "vtkRHIInstance.h"
#include "vtkRHITypes.h"
#include "vtkSetGet.h"
#include "vtkSmartPointer.h"

#include <cstdint>
#include <filesystem>
#include <memory>
#include <span>

VTK_ABI_NAMESPACE_BEGIN

class vtkRHIInstance;

class VTKGPURHI_EXPORT vtkRHIPhysicalDevice final : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkRHIPhysicalDevice, vtkObjectBase);
    // Adopt an existing implementation.
    static vtkRHIPhysicalDevice* New(std::unique_ptr<vtkRHIPhysicalDeviceImpl> impl);

    vtkRHIPhysicalDeviceImpl* GetImpl() const { return this->Impl.get(); }

protected:
    vtkRHIPhysicalDevice();
    ~vtkRHIPhysicalDevice() override;

private:
    std::unique_ptr<vtkRHIPhysicalDeviceImpl> Impl;

    vtkRHIPhysicalDevice(const vtkRHIPhysicalDevice&) = delete;
    void operator=(const vtkRHIPhysicalDevice&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
