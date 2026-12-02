#ifndef vtkRHIBackend_h
#define vtkRHIBackend_h

#include "vtkGPURHIModule.h"
#include "vtkObjectBase.h"
#include "vtkSmartPointer.h"
#include "vtkRHITypes.h"

#include <cstdint>
#include <filesystem>
#include <memory>
#include <span>

// Every class here is an abstract class with no member (=interface).
// They only mention "Impl" version of RHI types, both as input and output of functions.

VTK_ABI_NAMESPACE_BEGIN

class VTKGPURHI_EXPORT vtkRHIPhysicalDeviceImpl
{
public:
  virtual ~vtkRHIPhysicalDeviceImpl();

  virtual std::string GetDeviceName() const = 0;
  // etc
};


class VTKGPURHI_EXPORT vtkRHIInstanceImpl
{
public:
    virtual ~vtkRHIInstanceImpl();

    virtual std::size_t GetNumberOfPhysicalDevice() const = 0;
    virtual std::unique_ptr<vtkRHIPhysicalDeviceImpl> CreatePhysicalDevice(std::size_t index) const = 0;
    virtual int GetMajorVersion() const = 0;
    virtual int GetMinorVersion() const = 0;
    virtual int GetPatchVersion() const = 0;
    virtual bool GetDebugEnabled() const = 0;

    virtual std::unique_ptr<vtkRHIDeviceImpl> CreateDevice(const vtkRHIPhysicalDeviceImpl* phydev) const = 0;
};

class VTKGPURHI_EXPORT vtkRHIDeviceImpl
{
public:
  virtual ~vtkRHIDeviceImpl();

  virtual void WaitIdle() = 0;
  /*
  virtual void Submit(std::span<const vtkRHISubmitInfo> submits) = 0;
  virtual vtkRHIBufferImpl* CreateBuffer(std::uint64_t size, vtkRHIBufferUsage usage) = 0;
  virtual vtkRHITextureImpl* CreateTexture(std::uint32_t width, std::uint32_t height,
    vtkRHITextureFormat format, vtkRHITextureUsage usage) = 0;
  virtual vtkRHITextureImpl* CreateTextureView(
    vtkRHITextureImpl* texture, vtkRHITextureFormat format) = 0;
  virtual vtkRHISamplerImpl* CreateSampler() = 0;
  virtual vtkRHIShaderImpl* CreateShader(vtkRHIStage stage, std::span<const std::uint8_t> data) = 0;
  virtual vtkRHIShaderImpl* CreateShader(vtkRHIStage stage, const std::string& file) = 0;
  virtual vtkRHIDescriptorSetLayoutImpl* CreateDescriptorSetLayout(
    std::span<const vtkRHIDescriptorSetLayoutBinding> bindings) = 0;
  virtual vtkRHIDescriptorPoolImpl* CreateDescriptorPool(
    std::span<const vtkRHIDescriptorPoolSize> sizes, std::uint32_t maxSets) = 0;
  virtual vtkRHIDescriptorSetImpl* CreateDescriptorSet(
    vtkRHIDescriptorPoolImpl* pool, vtkRHIDescriptorSetLayoutImpl* layout) = 0;
  virtual vtkRHIPipelineLayoutImpl* CreatePipelineLayout(
    std::span<vtkRHIDescriptorSetLayoutImpl*> layouts,
    std::span<const vtkRHIPushConstantRange> ranges) = 0;
  virtual vtkRHIPipelineImpl* CreateGraphicsPipeline(
    const vtkRHIGraphicsPipelineInfo& info, vtkRHIPipelineLayoutImpl* layout) = 0;
  virtual vtkRHIPipelineImpl* CreateComputePipeline(
    const vtkRHIComputePipelineInfo& info, vtkRHIPipelineLayoutImpl* layout) = 0;
  virtual vtkRHITimelineSemaphoreImpl* CreateTimelineSemaphore(std::uint64_t initialValue) = 0;
  virtual vtkRHISwapchainImpl* CreateSwapchain() = 0;
  virtual vtkRHICommandPoolImpl* CreateCommandPool() = 0; */
};

class VTKGPURHI_EXPORT vtkRHIBufferImpl
{
public:
  virtual ~vtkRHIBufferImpl();
  virtual void* Map() = 0;
  virtual void Unmap() = 0;
  virtual std::uint64_t GetDeviceAddress() const = 0;
};

class VTKGPURHI_EXPORT vtkRHITextureImpl
{
public:
  virtual ~vtkRHITextureImpl();
};

class VTKGPURHI_EXPORT vtkRHISamplerImpl
{
public:
  virtual ~vtkRHISamplerImpl();
};

