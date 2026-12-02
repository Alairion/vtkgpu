#include "vtkRHIDevice.h"

#include "vtkRHIBuffer.h"
#include "vtkRHICommandPool.h"
#include "vtkRHIDescriptorPool.h"
#include "vtkRHIDescriptorSet.h"
#include "vtkRHIDescriptorSetLayout.h"
#include "vtkRHIInstance.h"
#include "vtkRHIPipeline.h"
#include "vtkRHIPipelineCache.h"
#include "vtkRHIPipelineLayout.h"
#include "vtkRHISampler.h"
#include "vtkRHIShader.h"
#include "vtkRHISurface.h"
#include "vtkRHISwapchain.h"
#include "vtkRHITexture.h"
#include "vtkRHITextureView.h"
#include "vtkRHITimelineSemaphore.h"
#include "vtkObjectFactory.h"

#include <cassert>
#include <span>

vtkStandardNewMacro(vtkRHIDevice)

vtkRHIDevice::vtkRHIDevice() = default;
vtkRHIDevice::~vtkRHIDevice() = default;

void vtkRHIDevice::Initialize(vtkRHIInstance* instance)
{
    assert(this->Impl == nullptr);
    assert(instance != nullptr);
    assert(instance->GetImpl() != nullptr);

    this->Instance = instance;
    this->Impl.reset(instance->GetImpl()->CreateDevice(surface));
    assert(this->Impl != nullptr);
}

void vtkRHIDevice::WaitIdle()
{
    this->Impl->WaitIdle();
}

void vtkRHIDevice::Submit(const vtkRHISubmitInfo& info)
{
    this->Impl->Submit(std::span<const vtkRHISubmitInfo>{ &info, 1 });
}

vtkRHIBuffer* vtkRHIDevice::CreateBuffer(std::uint64_t size, vtkRHIBufferUsage usage, vtkRHIMemoryHint hints)
{
    auto* buffer = vtkRHIBuffer::New();
    buffer->Device = this;
    buffer->Size = size;
    buffer->Impl.reset(this->Impl->CreateBuffer(size, usage, hints));
    return buffer;
}

vtkRHITexture* vtkRHIDevice::CreateTexture(
    std::uint32_t width, std::uint32_t height, vtkRHITextureFormat format, vtkRHITextureUsage usage)
{
    auto* texture = vtkRHITexture::New();
    texture->Device = this;
    texture->Width = width;
    texture->Height = height;
    texture->Format = format;
    texture->Usage = usage;
    texture->Impl.reset(this->Impl->CreateTexture(width, height, format, usage));

    auto* view = vtkRHITextureView::New();
    view->Device = this;
    view->Impl.reset(this->Impl->CreateTextureView(texture));
    texture->View = vtk::TakeSmartPointer(view);
    return texture;
}

vtkRHISampler* vtkRHIDevice::CreateSampler()
{
    auto* sampler = vtkRHISampler::New();
    sampler->Device = this;
    sampler->Impl.reset(this->Impl->CreateSampler());
    return sampler;
}

vtkRHIShader* vtkRHIDevice::CreateShader(vtkRHIShaderStage stage, std::span<const std::uint8_t> data)
{
    auto* shader = vtkRHIShader::New();
    shader->Device = this;
    shader->Stage = stage;
    shader->Impl.reset(this->Impl->CreateShader(stage, data));
    return shader;
}

vtkRHIShader* vtkRHIDevice::CreateShader(vtkRHIShaderStage stage, const std::filesystem::path& file)
{
    auto* shader = vtkRHIShader::New();
    shader->Device = this;
    shader->Stage = stage;
    shader->Impl.reset(this->Impl->CreateShader(stage, file));
    return shader;
}

vtkRHIDescriptorSetLayout* vtkRHIDevice::CreateDescriptorSetLayout(
    std::span<const vtkRHIDescriptorSetLayoutBinding> bindings)
{
    auto* layout = vtkRHIDescriptorSetLayout::New();
    layout->Device = this;
    layout->Impl.reset(this->Impl->CreateDescriptorSetLayout(bindings));
    return layout;
}

vtkRHIDescriptorPool* vtkRHIDevice::CreateDescriptorPool(
    std::span<const vtkRHIDescriptorPoolSize> sizes, std::uint32_t maxSets)
{
    auto* pool = vtkRHIDescriptorPool::New();
    pool->Device = this;
    pool->Impl.reset(this->Impl->CreateDescriptorPool(sizes, maxSets));
    return pool;
}

vtkRHIDescriptorSet* vtkRHIDevice::CreateDescriptorSet(
    vtkRHIDescriptorPool* pool, vtkRHIDescriptorSetLayout* layout)
{
    auto* set = vtkRHIDescriptorSet::New();
    set->Device = this;
    set->Impl.reset(this->Impl->CreateDescriptorSet(pool, layout));
    return set;
}

vtkRHIPipelineLayout* vtkRHIDevice::CreatePipelineLayout(
    std::span<vtkRHIDescriptorSetLayout*> layouts, std::span<const vtkRHIPushConstantRange> pushConstants)
{
    auto* layout = vtkRHIPipelineLayout::New();
    layout->Device = this;
    layout->Impl.reset(this->Impl->CreatePipelineLayout(layouts, pushConstants));
    return layout;
}

vtkRHIPipeline* vtkRHIDevice::CreateGraphicsPipeline(
    const vtkRHIGraphicsPipelineInfo& info, vtkRHIPipelineLayout* layout, vtkRHIPipelineCache* cache)
{
    auto* pipeline = vtkRHIPipeline::New();
    pipeline->Device = this;
    pipeline->Type = vtkRHIPipelineType::Graphics;
    pipeline->Impl.reset(this->Impl->CreateGraphicsPipeline(info, layout, cache));
    return pipeline;
}

vtkRHIPipeline* vtkRHIDevice::CreateComputePipeline(
    const vtkRHIComputePipelineInfo& info, vtkRHIPipelineLayout* layout, vtkRHIPipelineCache* cache)
{
    auto* pipeline = vtkRHIPipeline::New();
    pipeline->Device = this;
    pipeline->Type = vtkRHIPipelineType::Compute;
    pipeline->Impl.reset(this->Impl->CreateComputePipeline(info, layout, cache));
    return pipeline;
}

vtkRHITimelineSemaphore* vtkRHIDevice::CreateTimelineSemaphore(std::uint64_t initialValue)
{
    auto* semaphore = vtkRHITimelineSemaphore::New();
    semaphore->Device = this;
    semaphore->Impl.reset(this->Impl->CreateTimelineSemaphore(initialValue));
    return semaphore;
}

vtkRHISwapchain* vtkRHIDevice::CreateSwapchain(vtkRHISurface* surface, std::uint32_t width, std::uint32_t height,
    vtkRHITextureFormat format, std::uint32_t imageCount)
{
    auto* swapchain = vtkRHISwapchain::New();
    swapchain->Device = this;
    swapchain->Impl.reset(this->Impl->CreateSwapchain(surface, width, height, format, imageCount));
    return swapchain;
}

vtkRHICommandPool* vtkRHIDevice::CreateCommandPool()
{
    auto* pool = vtkRHICommandPool::New();
    pool->Device = this;
    pool->Impl.reset(this->Impl->CreateCommandPool());
    return pool;
}
