#include "vtkRHIDevice.h"

#include "vtkRHIBuffer.h"
#include "vtkRHICommandPool.h"
#include "vtkRHIDescriptorPool.h"
#include "vtkRHIDescriptorSet.h"
#include "vtkRHIDescriptorSetLayout.h"
#include "vtkRHIInstance.h"
#include "vtkRHIPipeline.h"
#include "vtkRHIPipelineLayout.h"
#include "vtkRHISampler.h"
#include "vtkRHIShader.h"
#include "vtkRHISurface.h"
#include "vtkRHISwapchain.h"
#include "vtkRHITexture.h"
#include "vtkRHITimelineSemaphore.h"
#include "vtkObjectFactory.h"

vtkStandardNewMacro(vtkRHIDevice)

vtkRHIDevice::vtkRHIDevice() = default;
vtkRHIDevice::~vtkRHIDevice() = default;
