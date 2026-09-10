// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#include "vtkGPUContext.h"

#include "vtkObjectFactory.h"
#include "vtkGPUBuffer.h"

vtkStandardNewMacro(vtkGPUContext)

static constexpr auto debug_severities{tph::debug_message_severity::error | tph::debug_message_severity::warning};
static constexpr auto debug_types{tph::debug_message_type::general | tph::debug_message_type::performance | tph::debug_message_type::validation};

vtkGPUContext::vtkGPUContext()
  : Application{ "VTK", tph::version{ 1, 0, 0 }, tph::version{ 1, 1, 0 },
    std::array{ tph::application_layer::validation },
    std::array{ tph::application_extension::debug_utils, tph::application_extension::surface } }
  , DebugMessenger{ Application, tph::debug_messenger_default_callback, debug_severities,
    debug_types }
  , PhysicalDevice{ Application.default_physical_device() }
  , Device{ Application, PhysicalDevice, std::array{ tph::device_layer::validation },
    std::array{ tph::device_extension::swapchain } }
{
}

vtkGPUContext::~vtkGPUContext() = default;

vtkGPUBuffer* vtkGPUContext::AllocateBuffer(
  std::uint64_t size, tph::buffer_usage usage, tph::buffer_memory_hints hints)
{
  auto output = vtkGPUBuffer::New();
  output->AllocatedFrom(this, size, usage, hints);
  return output;
}
