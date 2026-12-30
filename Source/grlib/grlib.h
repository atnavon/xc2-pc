#pragma once

#include "mm/mm.h"

#include "Common.h"

#ifndef GRLIB_PROFILE
#define GRLIB_PROFILE MM_DEBUG
#endif

#define VK_USE_64_BIT_PTR_DEFINES 1
#define VK_USE_PLATFORM_WIN32_KHR
#define VK_NO_PROTOTYPES
#define VMA_STATIC_VULKAN_FUNCTIONS 1
#define VMA_STATS_STRING_ENABLED 0

#define VK_HANDLE(x) typedef struct x##_T* x;

VK_HANDLE(VkInstance);
VK_HANDLE(VkPhysicalDevice);
VK_HANDLE(VkDevice);
VK_HANDLE(VkQueue);
VK_HANDLE(VkDescriptorPool);
VK_HANDLE(VkDescriptorSet);
VK_HANDLE(VkPipelineLayout);
VK_HANDLE(VkDescriptorSetLayout);
VK_HANDLE(VkCommandPool);
VK_HANDLE(VkCommandBuffer);
VK_HANDLE(VkQueryPool);
VK_HANDLE(VkBuffer);
VK_HANDLE(VkImage);
VK_HANDLE(VkImageView);
VK_HANDLE(VkSampler);
VK_HANDLE(VkSemaphore);
VK_HANDLE(VkFence);
VK_HANDLE(VkSurfaceKHR);
VK_HANDLE(VkSwapchainKHR);
VK_HANDLE(VkShaderEXT);
VK_HANDLE(VkDebugUtilsMessengerEXT);
VK_HANDLE(VmaAllocator);
VK_HANDLE(VmaAllocation);

MM_NAMESPACE(grlib)

inline mm::MemHandle Mem_System;
inline mm::MemHandle Mem_Shader;
inline mm::MemHandle Mem_Temp;

inline uint8 DblNow = 0;
inline uint8 DblPrev = 1;

inline uint8 TriNow = 0;
inline uint8 TriNext = 1;
inline uint8 TriPrev = 2;

MM_NAMESPACE_END()

// FWDECL_START
MM_NAMESPACE(grlib)
enum BlendFactor : uint32;
enum BlendOp : uint32;
enum BorderColor : uint8;
enum BufferAccessFlags : uint32;
enum BufferUsageFlags : uint32;
enum ComparisonFunc : uint32;
enum CompiledProgramState : uint8;
enum CubeFace : uint32;
enum CullMode : uint32;
enum Format : uint32;
enum FrameGenerationMethod : uint8;
enum IndexType : uint32;
enum LogicOp : uint32;
enum OcclusionQueryFlags : uint8;
enum PolygonMode : uint32;
enum PrimitiveType : uint32;
enum ShaderCompilerFormat : uint8;
enum ShaderCompilerMode : uint8;
enum ShaderStage : uint32;
enum StencilOp : uint32;
enum TextureAddress : uint32;
enum TextureMagFilter : uint32;
enum TextureMinFilter : uint32;
enum TextureMixMode : uint32;
enum TextureMixState : uint32;
enum TextureSwizzle : uint8;
enum TextureTarget : uint32;
enum TextureUsageFlags : uint32;
struct CompiledShaderProgram;
struct DeviceParams;
struct GPUScope;
struct PipelineVkBlendEquationState;
struct PipelineVkBufferState;
struct PipelineVkColorTargetsState;
struct PipelineVkColorTargetState;
struct PipelineVkDelayedFree;
struct PipelineVkDepthStencilTargetState;
struct PipelineVkDirtyBitmap;
struct PipelineVkDirtyRenderingBitmap;
struct PipelineVkIndexBufferState;
struct PipelineVkPendingQueryCopy;
struct PipelineVkRectState;
struct PipelineVkState;
struct PipelineVkStencilOpState;
struct PipelineVkVertexAttributeState;
struct PipelineVkVertexBindingState;
struct PipelineVkVertexInputState;
struct ScreenshotInfo;
struct ShaderCompilerParams;
struct VertexFetchInput;
struct Viewport;
class BaseBuffer;
class Buffer1;
class Buffer2;
class Buffer3;
class BufferWriter;
class ColorTarget;
class Debug;
class DepthStencilTarget;
class Device;
class Display;
class ImmediateUniformBlock;
class IndexBuffer;
class InstanceBuffer1;
class InstanceBuffer2;
class OcclusionQuery;
class PipelineVk;
class Sampler;
class Shader;
class ShaderCompiler;
class ShaderProgram;
class ShaderTable;
class State;
class SystemContext;
class Texture;
class TextureReadBuffer;
class UniformUtility;
class VertexBuffer;
class VertexFetch;
template <typename TBufferType> class BufferArray;
using BufferArray1 = grlib::BufferArray<grlib::Buffer1>;
using BufferArray2 = grlib::BufferArray<grlib::Buffer2>;
using BufferArray3 = grlib::BufferArray<grlib::Buffer3>;
MM_NAMESPACE(bin)
enum TextureTarget : uint32;
struct Shader;
struct ShaderBinding;
struct ShaderBuffer;
struct ShaderCategory;
struct ShaderDeclaration;
struct ShaderInfo;
struct ShaderList;
struct ShaderNvnDataInfo;
struct ShaderProgram;
struct ShaderProgramInfo;
struct ShaderProgramStage;
struct ShaderTexture;
struct ShaderValue;
struct Texture;
MM_NAMESPACE_END()
MM_NAMESPACE_END()
// FWDECL_END
