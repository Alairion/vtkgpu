// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#include "vtkGPUBuffer.h"

#include "vtkGPUContext.h"
#include "vtkObjectFactory.h"

vtkStandardNewMacro(vtkGPUBuffer)

vtkGPUBuffer::vtkGPUBuffer()
{
}

vtkGPUBuffer::~vtkGPUBuffer() = default;

void vtkGPUBuffer::AllocatedFrom(vtkGPUContext* context, std::uint64_t size, tph::buffer_usage usage, tph::buffer_memory_hints hints)
{
    this->Buffer = tph::buffer{context->Device, size, usage, hints};
}
