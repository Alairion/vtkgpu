// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#include "vtkGPURenderWindow.h"

#include "vtkRHICommandBuffer.h"
#include "vtkRHICommandPool.h"
#include "vtkRHIDevice.h"
#include "vtkRHIInstance.h"
#include "vtkRHIRenderTarget.h"
#include "vtkRHISurface.h"
#include "vtkRHISwapchain.h"
#include "vtkRHITextureView.h"
#include "vtkRHITimelineSemaphore.h"

#include <cassert>

#include "vtkObjectFactory.h"

#include "vtkHardwareWindow.h"
#ifdef _WIN32
#include "vtkWin32HardwareWindow.h"
#elif defined __APPLE__
#include "vtkCocoaHardwareWindow.h"
#elif defined VTK_USE_Wayland
#include "vtkWaylandHardwareWindow.h"
#elif defined VTK_USE_X
#include "vtkXlibHardwareWindow.h"
#endif

vtkStandardNewMacro(vtkGPURenderWindow)

vtkGPURenderWindow::vtkGPURenderWindow() = default;
vtkGPURenderWindow::~vtkGPURenderWindow() = default;

vtkRHIInstance* vtkGPURenderWindow::GetRHIInstance() const
{
    return this->Instance;
}

vtkRHIDevice* vtkGPURenderWindow::GetRHIDevice() const
{
    return this->Device;
}

vtkRHISwapchain* vtkGPURenderWindow::GetSwapchain() const
{
    return this->Swapchain;
}

void vtkGPURenderWindow::Initialize()
{
    if (this->Initialized)
    {
        return;
    }

    if (!this->HardwareWindow)
    {
        this->SetHardwareWindow(vtk::TakeSmartPointer(vtkHardwareWindow::New()));
        if (this->Interactor)
        {
            this->HardwareWindow->SetInteractor(this->Interactor);
        }
    }

    this->HardwareWindow->SetWindowName(this->GetWindowName());
    this->HardwareWindow->SetSize(this->GetSize());
    this->HardwareWindow->Create();

    this->Instance = vtk::TakeSmartPointer(vtkRHIInstance::New());
    this->Instance->Initialize();

    this->CreateSurface();

    this->Device = this->Instance->CreateDevice(this->Surface);

    this->CreateSwapchainResources();
    this->Initialized = true;
}

void vtkGPURenderWindow::Finalize()
{
    if (this->Device)
    {
        this->Device->WaitIdle();
    }

    this->FrameSemaphore = nullptr;
    this->ImageAvailable = nullptr;
    this->CommandBuffer = nullptr;
    this->CommandPool = nullptr;
    this->RenderTarget = nullptr;
    this->Swapchain = nullptr;
    this->Device = nullptr;
    this->Surface = nullptr;
    this->Instance = nullptr;
    this->HardwareWindow = nullptr;
    this->Initialized = false;
}

void vtkGPURenderWindow::Start()
{
    if (!this->Initialized)
    {
        this->Initialize();
    }
}

void vtkGPURenderWindow::End()
{
    if (this->Initialized)
    {
        this->Finalize();
    }
}

void vtkGPURenderWindow::Render()
{
    if (!this->Initialized)
    {
        this->Start();
    }

    if (!this->Device || !this->Swapchain || !this->RenderTarget)
    {
        return;
    }

    if (this->FrameValue > 0)
    {
        this->FrameSemaphore->Wait(this->FrameValue);
    }

    const auto status = this->Swapchain->Acquire(this->ImageAvailable);
    if (status == vtkRHISwapchainStatus::OutOfDate || status == vtkRHISwapchainStatus::SurfaceLost)
    {
        this->RecreateSwapchain();
        return;
    }
    if (status == vtkRHISwapchainStatus::NotReady)
    {
        return;
    }

    ++this->ImageAvailableValue;
    const std::uint32_t imageIndex = this->Swapchain->GetImageIndex();

    if (this->FirstFrame)
    {
        this->CommandBuffer = vtk::TakeSmartPointer(this->CommandPool->Allocate());
        this->FirstFrame = false;
    }
    else
    {
        this->CommandPool->Reset();
        this->CommandBuffer->Begin();
    }

    this->RenderTarget->ColorAttachments[0] = this->Swapchain->GetImageView(imageIndex);

    this->CommandBuffer->BeginRendering(this->RenderTarget);
    this->CommandBuffer->EndRendering();
    this->CommandBuffer->End();

    vtkRHISubmitInfo submit;
    submit.WaitSemaphores.push_back(vtkRHISemaphoreSubmitInfo{ this->ImageAvailable, this->ImageAvailableValue,
        vtkRHIPipelineStage::ColorAttachmentOutput });
    submit.CommandBuffers.push_back(this->CommandBuffer);
    ++this->FrameValue;
    submit.SignalSemaphores.push_back(
        vtkRHISemaphoreSubmitInfo{ this->FrameSemaphore, this->FrameValue, vtkRHIPipelineStage::AllCommands });

    this->Device->Submit(submit);
    this->Swapchain->Present(this->FrameSemaphore);

    if (status == vtkRHISwapchainStatus::Suboptimal)
    {
        this->RecreateSwapchain();
    }
}

