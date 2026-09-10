// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#ifndef vtkGPUFuture_h
#define vtkGPUFuture_h

#include "vtkObjectBase.h"
#include "vtkGPUPOCModule.h" // For export macro
#include "vtkSetGet.h"
#include "vtkVariant.h"

#include <future>
#include <variant>
#include <tephra/synchronization.hpp>

VTK_ABI_NAMESPACE_BEGIN

class vtkGPUContext;
class vtkDataObject;

/**
 * @class vtkGPUFuture
 * @brief None.
 */
class VTKGPUPOC_EXPORT vtkGPUFuture final : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkGPUFuture, vtkObjectBase);
    static vtkGPUFuture* New();

    enum ResultType
    {
        Bool,
        Int32,
        Int64,
        Float32,
        Float64,
        DataObject,
    };

    void AllocatedFrom(vtkGPUContext* context);

    vtkGPUContext* Context{};
    tph::semaphore Semaphore{};
    std::uint64_t Epoch{};
    //std::variant<vtkSmartPointer<vtkDataObject>, std::uint64_t, std::int64_t, float, double> Result;

protected:
    vtkGPUFuture();
    ~vtkGPUFuture() override;

private:
    vtkGPUFuture(const vtkGPUFuture&) = delete;
    void operator=(const vtkGPUFuture&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
