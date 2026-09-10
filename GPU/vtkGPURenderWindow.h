// SPDX-FileCopyrightText: Copyright (c) Alexy Pellegrini
// SPDX-License-Identifier: BSD-3-Clause
#ifndef vtkGPURenderWindow_h
#define vtkGPURenderWindow_h

#include "vtkRenderWindow.h"
#include "vtkGPUPOCModule.h" // For export macro

#include <tephra/surface.hpp>

VTK_ABI_NAMESPACE_BEGIN

class vtkGPUContext;
class vtkDataObject;

/**
 * @class vtkGPURenderWindow
 * @brief None.
 */
class VTKGPUPOC_EXPORT vtkGPURenderWindow : public vtkRenderWindow
{
public:
    vtkTypeMacro(vtkGPURenderWindow, vtkRenderWindow);
    static vtkGPURenderWindow* New();

    void SetGPUContext(vtkGPUContext* context);
    vtkGPUContext* GetGPUContext() const;

    void Initialize() override;
    void Finalize() override;

    void Start() override;
    void End() override;

    void Render() override;
    void StereoMidpoint() override;
    void Frame() override;

protected:
    vtkGPURenderWindow();
    ~vtkGPURenderWindow() override;

private:
    vtkGPURenderWindow(const vtkGPURenderWindow&) = delete;
    void operator=(const vtkGPURenderWindow&) = delete;

    void CreateSurface();

    vtkSmartPointer<vtkGPUContext> Context;
    tph::surface Surface{};
};

VTK_ABI_NAMESPACE_END
#endif
