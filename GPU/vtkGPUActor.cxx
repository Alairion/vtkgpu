// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#include "vtkGPUActor.h"
#include "vtkObjectFactory.h"

vtkStandardNewMacro(vtkGPUActor)

vtkGPUActor::vtkGPUActor() = default;

vtkGPUActor::~vtkGPUActor() = default;

void vtkGPUActor::Render(vtkRenderer* ren, vtkMapper* mapper)
{
}
