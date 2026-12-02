#ifndef vtkRHIShader_h
#define vtkRHIShader_h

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

class VTKGPURHI_EXPORT vtkRHIShader : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkRHIShader, vtkObjectBase);
    static vtkRHIShader* New();

    vtkRHIShaderStage GetStage() const { return this->Stage; }
    vtkRHIDevice* GetDevice() const { return this->Device; }
    vtkRHIShaderImpl* GetImpl() const { return this->Impl.get(); }

    std::unique_ptr<vtkRHIShaderImpl> Impl;
    vtkSmartPointer<vtkRHIDevice> Device;
    vtkRHIShaderStage Stage{ vtkRHIShaderStage::None };

protected:
    vtkRHIShader();
    ~vtkRHIShader() override;

private:
    vtkRHIShader(const vtkRHIShader&) = delete;
    void operator=(const vtkRHIShader&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
