// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#include "vtkGPUFuture.h"

#include "vtkGPUContext.h"
#include "vtkObjectFactory.h"

vtkStandardNewMacro(vtkGPUFuture)

vtkGPUFuture::vtkGPUFuture()
{
}

vtkGPUFuture::~vtkGPUFuture() = default;

void vtkGPUFuture::AllocatedFrom(vtkGPUContext* context)
{
    this->Context = context;
    this->Semaphore = tph::semaphore{context->Device};
}