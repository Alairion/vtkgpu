// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#include "vtkGPUFuture.h"

#include "vtkRHIDevice.h"
#include "vtkRHITimelineSemaphore.h"
#include "vtkObjectFactory.h"

vtkStandardNewMacro(vtkGPUFuture)

vtkGPUFuture::vtkGPUFuture() = default;
vtkGPUFuture::~vtkGPUFuture() = default;

void vtkGPUFuture::Initialize(vtkRHIDevice* device)
{
    this->Device = device;
    auto* semaphore = device ? device->CreateTimelineSemaphore() : nullptr;
    this->Semaphore = vtk::TakeSmartPointer(semaphore);
}
