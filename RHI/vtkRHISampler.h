#ifndef vtkRHISampler_h
#define vtkRHISampler_h

#include "vtkGPURHIModule.h"
#include "vtkObjectBase.h"
#include "vtkRHIBackend.h"
#include "vtkRHIDevice.h"
#include "vtkSetGet.h"
#include "vtkSmartPointer.h"

#include <memory>

VTK_ABI_NAMESPACE_BEGIN

class vtkRHIDevice;

class VTKGPURHI_EXPORT vtkRHISampler : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkRHISampler, vtkObjectBase);
    static vtkRHISampler* New();

    vtkRHIDevice* GetDevice() const { return this->Device; }
    vtkRHISamplerImpl* GetImpl() const { return this->Impl.get(); }

    std::unique_ptr<vtkRHISamplerImpl> Impl;
    vtkSmartPointer<vtkRHIDevice> Device;

protected:
    vtkRHISampler();
    ~vtkRHISampler() override;

private:
    vtkRHISampler(const vtkRHISampler&) = delete;
    void operator=(const vtkRHISampler&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
