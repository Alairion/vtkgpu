#include "vtkRHIDescriptorSet.h"

#include "vtkRHIDevice.h"
#include "vtkObjectFactory.h"

vtkStandardNewMacro(vtkRHIDescriptorSet)

vtkRHIDescriptorSet::vtkRHIDescriptorSet() = default;
vtkRHIDescriptorSet::~vtkRHIDescriptorSet() = default;

void vtkRHIDescriptorSet::Write(const vtkRHIDescriptorWrite& write)
{
    this->Impl->Write(std::span<const vtkRHIDescriptorWrite>{ &write, 1 });
}

void vtkRHIDescriptorSet::WriteBuffer(std::uint32_t binding, vtkRHIDescriptorType type, vtkRHIBuffer* buffer,
    std::uint64_t offset, std::uint64_t size)
{
    vtkRHIDescriptorWrite write;
    write.Binding = binding;
    write.Type = type;
    write.Buffer = buffer;
    write.BufferOffset = offset;
    write.BufferSize = size;
    this->Write(write);
}

void vtkRHIDescriptorSet::WriteTexture(
    std::uint32_t binding, vtkRHIDescriptorType type, vtkRHISampler* sampler, vtkRHITextureView* view)
{
    vtkRHIDescriptorWrite write;
    write.Binding = binding;
    write.Type = type;
    write.Sampler = sampler;
    write.TextureView = view;
    this->Write(write);
}