class VTKGPURHI_EXPORT vtkRHICommandBufferImpl
{
public:
  virtual ~vtkRHICommandBufferImpl();
  virtual void Begin() = 0;
  virtual void End() = 0;
  virtual void BeginRendering() = 0;
  virtual void EndRendering() = 0;
  virtual void BindPipeline(vtkRHIPipelineImpl* pipeline) = 0;
  virtual void BindDescriptorSet(std::uint32_t index, vtkRHIDescriptorSetImpl* set,
    vtkRHIPipelineLayoutImpl* layout, vtkRHIPipelineType bindPoint) = 0;
  virtual void PushDescriptorSet(std::uint32_t index, std::span<const vtkRHIDescriptorWrite> writes,
    vtkRHIPipelineLayoutImpl* layout, vtkRHIPipelineType bindPoint) = 0;
  virtual void BindVertexBuffer(vtkRHIBufferImpl* buffer, std::uint64_t offset) = 0;
  virtual void BindIndexBuffer(
    vtkRHIBufferImpl* buffer, std::uint64_t offset, vtkRHIIndexType type) = 0;
  virtual void PushConstants(vtkRHIPipelineLayoutImpl* layout, vtkRHIStage stages, std::uint32_t offset,
    std::uint32_t size, const void* data) = 0;
  virtual void SetViewport(const vtkRHIViewport& viewport) = 0;
  virtual void SetScissor(const vtkRHIScissor& scissor) = 0;
  virtual void Draw(std::uint32_t vertexCount, std::uint32_t instanceCount,
    std::uint32_t firstVertex, std::uint32_t firstInstance) = 0;
  virtual void DrawIndexed(std::uint32_t indexCount, std::uint32_t instanceCount,
    std::uint32_t firstIndex, std::int32_t vertexOffset, std::uint32_t firstInstance) = 0;
  virtual void DrawIndirect(
    vtkRHIBufferImpl* buffer, std::uint64_t offset, std::uint32_t drawCount, std::uint32_t stride) = 0;
  virtual void DrawIndexedIndirect(
    vtkRHIBufferImpl* buffer, std::uint64_t offset, std::uint32_t drawCount, std::uint32_t stride) = 0;
  virtual void Dispatch(
    std::uint32_t groupCountX, std::uint32_t groupCountY, std::uint32_t groupCountZ) = 0;
  virtual void PipelineBarrier(vtkRHIStage srcStage, vtkRHIResourceAccess srcAccess,
    vtkRHIStage destStage, vtkRHIResourceAccess destAccess) = 0;
  virtual void CopyBuffer(
    vtkRHIBufferImpl* src, vtkRHIBufferImpl* dest, const vtkRHIBufferCopy& region) = 0;
  virtual void UpdateBuffer(
    vtkRHIBufferImpl* buffer, std::uint64_t offset, std::uint64_t size, const void* data) = 0;
  virtual void FillBuffer(
    vtkRHIBufferImpl* buffer, std::uint64_t offset, std::uint64_t size, std::uint32_t value) = 0;
  virtual void Execute(vtkRHICommandBufferImpl* secondary) = 0;
};

class VTKGPURHI_EXPORT vtkRHICommandPoolImpl
{
public:
  virtual ~vtkRHICommandPoolImpl();
  virtual vtkRHICommandBufferImpl* Allocate(vtkRHICommandBufferLevel level) = 0;
  virtual void Reset() = 0;
};

class VTKGPURHI_EXPORT vtkRHIDescriptorPoolImpl
{
public:
  virtual ~vtkRHIDescriptorPoolImpl();
};

class VTKGPURHI_EXPORT vtkRHIDescriptorSetImpl
{
public:
  virtual ~vtkRHIDescriptorSetImpl();
  virtual void Write(std::span<const vtkRHIDescriptorWrite> writes) = 0;
};

class VTKGPURHI_EXPORT vtkRHIDescriptorSetLayoutImpl
{
public:
  virtual ~vtkRHIDescriptorSetLayoutImpl();
};

class VTKGPURHI_EXPORT vtkRHIShaderImpl
{
public:
  virtual ~vtkRHIShaderImpl();
};

class VTKGPURHI_EXPORT vtkRHIPipelineLayoutImpl
{
public:
  virtual ~vtkRHIPipelineLayoutImpl();
};

class VTKGPURHI_EXPORT vtkRHIPipelineImpl
{
public:
  virtual ~vtkRHIPipelineImpl();
};

class VTKGPURHI_EXPORT vtkRHITimelineSemaphoreImpl
{
public:
  virtual ~vtkRHITimelineSemaphoreImpl();
  virtual std::uint64_t GetValue() const = 0;
  virtual void Wait(std::uint64_t value) = 0;
  virtual bool TryWait(std::uint64_t value) = 0;
  virtual void Signal(std::uint64_t value) = 0;
};

class VTKGPURHI_EXPORT vtkRHISwapchainImpl
{
public:
  virtual ~vtkRHISwapchainImpl();
  virtual vtkRHISwapchainStatus Acquire(vtkRHITimelineSemaphore* semaphore) = 0;
  virtual vtkRHISwapchainStatus Present(vtkRHITimelineSemaphore* semaphore) = 0;
  virtual vtkRHITexture* GetCurrentTexture() = 0;
};

VTK_ABI_NAMESPACE_END
#endif
