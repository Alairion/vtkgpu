// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#ifndef vtkGPU@NAME@_h
#define vtkGPU@NAME@_h

#include "vtkObjectBase.h"
#include "vtkGPUPOCModule.h" // For export macro

VTK_ABI_NAMESPACE_BEGIN

/**
 * @class vtkGPU@NAME@
 * @brief None.
 */
class VTKGPUPOC_EXPORT vtkGPU@NAME@ : public vtkObjectBase
{
    vtkBaseTypeMacro(vtkGPU@NAME@, vtkObjectBase);
    static vtkGPU@NAME@* New();

protected:
    vtkGPU@NAME@();
    ~vtkGPU@NAME@() override;

private:
    vtkGPU@NAME@(const vtkGPU@NAME@&) = delete;
    void operator=(const vtkGPU@NAME@&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
