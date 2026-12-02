#ifndef vtkRHICommandPool_h
#define vtkRHICommandPool_h

#include "vtkGPURHIModule.h"
#include "vtkObjectBase.h"
#include "vtkRHIBackend.h"
#include "vtkRHIDevice.h"
#include "vtkRHITypes.h"
#include "vtkSetGet.h"
#include "vtkSmartPointer.h"

#include <memory>

VTK_ABI_NAMESPACE_BEGIN

class vtkRHIDevice;
class vtkRHICommandBuffer;

class VTKGPURHI_EXPORT vtkRHICommandPool : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkRHICommandPool, vtkObjectBase);
    static vtkRHICommandPool* New();

    vtkRHICommandBuffer* Allocate(
      vtkRHICommandBufferLevel level = vtkRHICommandBufferLevel::Primary)
    {
      return this->Impl->Allocate(level);
    }
    void Reset() { this->Impl->Reset(); }

    vtkRHIDevice* GetDevice() const { return this->Device; }
    vtkRHICommandPoolImpl* GetImpl() const { return this->Impl.get(); }

    std::unique_ptr<vtkRHICommandPoolImpl> Impl;
    vtkSmartPointer<vtkRHIDevice> Device;

protected:
    vtkRHICommandPool();
    ~vtkRHICommandPool() override;

private:
    vtkRHICommandPool(const vtkRHICommandPool&) = delete;
    void operator=(const vtkRHICommandPool&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
