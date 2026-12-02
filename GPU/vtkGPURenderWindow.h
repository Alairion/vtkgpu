// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#ifndef vtkGPURenderWindow_h
#define vtkGPURenderWindow_h

#include "vtkGPUPOCModule.h"
#include "vtkRenderWindow.h"
#include "vtkSmartPointer.h"

VTK_ABI_NAMESPACE_BEGIN

class vtkRHIInstance;
class vtkRHIDevice;
class vtkRHISurface;
class vtkRHISwapchain;
class vtkRHIRenderTarget;
class vtkRHICommandPool;
class vtkRHICommandBuffer;
class vtkRHITimelineSemaphore;

class VTKGPUPOC_EXPORT vtkGPURenderWindow : public vtkRenderWindow
{
public:
    vtkTypeMacro(vtkGPURenderWindow, vtkRenderWindow);
    static vtkGPURenderWindow* New();

    void Initialize() override;
    void Finalize() override;

    void Start() override;
    void End() override;

    void Render() override;
    void StereoMidpoint() override;
    void Frame() override;

    vtkRHIInstance* GetRHIInstance() const;
    vtkRHIDevice* GetRHIDevice() const;
    vtkRHISwapchain* GetSwapchain() const;

protected:
    vtkGPURenderWindow();
    ~vtkGPURenderWindow() override;

private:
    vtkGPURenderWindow(const vtkGPURenderWindow&) = delete;
    void operator=(const vtkGPURenderWindow&) = delete;

    void CreateSurface();
    void CreateSwapchainResources();
    void RecreateSwapchain();

    vtkSmartPointer<vtkRHIInstance> Instance;
    vtkSmartPointer<vtkRHIDevice> Device;
    vtkSmartPointer<vtkRHISurface> Surface;
    vtkSmartPointer<vtkRHISwapchain> Swapchain;
    vtkSmartPointer<vtkRHIRenderTarget> RenderTarget;
    vtkSmartPointer<vtkRHICommandPool> CommandPool;
    vtkSmartPointer<vtkRHICommandBuffer> CommandBuffer;
    vtkSmartPointer<vtkRHITimelineSemaphore> ImageAvailable;
    vtkSmartPointer<vtkRHITimelineSemaphore> FrameSemaphore;
    std::uint64_t ImageAvailableValue{};
    std::uint64_t FrameValue{};
    bool FirstFrame{ true };
};

VTK_ABI_NAMESPACE_END
#endif
