#ifndef vtkRHIPipelineLayout_h
#define vtkRHIPipelineLayout_h

#include "vtkGPURHIModule.h"
#include "vtkObjectBase.h"
#include "vtkRHIBackend.h"
#include "vtkRHIDevice.h"
#include "vtkSetGet.h"
#include "vtkSmartPointer.h"

#include <memory>

VTK_ABI_NAMESPACE_BEGIN

class vtkRHIDevice;

class VTKGPURHI_EXPORT vtkRHIPipelineLayout : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkRHIPipelineLayout, vtkObjectBase);
    static vtkRHIPipelineLayout* New();

    vtkRHIDevice* GetDevice() const { return this->Device; }
    vtkRHIPipelineLayoutImpl* GetImpl() const { return this->Impl.get(); }

    std::unique_ptr<vtkRHIPipelineLayoutImpl> Impl;
    vtkSmartPointer<vtkRHIDevice> Device;

protected:
    vtkRHIPipelineLayout();
    ~vtkRHIPipelineLayout() override;

private:
    vtkRHIPipelineLayout(const vtkRHIPipelineLayout&) = delete;
    void operator=(const vtkRHIPipelineLayout&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
