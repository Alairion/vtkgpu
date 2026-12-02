#ifndef vtkRHISwapchain_h
#define vtkRHISwapchain_h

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
class vtkRHITextureView;
class vtkRHITimelineSemaphore;

class VTKGPURHI_EXPORT vtkRHISwapchain : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkRHISwapchain, vtkObjectBase);
    static vtkRHISwapchain* New();

    vtkRHISwapchainStatus Acquire(vtkRHITimelineSemaphore* semaphore) { return this->Impl->Acquire(semaphore); }
    vtkRHISwapchainStatus Present(vtkRHITimelineSemaphore* semaphore) { return this->Impl->Present(semaphore); }
    vtkRHITexture* GetCurrentTexture() { return this->Impl->GetCurrentTexture(); }

    vtkRHIDevice* GetDevice() const { return this->Device; }
    vtkRHISwapchainImpl* GetImpl() const { return this->Impl.get(); }

protected:
    vtkRHISwapchain();
    ~vtkRHISwapchain() override;

private:
    vtkRHISwapchain(const vtkRHISwapchain&) = delete;
    void operator=(const vtkRHISwapchain&) = delete;

    std::unique_ptr<vtkRHISwapchainImpl> Impl;
    vtkSmartPointer<vtkRHIDevice> Device;
};

VTK_ABI_NAMESPACE_END
#endif
