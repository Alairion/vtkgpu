#ifndef vtkRHITypes_h
#define vtkRHITypes_h

#include "vtkSetGet.h"

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <type_traits>
#include <variant>
#include <vector>

VTK_ABI_NAMESPACE_BEGIN

class vtkRHIShader;
class vtkRHIBuffer;
class vtkRHISampler;
class vtkRHITexture;
class vtkRHITextureView;
class vtkRHICommandBuffer;
class vtkRHITimelineSemaphore;

enum class vtkRHIBackend : std::uint32_t
{
  Auto,
  Vulkan,
};

// Queues category. Always one of each when possible. Only Generic is guarenteed to be supported.
enum class vtkRHIQueue : std::uint32_t
{
  Graphics,
  Transfer,
  Compute,
  // RayTracing,
  // VideoDecode,
  // VideoEncore,
  Count
};

// Both access and shader stages in vulkan terms
enum class vtkRHIStage : std::uint32_t
{
  None = 0x00,
  Vertex = 0x01,
  Fragment = 0x02,
  Compute = 0x04,
  Transfer = 0x08, // only value not available for shaders
  // TiledFragment = 0x10,
  // TesselationControl = 0x20,
  // TesselationEvaluation = 0x40,
  // Task = 0x80,
  // Mesh = 0x100,
};

enum class vtkRHIResourceAccess : std::uint32_t
{
  None = 0x00,
  Buffer = 0x01,              // Buffers accessed by Shaders
  Texture = 0x02,             // Textures accessed by Shaders
  General = Buffer | Texture, // Memory objects
  Indirect = 0x04,            // Indirect draw/dispatch argument buffers
  Attachment = 0x08,          // Render targets, depth buffers, input attachments
  Transfer = 0x10,            // Copy operations, used for queue ownership transfers
};

enum class vtkRHIBufferUsage : std::uint32_t
{
  None = 0x00,
  Geometry = 0x01, // vertex + geometry
  Uniform = 0x02,
  Storage = 0x04,
  Indirect = 0x08,
  DeviceAddress = 0x10,
  TransferSource = 0x20,
  TransferDestination = 0x20,
  HostVisible = 0x40,
};

enum class vtkRHITextureUsage : std::uint32_t
{
  None = 0x00, // All images can be transfered.
  Sampled = 0x01,
  Attachment = 0x02, // Color, depth-stentil or input attanchments
  Storage = 0x08,
  // Transient = 0x10 // todo: i'm pretty sure this could be implicit somehow?
};

enum class vtkRHITextureFormat : std::uint32_t
{
  Undefined, // Used to represent unused textures in some APIs
  R8Unorm,
  R8G8B8A8Unorm,
  R8G8B8A8Srgb,
  B8G8R8A8Unorm,
  B8G8R8A8Srgb,
  D16Unorm,
  D32SFloat,
  D24UnormS8Uint,
  D32SFloatS8Uint,
};

enum class vtkRHITextureAspect : std::uint32_t
{
  Auto,        // Will access all aspects based on texture format
  DepthOnly,   // Only access depth, not stencil
  StencilOnly, // Only access stencil, not depth
};

enum class vtkRHITextureLayout : std::uint32_t
{
  Undefined,    // Content can be erase
  General,      // Storage
  Sampled,      // Read only sampled access
  Attachment,   // Color and depth-stencil
  TransferSrc,  // Mostly used for queue ownership handling
  TransferDest, // Mostly used for queue ownership handling
  Present,      // Required for swapchain presentations
};

enum class vtkRHIPrimitiveTopology : std::uint32_t
{
  Point,
  Line,
  LineStrip,
  Triangle,
  TriangleStrip,
  TriangleFan,
  LineWithAdjacency,
  LineStripWithAdjacency,
  TriangleWithAdjacency,
  TriangleStripWithAdjacency,
  Patch,
};

enum class vtkRHIPolygonMode : std::uint32_t
{
  Fill,
  Line,
  Point,
};

enum class vtkRHICullMode : std::uint32_t
{
  None = 0x00,
  Front = 0x01,
  Back = 0x02,
};

enum class vtkRHIFrontFace : std::uint32_t
{
  CounterClockwise,
  Clockwise,
};

enum class vtkRHICompareOp : std::uint32_t
{
  Never,
  Less,
  Equal,
  LessOrEqual,
  Greater,
  NotEqual,
  GreaterOrEqual,
  Always,
};

enum class vtkRHIStencilOp : std::uint32_t
{
  Keep,
  Zero,
  Replace,
  IncrementAndClamp,
  DecrementAndClamp,
  Invert,
  IncrementAndWrap,
  DecrementAndWrap,
};

