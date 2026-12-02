vtk_module_add_module(VTKGPU::RHI
  CLASSES
    vtkRHIBuffer
    vtkRHICommandBuffer
    vtkRHICommandPool
    vtkRHIDescriptorPool
    vtkRHIDescriptorSet
    vtkRHIDescriptorSetLayout
    vtkRHIDevice
    vtkRHIInstance
    vtkRHIPipeline
    vtkRHIPipelineLayout
    vtkRHIRenderTarget
    vtkRHISampler
    vtkRHIShader
    vtkRHISwapchain
    vtkRHITexture
    vtkRHITimelineSemaphore
  HEADERS
    vtkRHITypes.h
    vtkRHIBackend.h
  SOURCES
    vtkRHIBackend.cxx
)

if(VTK_GPU_ENABLE_VULKAN)
    vtk_module_sources(VTKGPU::RHI PRIVATE
        Vulkan/vtkVulkanInstance.h
        Vulkan/vtkVulkanInstance.cxx
        Vulkan/vtkVulkanPhysicalDevice.h
        Vulkan/vtkVulkanPhysicalDevice.cxx
        Vulkan/vtkVulkanDevice.h
        Vulkan/vtkVulkanDevice.cxx
    )
    vtk_module_definitions(VTKGPU::RHI PRIVATE VTK_GPU_ENABLE_VULKAN=1)
    vtk_module_link(VTKGPU::RHI PRIVATE Tephra)
endif()

target_compile_features(vtkGPURHI PUBLIC cxx_std_20)