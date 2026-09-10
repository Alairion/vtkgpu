// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#ifndef vtkGPUActor_h
#define vtkGPUActor_h

#include "vtkActor.h"
#include "vtkGPUPOCModule.h"

VTK_ABI_NAMESPACE_BEGIN

class VTKGPUPOC_EXPORT vtkGPUActor : public vtkActor
{
public:
    vtkTypeMacro(vtkGPUActor, vtkActor);
    static vtkGPUActor* New();

    void Render(vtkRenderer* ren, vtkMapper* mapper) override;

protected:
    vtkGPUActor();
    ~vtkGPUActor() override;

private:
    vtkGPUActor(const vtkGPUActor&) = delete;
    void operator=(const vtkGPUActor&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
