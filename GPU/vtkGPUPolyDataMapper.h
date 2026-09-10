// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#ifndef vtkGPUPolyDataMapper_h
#define vtkGPUPolyDataMapper_h

#include "vtkGPUPOCModule.h"
#include "vtkPolyDataMapper.h"

VTK_ABI_NAMESPACE_BEGIN

class VTKGPUPOC_EXPORT vtkGPUPolyDataMapper : public vtkPolyDataMapper
{
public:
    vtkTypeMacro(vtkGPUPolyDataMapper, vtkPolyDataMapper);
    static vtkGPUPolyDataMapper* New();

    void RenderPiece(vtkRenderer* ren, vtkActor* act) override;
    void ReleaseGraphicsResources(vtkWindow* win) override;

protected:
    vtkGPUPolyDataMapper();
    ~vtkGPUPolyDataMapper() override;

private:
    vtkGPUPolyDataMapper(const vtkGPUPolyDataMapper&) = delete;
    void operator=(const vtkGPUPolyDataMapper&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