enum class vtkRHILogicOp : std::uint32_t
{
  Clear,
  And,
  AndReverse,
  Copy,
  AndInverted,
  NoOp,
  Xor,
  Or,
  Nor,
  Equivalent,
  Invert,
  OrReverse,
  CopyInverted,
  OrInverted,
  Nand,
  Set,
};

enum class vtkRHIBlendFactor : std::uint32_t
{
  Zero,
  One,
  SrcColor,
  OneMinusSrcColor,
  DestColor,
  OneMinusDestColor,
  SrcAlpha,
  OneMinusSrcAlpha,
  DestAlpha,
  OneMinusDestAlpha,
  ConstantColor,
  OneMinusConstantColor,
  ConstantAlpha,
  OneMinusConstantAlpha,
  SrcAlphaSaturate,
};

enum class vtkRHIBlendOp : std::uint32_t
{
  Add,
  Subtract,
  ReverseSubtract,
  Min,
  Max,
};

enum class vtkRHIColorComponent : std::uint32_t
{
  None = 0x00,
  R = 0x01,
  G = 0x02,
  B = 0x04,
  A = 0x08,
  All = R | G | B | A,
};

enum class vtkRHIDynamicState : std::uint32_t
{
  Viewport,
  Scissor,
  LineWidth,
  DepthBias,
  BlendConstants,
  DepthBounds,
  StencilCompareMask,
  StencilWriteMask,
  StencilReference,
};

enum class vtkRHIDescriptorType : std::uint32_t
{
  Sampler,
  CombinedImageSampler,
  SampledImage,
  StorageImage,
  UniformTexelBuffer,
  StorageTexelBuffer,
  UniformBuffer,
  StorageBuffer,
  UniformBufferDynamic,
  StorageBufferDynamic,
  InputAttachment,
};

enum class vtkRHIVertexInputRate : std::uint32_t
{
  Vertex,
  Instance,
};

enum class vtkRHIVertexFormat : std::uint32_t
{
  UInt32,
  SInt32,
  Float32,
  Float64,
  Vec2Float32,
  Vec3Float32,
  Vec4Float32,
};

enum class vtkRHIIndexType : std::uint32_t
{
  UInt16,
  UInt32,
};

enum class vtkRHIAttachmentLoadOp : std::uint32_t
{
  Load,
  Clear,
  DontCare,
};

enum class vtkRHIAttachmentStoreOp : std::uint32_t
{
  Store,
  DontCare,
};

enum class vtkRHIDependencyFlags : std::uint32_t
{
  None,
  ByRegion,
};

enum class vtkRHIPipelineType : std::uint32_t
{
  Graphics,
  Compute,
};

enum class vtkRHICommandBufferLevel : std::uint32_t
{
  Primary,
  Secondary,
};

enum class vtkRHISwapchainStatus : std::uint32_t
{
  Valid,
  Suboptimal,
  OutOfDate,
  SurfaceLost,
  NotReady,
};

enum class vtkRHISurfacePlatform : std::uint32_t
{
  Win32,
  Xlib,
  Wayland,
  Metal,
};

struct vtkRHIViewport
{
  float X{};
  float Y{};
  float Width{};
  float Height{};
  float MinDepth{};
  float MaxDepth{ 1.0f };
};

struct vtkRHIScissor
{
  std::int32_t X{};
  std::int32_t Y{};
  std::uint32_t Width{};
  std::uint32_t Height{};
};

struct vtkRHIClearColorValue
{
  float Red{};
  float Green{};
  float Blue{};
  float Alpha{ 1.0f };
};

struct vtkRHIClearDepthStencilValue
{
  float Depth{ 1.0f };
  std::uint32_t Stencil{};
};

using vtkRHIClearValue = std::variant<vtkRHIClearColorValue, vtkRHIClearDepthStencilValue>;

struct vtkRHITextureSubresourceRange
{
  std::uint32_t BaseMipLevel{};
  std::uint32_t MipLevelCount{ 1 };
  std::uint32_t BaseArrayLayer{};
  std::uint32_t ArrayLayerCount{ 1 };
  vtkRHITextureAspect Aspect{ vtkRHITextureAspect::Auto };
};

struct vtkRHIMemoryBarrier
{
  vtkRHIResourceAccess SrcAccess{};
  vtkRHIResourceAccess DestAccess{};
};

struct vtkRHIBufferCopy
{
  std::uint64_t SrcOffset{};
  std::uint64_t DestOffset{};
  std::uint64_t Size{};
};

struct vtkRHIDescriptorSetLayoutBinding
{
  vtkRHIStage Stages{};
  std::uint32_t Binding{};
  vtkRHIDescriptorType Type{};
  std::uint32_t Count{ 1 };
};

struct vtkRHIDescriptorPoolSize
{
  vtkRHIDescriptorType Type{};
  std::uint32_t Count{ 1 };
};

