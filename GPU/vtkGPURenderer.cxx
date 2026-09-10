// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#include "vtkGPURenderer.h"
#include "vtkObjectFactory.h"
#include "vtkGPURenderWindow.h"

#include <vtkLogger.h>

vtkStandardNewMacro(vtkGPURenderer)

vtkGPURenderer::vtkGPURenderer() = default;

vtkGPURenderer::~vtkGPURenderer() = default;

void vtkGPURenderer::DeviceRender()
{
    auto* window = vtkGPURenderWindow::SafeDownCast(this->GetRenderWindow());
    if(!window)
    {
        vtkLogF(ERROR, "vtkGPURenderer do not have a valid vtkGPURenderWindow.");
        return;
    }

    // 1. Set up render target and viewport dimensions based on GetVTKWindow()
    // 2. Clear target buffers (color, depth, stencil) via Clear()
    // 3. Update view/projection matrices via UpdateCamera()
    // 4. Process scene lighting via UpdateLights()
    // 5. Dispatch drawing commands for scene objects via UpdateGeometry()
    // 6. Finalize frame execution (e.g. resolve multisampling or flush backend pipeline)
}

void vtkGPURenderer::Clear()
{
    // noop?
}

int vtkGPURenderer::UpdateCamera()
{
    // GetActiveCamera() -> compute camera transformation matrices -> gpu
    return 1;
}

int vtkGPURenderer::UpdateLights()
{
    // GetLights() -> gpu
    return 1;
}

int vtkGPURenderer::UpdateGeometry(vtkFrameBufferObjectBase*)
{
    // culling is typically done here, but in 2026 we probably want it to be done on GPU...
    // Opaque Pass: prop->RenderOpaqueGeometry(this)
    // Translucent Pass: Sort back-to-front and prop->RenderTranslucentPolygonalGeometry(this)
    // Volumetric Pass: prop->RenderVolumetricGeometry(this)
    // Overlay Pass: prop->RenderOverlay(this)
    
    return 0; // count of rendered props
}
