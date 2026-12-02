// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#ifndef vtkGPUFuture_h
#define vtkGPUFuture_h

#include "vtkGPUPOCModule.h"
#include "vtkObjectBase.h"
#include "vtkSetGet.h"
#include "vtkSmartPointer.h"

#include <cstdint>

VTK_ABI_NAMESPACE_BEGIN

class vtkRHIDevice;
class vtkRHITimelineSemaphore;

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

    void Initialize(vtkRHIDevice* device);

    vtkRHIDevice* Device{};
    vtkSmartPointer<vtkRHITimelineSemaphore> Semaphore;
    std::uint64_t Epoch{};

protected:
    vtkGPUFuture();
    ~vtkGPUFuture() override;

private:
    vtkGPUFuture(const vtkGPUFuture&) = delete;
    void operator=(const vtkGPUFuture&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