struct vtkRHIPushConstantRange
{
  vtkRHIStage Stages{};
  std::uint32_t Offset{};
  std::uint32_t Size{};
};

struct vtkRHIVertexInputBinding
{
  std::uint32_t Binding{};
  std::uint32_t Stride{};
  vtkRHIVertexInputRate InputRate{ vtkRHIVertexInputRate::Vertex };
};

struct vtkRHIVertexInputAttribute
{
  std::uint32_t Location{};
  std::uint32_t Binding{};
  vtkRHIVertexFormat Format{};
  std::uint32_t Offset{};
};

struct vtkRHISurfaceInfo
{
  vtkRHISurfacePlatform Platform{ vtkRHISurfacePlatform::Win32 };
  void* InstanceHandle{};
  void* WindowHandle{};
};

static constexpr std::uint32_t vtkRHIUnusedAttachment{ 0xFFFFFFFFu };
static constexpr std::uint32_t vtkRHIExternalSubpass{ 0xFFFFFFFFu };
static constexpr std::uint64_t vtkRHIWholeSize{ 0xFFFFFFFFFFFFFFFFull };

struct vtkRHIPipelineShaderStage
{
  vtkRHIShader* Shader{};
  std::string Name{ "main" };
};

struct vtkRHIPipelineVertexInput
{
  std::vector<vtkRHIVertexInputBinding> Bindings;
  std::vector<vtkRHIVertexInputAttribute> Attributes;
};

struct vtkRHIPipelineInputAssembly
{
  vtkRHIPrimitiveTopology Topology{ vtkRHIPrimitiveTopology::Triangle };
  bool PrimitiveRestart{ false };
};

struct vtkRHIPipelineViewport
{
  std::vector<vtkRHIViewport> Viewports;
  std::vector<vtkRHIScissor> Scissors;
};

struct vtkRHIPipelineRasterization
{
  vtkRHIPolygonMode PolygonMode{ vtkRHIPolygonMode::Fill };
  vtkRHICullMode CullMode{ vtkRHICullMode::None };
  vtkRHIFrontFace FrontFace{ vtkRHIFrontFace::CounterClockwise };
  float LineWidth{ 1.0f };
  bool DepthClamp{ false };
  bool RasterizerDiscard{ false };
  bool DepthBias{ false };
  float DepthBiasConstantFactor{};
  float DepthBiasClamp{};
  float DepthBiasSlopeFactor{};
};

struct vtkRHIPipelineMultisample
{
  std::uint32_t SampleCount{ 1 };
  bool AlphaToCoverage{ false };
  bool AlphaToOne{ false };
};

struct vtkRHIStencilOpDescription
{
  vtkRHIStencilOp FailOp{ vtkRHIStencilOp::Keep };
  vtkRHIStencilOp PassOp{ vtkRHIStencilOp::Keep };
  vtkRHIStencilOp DepthFailOp{ vtkRHIStencilOp::Keep };
  vtkRHICompareOp CompareOp{ vtkRHICompareOp::Never };
  std::uint32_t CompareMask{};
  std::uint32_t WriteMask{};
  std::uint32_t Reference{};
};

struct vtkRHIPipelineDepthStencil
{
  bool DepthTest{ false };
  bool DepthWrite{ false };
  bool StencilTest{ false };
  vtkRHICompareOp DepthCompareOp{ vtkRHICompareOp::Less };
  vtkRHIStencilOpDescription Front;
  vtkRHIStencilOpDescription Back;
};

struct vtkRHIPipelineColorBlendAttachment
{
  bool Blend{ true };
  vtkRHIBlendFactor SrcColorBlendFactor{ vtkRHIBlendFactor::SrcAlpha };
  vtkRHIBlendFactor DestColorBlendFactor{ vtkRHIBlendFactor::OneMinusSrcAlpha };
  vtkRHIBlendOp ColorBlendOp{ vtkRHIBlendOp::Add };
  vtkRHIBlendFactor SrcAlphaBlendFactor{ vtkRHIBlendFactor::SrcAlpha };
  vtkRHIBlendFactor DestAlphaBlendFactor{ vtkRHIBlendFactor::OneMinusSrcAlpha };
  vtkRHIBlendOp AlphaBlendOp{ vtkRHIBlendOp::Add };
  vtkRHIColorComponent ColorWriteMask{ vtkRHIColorComponent::All };
};

struct vtkRHIPipelineColorBlend
{
  bool LogicOpEnable{ false };
  vtkRHILogicOp LogicOp{ vtkRHILogicOp::Set };
  std::vector<vtkRHIPipelineColorBlendAttachment> Attachments;
  std::array<float, 4> BlendConstants{};
};

