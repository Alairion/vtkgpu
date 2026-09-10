// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#include "vtkGPUPolyDataMapper.h"
#include "vtkObjectFactory.h"

vtkStandardNewMacro(vtkGPUPolyDataMapper)

vtkGPUPolyDataMapper::vtkGPUPolyDataMapper() = default;

vtkGPUPolyDataMapper::~vtkGPUPolyDataMapper() = default;

void vtkGPUPolyDataMapper::RenderPiece(vtkRenderer* ren, vtkActor* act)
{
}

void vtkGPUPolyDataMapper::ReleaseGraphicsResources(vtkWindow* win)
{
}
