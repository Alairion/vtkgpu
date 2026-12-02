#ifndef vtkRHITexture_h
#define vtkRHITexture_h

#include "vtkGPURHIModule.h"
#include "vtkObjectBase.h"
#include "vtkRHIBackend.h"
#include "vtkRHITypes.h"
#include "vtkSetGet.h"
#include "vtkSmartPointer.h"

#include <cstdint>
#include <memory>

VTK_ABI_NAMESPACE_BEGIN

class vtkRHIDevice;
class vtkRHITextureView;

class VTKGPURHI_EXPORT vtkRHITexture : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkRHITexture, vtkObjectBase);
    static vtkRHITexture* New();

    std::uint32_t GetWidth() const { return this->Width; }
    std::uint32_t GetHeight() const { return this->Height; }
    vtkRHITextureFormat GetFormat() const { return this->Format; }
    vtkRHITextureUsage GetUsage() const { return this->Usage; }
    vtkRHIDevice* GetDevice() const { return this->Device; }
    vtkRHITextureImpl* GetImpl() const { return this->Impl.get(); }

    vtkSmartPointer<vtkRHIDevice> Device;
    std::unique_ptr<vtkRHITextureImpl> Impl;
    std::uint32_t Width{};
    std::uint32_t Height{};
    vtkRHITextureFormat Format{ vtkRHITextureFormat::Undefined };
    vtkRHITextureUsage Usage{ vtkRHITextureUsage::None };

protected:
    vtkRHITexture();
    ~vtkRHITexture() override;

private:
    vtkRHITexture(const vtkRHITexture&) = delete;
    void operator=(const vtkRHITexture&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
