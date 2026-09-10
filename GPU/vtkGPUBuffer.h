// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#ifndef vtkGPUBuffer_h
#define vtkGPUBuffer_h

#include "vtkObjectBase.h"
#include "vtkGPUPOCModule.h" // For export macro
#include "vtkSetGet.h"

#include <tephra/buffer.hpp>

VTK_ABI_NAMESPACE_BEGIN

class vtkGPUContext;

/**
 * @class vtkGPUBuffer
 * @brief None.
 */
class VTKGPUPOC_EXPORT vtkGPUBuffer final : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkGPUBuffer, vtkObjectBase);
    static vtkGPUBuffer* New();

    void AllocatedFrom(vtkGPUContext* context, std::uint64_t size, tph::buffer_usage usage, tph::buffer_memory_hints hints);

    vtkGPUContext* Context{};
    tph::buffer Buffer{};

protected:
    vtkGPUBuffer();
    ~vtkGPUBuffer() override;

private:
    vtkGPUBuffer(const vtkGPUBuffer&) = delete;
    void operator=(const vtkGPUBuffer&) = delete;

};

VTK_ABI_NAMESPACE_END
#endif
