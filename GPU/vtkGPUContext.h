// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#ifndef vtkGPUContext_h
#define vtkGPUContext_h

#include "vtkObjectBase.h"
#include "vtkGPUPOCModule.h" // For export macro
#include "vtkSetGet.h"
#include "vtkWrappingHints.h"

#include <tephra/application.hpp>
#include <tephra/debug_utils.hpp>
#include <tephra/device.hpp>
#include <tephra/buffer.hpp>

VTK_ABI_NAMESPACE_BEGIN

class vtkGPUBuffer;

/**
 * @class vtkGPUContext
 * @brief None.
 */
class VTKGPUPOC_EXPORT vtkGPUContext : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkGPUContext, vtkObjectBase);
    static vtkGPUContext* New();

    VTK_NEWINSTANCE [[nodiscard]] vtkGPUBuffer* AllocateBuffer(std::uint64_t size, tph::buffer_usage usage, tph::buffer_memory_hints hints);

    tph::application Application;
    tph::debug_messenger DebugMessenger;
    const tph::physical_device& PhysicalDevice;
    tph::device Device;

protected:
    vtkGPUContext();
    ~vtkGPUContext() override;

private:
    vtkGPUContext(const vtkGPUContext&) = delete;
    void operator=(const vtkGPUContext&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
