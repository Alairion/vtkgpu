// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#ifndef vtkGPULight_h
#define vtkGPULight_h

#include "vtkGPUPOCModule.h"
#include "vtkLight.h"

VTK_ABI_NAMESPACE_BEGIN

class VTKGPUPOC_EXPORT vtkGPULight : public vtkLight
{
public:
    vtkTypeMacro(vtkGPULight, vtkLight);
    static vtkGPULight* New();

    void Render(vtkRenderer* ren, int light_index) override;

protected:
    vtkGPULight();
    ~vtkGPULight() override;

private:
    vtkGPULight(const vtkGPULight&) = delete;
    void operator=(const vtkGPULight&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
