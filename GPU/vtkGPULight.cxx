// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#include "vtkGPULight.h"
#include "vtkObjectFactory.h"

vtkStandardNewMacro(vtkGPULight)

vtkGPULight::vtkGPULight() = default;

vtkGPULight::~vtkGPULight() = default;

void vtkGPULight::Render(vtkRenderer* ren, int index)
{
}
