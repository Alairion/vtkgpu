#ifndef vtkRHITimelineSemaphore_h
#define vtkRHITimelineSemaphore_h

#include "vtkGPURHIModule.h"
#include "vtkObjectBase.h"
#include "vtkRHIBackend.h"
#include "vtkRHIDevice.h"
#include "vtkSetGet.h"
#include "vtkSmartPointer.h"

#include <cstdint>
#include <memory>

VTK_ABI_NAMESPACE_BEGIN

class vtkRHIDevice;

class VTKGPURHI_EXPORT vtkRHITimelineSemaphore : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkRHITimelineSemaphore, vtkObjectBase);
    static vtkRHITimelineSemaphore* New();

    std::uint64_t GetValue() const { return this->Impl->GetValue(); }
    void Wait(std::uint64_t value) { this->Impl->Wait(value); }
    bool TryWait(std::uint64_t value) { return this->Impl->TryWait(value); }
    void Signal(std::uint64_t value) { this->Impl->Signal(value); }

    vtkRHIDevice* GetDevice() const { return this->Device; }
    vtkRHITimelineSemaphoreImpl* GetImpl() const { return this->Impl.get(); }

    std::unique_ptr<vtkRHITimelineSemaphoreImpl> Impl;
    vtkSmartPointer<vtkRHIDevice> Device;

protected:
    vtkRHITimelineSemaphore();
    ~vtkRHITimelineSemaphore() override;

private:
    vtkRHITimelineSemaphore(const vtkRHITimelineSemaphore&) = delete;
    void operator=(const vtkRHITimelineSemaphore&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