void vtkGPURenderWindow::StereoMidpoint()
{
}

void vtkGPURenderWindow::Frame()
{
}

void vtkGPURenderWindow::CreateSurface()
{
#ifdef _WIN32
    auto* native = vtkWin32HardwareWindow::SafeDownCast(this->HardwareWindow);
    assert(native);
    vtkRHISurfaceInfo info;
    info.Platform = vtkRHISurfacePlatform::Win32;
    info.InstanceHandle = native->GetApplicationInstance();
    info.WindowHandle = native->GetWindowId();
    this->Surface = this->Instance->CreateSurface(info);
#elif defined VTK_USE_Wayland
    auto* native = vtkWaylandHardwareWindow::SafeDownCast(this->HardwareWindow);
    assert(native);
    vtkRHISurfaceInfo info;
    info.Platform = vtkRHISurfacePlatform::Wayland;
    info.InstanceHandle = native->GetDisplayId();
    info.WindowHandle = native->GetWindowId();
    this->Surface = this->Instance->CreateSurface(info);
#elif defined __APPLE__
    assert(false && "TODO metal");
#else
    auto* native = vtkXlibHardwareWindow::SafeDownCast(this->HardwareWindow);
    assert(native);
    vtkRHISurfaceInfo info;
    info.Platform = vtkRHISurfacePlatform::Xlib;
    info.InstanceHandle = native->GetDisplayId();
    info.WindowHandle = native->GetWindowId();
    this->Surface = this->Instance->CreateSurface(info);
#endif
}

void vtkGPURenderWindow::CreateSwapchainResources()
{
    int* size = this->GetSize();

    this->Swapchain = this->Device->CreateSwapchain(this->Surface, size[0], size[1]);

    this->RenderTarget = vtk::TakeSmartPointer(vtkRHIRenderTarget::New());
    this->RenderTarget->Width = static_cast<std::uint32_t>(size[0]);
    this->RenderTarget->Height = static_cast<std::uint32_t>(size[1]);
    this->RenderTarget->LayerCount = 1;

    vtkRHIRenderingAttachmentInfo color;
    color.AttachmentIndex = 0;
    color.Layout = vtkRHITextureLayout::ColorAttachmentOptimal;
    color.LoadOp = vtkRHIAttachmentLoadOp::Clear;
    color.StoreOp = vtkRHIAttachmentStoreOp::Store;
    color.ClearColor = vtkRHIClearColorValue{ 0.08f, 0.08f, 0.10f, 1.0f };
    color.IsDepthStencil = false;
    this->RenderTarget->ColorInfos.assign(1, color);
    this->RenderTarget->ColorAttachments.resize(1);

    this->CommandPool = this->Device->CreateCommandPool();
    this->CommandBuffer = nullptr;
    this->ImageAvailable = this->Device->CreateTimelineSemaphore(0);
    this->FrameSemaphore = this->Device->CreateTimelineSemaphore(0);
    this->ImageAvailableValue = 0;
    this->FrameValue = 0;
    this->FirstFrame = true;
}

void vtkGPURenderWindow::RecreateSwapchain()
{
    if (!this->Device)
    {
        return;
    }

    this->Device->WaitIdle();
    this->CommandBuffer = nullptr;
    this->CommandPool = nullptr;
    this->RenderTarget = nullptr;
    this->Swapchain = nullptr;
    this->CreateSwapchainResources();
}
