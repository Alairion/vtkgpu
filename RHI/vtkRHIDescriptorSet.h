#ifndef vtkRHIDescriptorSet_h
#define vtkRHIDescriptorSet_h

#include "vtkGPURHIModule.h"
#include "vtkObjectBase.h"
#include "vtkRHIBackend.h"
#include "vtkRHIDevice.h"
#include "vtkRHITypes.h"
#include "vtkSetGet.h"
#include "vtkSmartPointer.h"

#include <cstdint>
#include <memory>
#include <span>

VTK_ABI_NAMESPACE_BEGIN

class vtkRHIDevice;

class VTKGPURHI_EXPORT vtkRHIDescriptorSet : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkRHIDescriptorSet, vtkObjectBase);
    static vtkRHIDescriptorSet* New();

    void Write(const vtkRHIDescriptorWrite& write);
    void WriteBuffer(std::uint32_t binding, vtkRHIDescriptorType type, vtkRHIBuffer* buffer,
        std::uint64_t offset = 0, std::uint64_t size = vtkRHIWholeSize);
    void WriteTexture(std::uint32_t binding, vtkRHIDescriptorType type, vtkRHISampler* sampler,
        vtkRHITextureView* view);

    vtkRHIDevice* GetDevice() const { return this->Device; }
    vtkRHIDescriptorSetImpl* GetImpl() const { return this->Impl.get(); }

    std::unique_ptr<vtkRHIDescriptorSetImpl> Impl;
    vtkSmartPointer<vtkRHIDevice> Device;

protected:
    vtkRHIDescriptorSet();
    ~vtkRHIDescriptorSet() override;

private:
    vtkRHIDescriptorSet(const vtkRHIDescriptorSet&) = delete;
    void operator=(const vtkRHIDescriptorSet&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
