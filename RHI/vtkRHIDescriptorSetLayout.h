#ifndef vtkRHIDescriptorSetLayout_h
#define vtkRHIDescriptorSetLayout_h

#include "vtkGPURHIModule.h"
#include "vtkObjectBase.h"
#include "vtkRHIBackend.h"
#include "vtkRHIDevice.h"
#include "vtkSetGet.h"
#include "vtkSmartPointer.h"

#include <memory>

VTK_ABI_NAMESPACE_BEGIN

class vtkRHIDevice;

class VTKGPURHI_EXPORT vtkRHIDescriptorSetLayout : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkRHIDescriptorSetLayout, vtkObjectBase);
    static vtkRHIDescriptorSetLayout* New();

    vtkRHIDevice* GetDevice() const { return this->Device; }
    vtkRHIDescriptorSetLayoutImpl* GetImpl() const { return this->Impl.get(); }

    std::unique_ptr<vtkRHIDescriptorSetLayoutImpl> Impl;
    vtkSmartPointer<vtkRHIDevice> Device;

protected:
    vtkRHIDescriptorSetLayout();
    ~vtkRHIDescriptorSetLayout() override;

private:
    vtkRHIDescriptorSetLayout(const vtkRHIDescriptorSetLayout&) = delete;
    void operator=(const vtkRHIDescriptorSetLayout&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
