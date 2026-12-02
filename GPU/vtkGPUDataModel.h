// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#ifndef vtkGPUDataObject_h
#define vtkGPUDataObject_h

#include "vtkObjectBase.h"
#include "vtkSetGet.h"
#include "vtkGPUPOCModule.h" // For export macro

VTK_ABI_NAMESPACE_BEGIN

/**
 * @class vtkGPUDataObject
 * @brief None.
 */
class VTKGPUPOC_EXPORT vtkGPUDataObject : public vtkObjectBase
{
    vtkBaseTypeMacro(vtkGPUDataObject, vtkObjectBase);
    static vtkGPUDataObject* New();

protected:
    vtkGPUDataObject();
    ~vtkGPUDataObject() override;

private:
    vtkGPUDataObject(const vtkGPUDataObject&) = delete;
    void operator=(const vtkGPUDataObject&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
