// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#ifndef vtkGPURenderer_h
#define vtkGPURenderer_h

#include "vtkGPUPOCModule.h"
#include "vtkRenderer.h"

VTK_ABI_NAMESPACE_BEGIN

class VTKGPUPOC_EXPORT vtkGPURenderer : public vtkRenderer
{
public:
    vtkTypeMacro(vtkGPURenderer, vtkRenderer);
    static vtkGPURenderer* New();

    void DeviceRender() override;
    void Clear() override;
    int UpdateCamera() override;
    int UpdateLights() override;
    int UpdateGeometry(vtkFrameBufferObjectBase* fbo = nullptr) override;

protected:
    vtkGPURenderer();
    ~vtkGPURenderer() override;

private:
    vtkGPURenderer(const vtkGPURenderer&) = delete;
    void operator=(const vtkGPURenderer&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
