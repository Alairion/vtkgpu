#ifndef vtkRHIDevice_h
#define vtkRHIDevice_h

#include "vtkGPURHIModule.h"
#include "vtkObjectBase.h"
#include "vtkRHIBackend.h"
#include "vtkRHIInstance.h"
#include "vtkRHITypes.h"
#include "vtkSetGet.h"
#include "vtkSmartPointer.h"

#include <cstdint>
#include <filesystem>
#include <memory>
#include <span>

VTK_ABI_NAMESPACE_BEGIN

class vtkRHIInstance;
class vtkRHISurface;
class vtkRHIBuffer;
class vtkRHITexture;
class vtkRHISampler;
class vtkRHIShader;
class vtkRHIDescriptorSetLayout;
class vtkRHIDescriptorPool;
class vtkRHIDescriptorSet;
class vtkRHIPipelineLayout;
class vtkRHIPipeline;
class vtkRHIPipelineCache;
class vtkRHITimelineSemaphore;
class vtkRHISwapchain;
class vtkRHICommandPool;

class VTKGPURHI_EXPORT vtkRHIDevice : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkRHIDevice, vtkObjectBase);
    // Adopt an existing implementation.
    static vtkRHIDevice* New(std::unique_ptr<vtkRHIDeviceImpl> impl);

    void WaitIdle();
    void Submit(const vtkRHISubmitInfo& info);

    vtkRHIInstance* GetInstance() const { return this->Instance; }
    vtkRHIDeviceImpl* GetImpl() const { return this->Impl.get(); }

    vtkRHIBuffer* CreateBuffer(std::uint64_t size, vtkRHIBufferUsage usage);
    vtkRHITexture* CreateTexture(
      std::uint32_t width, std::uint32_t height, vtkRHITextureFormat format, vtkRHITextureUsage usage);
    vtkRHISampler* CreateSampler();

    vtkRHICommandPool* CreateCommandPool();

    vtkRHIShader* CreateShader(vtkRHIStage stage, const std::uint8_t* data, std::size_t data_size);

    vtkRHIDescriptorSetLayout* CreateDescriptorSetLayout(std::span<const vtkRHIDescriptorSetLayoutBinding> bindings);
    vtkRHIDescriptorPool* CreateDescriptorPool(std::span<const vtkRHIDescriptorPoolSize> sizes, std::uint32_t maxSets);
    vtkRHIDescriptorSet* CreateDescriptorSet(vtkRHIDescriptorPool* pool, vtkRHIDescriptorSetLayout* layout);
    vtkRHIPipelineLayout* CreatePipelineLayout(std::span<vtkRHIDescriptorSetLayout*> layouts,
        std::span<const vtkRHIPushConstantRange> pushConstants);

    vtkRHIPipeline* CreateGraphicsPipeline(const vtkRHIGraphicsPipelineInfo& info, vtkRHIPipelineLayout* layout,
        vtkRHIPipelineCache* cache = nullptr);
    vtkRHIPipeline* CreateComputePipeline(const vtkRHIComputePipelineInfo& info, vtkRHIPipelineLayout* layout,
        vtkRHIPipelineCache* cache = nullptr);

    vtkRHITimelineSemaphore* CreateTimelineSemaphore(std::uint64_t initialValue = 0);
    vtkRHISwapchain* CreateSwapchain(vtkRHISurface* surface, std::uint32_t width, std::uint32_t height,
        vtkRHITextureFormat format = vtkRHITextureFormat::Undefined, std::uint32_t imageCount = 2);

protected:
    vtkRHIDevice();
    ~vtkRHIDevice() override;

private:
    vtkRHIDevice(const vtkRHIDevice&) = delete;
    void operator=(const vtkRHIDevice&) = delete;

    std::unique_ptr<vtkRHIDeviceImpl> Impl;
    vtkRHIInstance* Instance;
};

VTK_ABI_NAMESPACE_END
#endif
