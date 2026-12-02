#ifndef vtkRHIDescriptorPool_h
#define vtkRHIDescriptorPool_h

#include "vtkGPURHIModule.h"
#include "vtkObjectBase.h"
#include "vtkRHIBackend.h"
#include "vtkRHIDevice.h"
#include "vtkSetGet.h"
#include "vtkSmartPointer.h"

#include <memory>

VTK_ABI_NAMESPACE_BEGIN

class vtkRHIDevice;

class VTKGPURHI_EXPORT vtkRHIDescriptorPool : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkRHIDescriptorPool, vtkObjectBase);
    static vtkRHIDescriptorPool* New();

    vtkRHIDevice* GetDevice() const { return this->Device; }
    vtkRHIDescriptorPoolImpl* GetImpl() const { return this->Impl.get(); }

    std::unique_ptr<vtkRHIDescriptorPoolImpl> Impl;
    vtkSmartPointer<vtkRHIDevice> Device;

protected:
    vtkRHIDescriptorPool();
    ~vtkRHIDescriptorPool() override;

private:
    vtkRHIDescriptorPool(const vtkRHIDescriptorPool&) = delete;
    void operator=(const vtkRHIDescriptorPool&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
