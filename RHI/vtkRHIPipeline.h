#ifndef vtkRHIPipeline_h
#define vtkRHIPipeline_h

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

class VTKGPURHI_EXPORT vtkRHIPipeline : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkRHIPipeline, vtkObjectBase);
    static vtkRHIPipeline* New();

    vtkRHIPipelineType GetType() const { return this->Type; }
    vtkRHIDevice* GetDevice() const { return this->Device; }
    vtkRHIPipelineImpl* GetImpl() const { return this->Impl.get(); }

    std::unique_ptr<vtkRHIPipelineImpl> Impl;
    vtkSmartPointer<vtkRHIDevice> Device;
    vtkRHIPipelineType Type{ vtkRHIPipelineType::Graphics };

protected:
    vtkRHIPipeline();
    ~vtkRHIPipeline() override;

private:
    vtkRHIPipeline(const vtkRHIPipeline&) = delete;
    void operator=(const vtkRHIPipeline&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
