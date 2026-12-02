#ifndef vtkRHIRenderTarget_h
#define vtkRHIRenderTarget_h

#include "vtkGPURHIModule.h"
#include "vtkObjectBase.h"
#include "vtkRHITypes.h"
#include "vtkRHITextureView.h"
#include "vtkSetGet.h"
#include "vtkSmartPointer.h"

#include <cstdint>
#include <vector>

VTK_ABI_NAMESPACE_BEGIN

class vtkRHITextureView;

class VTKGPURHI_EXPORT vtkRHIRenderTarget : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkRHIRenderTarget, vtkObjectBase);
    static vtkRHIRenderTarget* New();

    std::vector<vtkSmartPointer<vtkRHITextureView>> ColorAttachments;
    std::vector<vtkRHIRenderingAttachmentInfo> ColorInfos;
    vtkSmartPointer<vtkRHITextureView> DepthStencilAttachment;
    vtkRHIRenderingAttachmentInfo DepthStencilInfo;
    std::uint32_t Width{};
    std::uint32_t Height{};
    std::uint32_t ViewMask{};
    std::uint32_t LayerCount{ 1 };

protected:
    vtkRHIRenderTarget();
    ~vtkRHIRenderTarget() override;

private:
    vtkRHIRenderTarget(const vtkRHIRenderTarget&) = delete;
    void operator=(const vtkRHIRenderTarget&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
