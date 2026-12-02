#ifndef vtkRHICommandBuffer_h
#define vtkRHICommandBuffer_h

#include "vtkGPURHIModule.h"
#include "vtkObjectBase.h"
#include "vtkRHIBackend.h"
#include "vtkRHIDevice.h"
#include "vtkRHITypes.h"
#include "vtkSetGet.h"
#include "vtkSmartPointer.h"

#include <cstdint>
#include <memory>
#include <span>

VTK_ABI_NAMESPACE_BEGIN

class vtkRHIDevice;
class vtkRHIPipeline;
class vtkRHIPipelineLayout;
class vtkRHIDescriptorSet;
class vtkRHIRenderTarget;
class vtkRHIBuffer;

class VTKGPURHI_EXPORT vtkRHICommandBuffer : public vtkObjectBase
{
public:
    vtkBaseTypeMacro(vtkRHICommandBuffer, vtkObjectBase);
    static vtkRHICommandBuffer* New();

    void Begin() { this->Impl->Begin(); }
    void BeginRendering(vtkRHIRenderTarget* target) { this->Impl->BeginRendering(target); }
    void EndRendering() { this->Impl->EndRendering(); }
    void End() { this->Impl->End(); }

    void BindPipeline(vtkRHIPipeline* pipeline) { this->Impl->BindPipeline(pipeline); }
    void BindDescriptorSet(std::uint32_t index, vtkRHIDescriptorSet* set, vtkRHIPipelineLayout* layout,
        vtkRHIPipelineType bindPoint = vtkRHIPipelineType::Graphics)
    {
        this->Impl->BindDescriptorSet(index, set, layout, bindPoint);
    }
    void PushDescriptorSet(std::uint32_t index, std::span<const vtkRHIDescriptorWrite> writes,
        vtkRHIPipelineLayout* layout, vtkRHIPipelineType bindPoint = vtkRHIPipelineType::Graphics)
    {
        this->Impl->PushDescriptorSet(index, writes, layout, bindPoint);
    }
    void BindVertexBuffer(vtkRHIBuffer* buffer, std::uint64_t offset = 0)
    {
        this->Impl->BindVertexBuffer(buffer, offset);
    }
    void BindIndexBuffer(vtkRHIBuffer* buffer, std::uint64_t offset, vtkRHIIndexType type)
    {
        this->Impl->BindIndexBuffer(buffer, offset, type);
    }
    void PushConstants(vtkRHIPipelineLayout* layout, vtkRHIStage stages, std::uint32_t offset,
        std::uint32_t size, const void* data)
    {
        this->Impl->PushConstants(layout, stages, offset, size, data);
    }
    void SetViewport(const vtkRHIViewport& viewport) { this->Impl->SetViewport(viewport); }
    void SetScissor(const vtkRHIScissor& scissor) { this->Impl->SetScissor(scissor); }
    void Draw(std::uint32_t vertexCount, std::uint32_t instanceCount = 1, std::uint32_t firstVertex = 0,
        std::uint32_t firstInstance = 0)
    {
        this->Impl->Draw(vertexCount, instanceCount, firstVertex, firstInstance);
    }
    void DrawIndexed(std::uint32_t indexCount, std::uint32_t instanceCount = 1, std::uint32_t firstIndex = 0,
        std::int32_t vertexOffset = 0, std::uint32_t firstInstance = 0)
    {
        this->Impl->DrawIndexed(indexCount, instanceCount, firstIndex, vertexOffset, firstInstance);
    }
    void DrawIndirect(vtkRHIBuffer* buffer, std::uint64_t offset, std::uint32_t drawCount, std::uint32_t stride)
    {
        this->Impl->DrawIndirect(buffer, offset, drawCount, stride);
    }
    void DrawIndexedIndirect(vtkRHIBuffer* buffer, std::uint64_t offset, std::uint32_t drawCount,
        std::uint32_t stride)
    {
        this->Impl->DrawIndexedIndirect(buffer, offset, drawCount, stride);
    }
    void DrawMeshTasks(std::uint32_t groupCountX, std::uint32_t groupCountY = 1, std::uint32_t groupCountZ = 1)
    {
        this->Impl->DrawMeshTasks(groupCountX, groupCountY, groupCountZ);
    }
    void Dispatch(std::uint32_t groupCountX, std::uint32_t groupCountY = 1, std::uint32_t groupCountZ = 1)
    {
        this->Impl->Dispatch(groupCountX, groupCountY, groupCountZ);
    }
    void PipelineBarrier(vtkRHIStage srcStage, vtkRHIResourceAccess srcAccess,
        vtkRHIStage destStage, vtkRHIResourceAccess destAccess)
    {
        this->Impl->PipelineBarrier(srcStage, srcAccess, destStage, destAccess);
    }
    void CopyBuffer(vtkRHIBuffer* src, vtkRHIBuffer* dest, const vtkRHIBufferCopy& region)
    {
        this->Impl->CopyBuffer(src, dest, region);
    }
    void UpdateBuffer(vtkRHIBuffer* buffer, std::uint64_t offset, std::uint64_t size, const void* data)
    {
        this->Impl->UpdateBuffer(buffer, offset, size, data);
    }
    void FillBuffer(vtkRHIBuffer* buffer, std::uint64_t offset, std::uint64_t size, std::uint32_t value)
    {
        this->Impl->FillBuffer(buffer, offset, size, value);
    }
    void Execute(vtkRHICommandBuffer* secondary) { this->Impl->Execute(secondary); }

    vtkRHIDevice* GetDevice() const { return this->Device; }
    vtkRHICommandBufferImpl* GetImpl() const { return this->Impl.get(); }

    std::unique_ptr<vtkRHICommandBufferImpl> Impl;
    vtkSmartPointer<vtkRHIDevice> Device;

protected:
    vtkRHICommandBuffer();
    ~vtkRHICommandBuffer() override;

private:
    vtkRHICommandBuffer(const vtkRHICommandBuffer&) = delete;
    void operator=(const vtkRHICommandBuffer&) = delete;
};

VTK_ABI_NAMESPACE_END
#endif