struct vtkRHIPipelineRendering
{
  std::vector<vtkRHITextureFormat> ColorFormats;
  vtkRHITextureFormat DepthFormat{ vtkRHITextureFormat::Undefined };
  vtkRHITextureFormat StencilFormat{ vtkRHITextureFormat::Undefined };
  std::uint32_t ViewMask{};
};

struct vtkRHIGraphicsPipelineInfo
{
  std::vector<vtkRHIPipelineShaderStage> Stages;
  vtkRHIPipelineVertexInput VertexInput;
  vtkRHIPipelineInputAssembly InputAssembly;
  std::uint32_t PatchControlPoints{};
  vtkRHIPipelineViewport Viewport;
  vtkRHIPipelineRasterization Rasterization;
  vtkRHIPipelineMultisample Multisample;
  vtkRHIPipelineDepthStencil DepthStencil;
  vtkRHIPipelineColorBlend ColorBlend;
  std::vector<vtkRHIDynamicState> DynamicStates;
  vtkRHIPipelineRendering Rendering;
};

struct vtkRHIComputePipelineInfo
{
  vtkRHIPipelineShaderStage Stage;
};

struct vtkRHIRenderingAttachmentInfo
{
  std::uint32_t AttachmentIndex{};
  vtkRHITextureLayout Layout{ vtkRHITextureLayout::Attachment };
  vtkRHIAttachmentLoadOp LoadOp{ vtkRHIAttachmentLoadOp::Clear };
  vtkRHIAttachmentStoreOp StoreOp{ vtkRHIAttachmentStoreOp::Store };
  vtkRHIClearColorValue ClearColor{};
  vtkRHIClearDepthStencilValue ClearDepthStencil{};
  bool IsDepthStencil{ false };
};

struct vtkRHIRenderTargetInfo
{
  std::vector<vtkRHIRenderingAttachmentInfo> ColorAttachments;
  std::optional<vtkRHIRenderingAttachmentInfo> DepthStencilAttachment;
  std::uint32_t Width{};
  std::uint32_t Height{};
  std::uint32_t ViewMask{};
  std::uint32_t LayerCount{ 1 };
};

struct vtkRHIDescriptorWrite
{
  std::uint32_t Binding{};
  std::uint32_t ArrayIndex{};
  vtkRHIDescriptorType Type{ vtkRHIDescriptorType::UniformBuffer };
  vtkRHIBuffer* Buffer{};
  std::uint64_t BufferOffset{};
  std::uint64_t BufferSize{ vtkRHIWholeSize };
  vtkRHISampler* Sampler{};
  vtkRHITexture* Texture{};
};

struct vtkRHISemaphoreSubmitInfo
{
  vtkRHITimelineSemaphore* Semaphore{};
  std::uint64_t Value{};
  vtkRHIStage Stage{ };
};

struct vtkRHISubmitInfo
{
  std::vector<vtkRHISemaphoreSubmitInfo> WaitSemaphores;
  std::vector<vtkRHISemaphoreSubmitInfo> SignalSemaphores;
  std::vector<vtkRHICommandBuffer*> CommandBuffers;
};

#define VTK_RHI_DECLARE_FLAG_OPERATORS(EnumType)                                                   \
  constexpr EnumType operator|(EnumType lhs, EnumType rhs) noexcept                                \
  {                                                                                                \
    using T = std::underlying_type_t<EnumType>;                                                    \
    return static_cast<EnumType>(static_cast<T>(lhs) | static_cast<T>(rhs));                       \
  }                                                                                                \
  constexpr EnumType operator&(EnumType lhs, EnumType rhs) noexcept                                \
  {                                                                                                \
    using T = std::underlying_type_t<EnumType>;                                                    \
    return static_cast<EnumType>(static_cast<T>(lhs) & static_cast<T>(rhs));                       \
  }                                                                                                \

VTK_RHI_DECLARE_FLAG_OPERATORS(vtkRHIStage)
VTK_RHI_DECLARE_FLAG_OPERATORS(vtkRHIResourceAccess)
VTK_RHI_DECLARE_FLAG_OPERATORS(vtkRHIBufferUsage)
VTK_RHI_DECLARE_FLAG_OPERATORS(vtkRHITextureUsage)
VTK_RHI_DECLARE_FLAG_OPERATORS(vtkRHITextureAspect)
VTK_RHI_DECLARE_FLAG_OPERATORS(vtkRHICullMode)
VTK_RHI_DECLARE_FLAG_OPERATORS(vtkRHIColorComponent)
VTK_RHI_DECLARE_FLAG_OPERATORS(vtkRHIDependencyFlags)

#undef VTK_RHI_DECLARE_FLAG_OPERATORS

VTK_ABI_NAMESPACE_END

#endif
