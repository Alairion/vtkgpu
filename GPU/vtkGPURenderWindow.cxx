// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#include "vtkGPURenderWindow.h"

#include "vtkGPUContext.h"

#include <cassert>

#include "vtkObjectFactory.h"

#include "vtkHardwareWindow.h"
#ifdef _WIN32
#include "vtkWin32HardwareWindow.h"
#elif __APPLE__
#include "vtkCocoaHardwareWindow.h"
#elif VTK_USE_Wayland
#include "vtkWaylandHardwareWindow.h"
#elif VTK_USE_X
#include "vtkXlibHardwareWindow.h"
#include <unistd.h> // for close()
#endif

vtkStandardNewMacro(vtkGPURenderWindow)

vtkGPURenderWindow::vtkGPURenderWindow()
{
}

vtkGPURenderWindow::~vtkGPURenderWindow() = default;

void vtkGPURenderWindow::SetGPUContext(vtkGPUContext* context)
{
    if(this->Context || !context)
    {
        return;
    }

    this->Context = context;
}

vtkGPUContext* vtkGPURenderWindow::GetGPUContext() const
{
    return this->Context;
}

void vtkGPURenderWindow::Initialize()
{
    if(!this->HardwareWindow)
    {
        this->SetHardwareWindow(vtk::TakeSmartPointer(vtkHardwareWindow::New()));
        if(this->Interactor)
        {
            this->HardwareWindow->SetInteractor(this->Interactor);
        }
    }

    if(!this->Context)
    {
        this->Context = vtkSmartPointer<vtkGPUContext>::New();
    }

    this->HardwareWindow->SetWindowName(this->GetWindowName());
    this->HardwareWindow->SetSize(this->GetSize());
    this->HardwareWindow->Create();
    this->CreateSurface();
    this->Initialized = true;
}

void vtkGPURenderWindow::Finalize()
{
    this->Surface = tph::surface{};
    this->HardwareWindow = nullptr;
    this->Context = nullptr;
    this->Initialized = false;
}

void vtkGPURenderWindow::Start()
{
    if(!this->Initialized)
    {
        this->Initialize();
    }
}

void vtkGPURenderWindow::End()
{
    if(this->Initialized)
    {
        this->Finalize();
    }
}

void vtkGPURenderWindow::Render()
{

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
  this->Surface = tph::surface{ this->Context->Application,
    tph::vulkan::win32_surface_info{ native->GetApplicationInstance(), native->GetWindowId() } };
#elif defined VTK_USE_Wayland
  auto* native = vtkWaylandHardwareWindow::SafeDownCast(this->HardwareWindow));
  assert(native);
  this->Surface = tph::surface{this->Context->Application,
     tph::vulkan::wayland_surface_info{ native->GetDisplayId(), native->GetWindowId() }};
#elif defined __APPLE__
    assert(false && "TODO metal");
#else // Xlib
  auto* native = vtkXlibHardwareWindow::SafeDownCast(this->HardwareWindow));
  this->Surface = tph::surface{this->Context->Application,
    tph::vulkan::xlib_surface_info{ native->GetDisplayId(), native->GetWindowId() }};
#endif
}
