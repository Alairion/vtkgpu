#ifndef vtkRHIBuffer_h
#define vtkRHIBuffer_h

#include "vtkGPURHIModule.h"
#include "vtkObjectBase.h"
#include "vtkRHIBackend.h"
#include "vtkRHIDevice.h"
#include "vtkRHITypes.h"
#include "vtkSetGet.h"
#include "vtkSmartPointer.h"

#include <cstdint>
#include <memory>

VTK_ABI_NAMESPACE_BEGIN

class vtkRHIDevice;

class VTKGPURHI_EXPORT vtkRHIBuffer : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkRHIBuffer, vtkObjectBase);
    static vtkRHIBuffer* New();

    void* Map() { return this->Impl->Map(); }
    void Unmap() { this->Impl->Unmap(); }
    std::uint64_t GetDeviceAddress() const { return this->Impl->GetDeviceAddress(); }
    std::uint64_t GetSize() const { return this->Size; }
    vtkRHIDevice* GetDevice() const { return this->Device; }
    vtkRHIBufferImpl* GetImpl() const { return this->Impl.get(); }

    std::unique_ptr<vtkRHIBufferImpl> Impl;
    vtkSmartPointer<vtkRHIDevice> Device;
    std::uint64_t Size{};

protected:
    vtkRHIBuffer();
    ~vtkRHIBuffer() override;

private:
    vtkRHIBuffer(const vtkRHIBuffer&) = delete;
    void operator=(const vtkRHIBuffer&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
