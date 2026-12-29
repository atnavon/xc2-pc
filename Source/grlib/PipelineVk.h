#pragma once

#include "grlib.h"

#include "mm/InlineBitmap.h"
#include "mm/InlineVector.h"
#include "mm/List.h"
#include "mm/Lock.h"

#include <Volk/volk.h>

MM_NAMESPACE(grlib)

static constexpr uint32 VENDOR_ID_NVIDIA = 0x10DE;
static constexpr uint32 VENDOR_ID_AMD = 0x1002;
static constexpr uint32 VK_PUSH_DATA_SIZE = 256;
static constexpr uint32 VK_IMAGE_DESCRIPTOR_MAX = UINT16_MAX;
static constexpr uint32 VK_SAMPLER_DESCRIPTOR_MAX = 1024;

struct PipelineVkColorTargetState
{
	VkImage ImageVk = nullptr;
	VkImageView ImageViewVk = nullptr;
	uint32 Width = 0;
	uint32 Height = 0;
};

struct PipelineVkColorTargetsState
{
	grlib::PipelineVkColorTargetState Targets[grlib::COLOR_TARGET_MAX] = {};
	uint32 TargetCount = 0;
};

struct PipelineVkDepthStencilTargetState
{
	VkImageView DepthImageViewVk = nullptr;
	VkImageView StencilImageViewVk = nullptr;
	uint32 Width = 0;
	uint32 Height = 0;
};

struct PipelineVkIndexBufferState
{
	uint64 Address = 0;
	uint64 Size = 0;
	uint64 AddressFlags = 0;
	VkIndexType IndexTypeVk = VK_INDEX_TYPE_UINT16;
};

struct PipelineVkBufferState
{
	uint64 Address = 0;
	uint64 Size = 0;
	uint64 AddressFlags = 0;
};

struct PipelineVkRectState
{
	mm::Vec2i16 Pos = mm::Vec2i16::Zero;
	mm::Vec2ui16 Size = mm::Vec2ui16::Zero;
};

struct PipelineVkVertexBindingState
{
	uint32 Stride = 0;
	bool bInstanced = false;
};

struct PipelineVkVertexAttributeState
{
	uint32 Location = 0;
	uint32 Binding = 0;
	VkFormat FormatVk = VK_FORMAT_UNDEFINED;
	uint32 Offset = 0;
};

struct PipelineVkVertexInputState
{
	grlib::PipelineVkVertexAttributeState Attributes[grlib::VERTEX_ATTRIBUTE_MAX] = {};
	grlib::PipelineVkVertexBindingState Bindings[grlib::VERTEX_BUFFER_MAX] = {};
	uint32 AttributeCount = 0;
	uint8 BindingsBitmap = 0;
};

struct PipelineVkStencilOpState
{
	VkStencilOp FailOpVk = VK_STENCIL_OP_KEEP;
	VkStencilOp PassOpVk = VK_STENCIL_OP_KEEP;
	VkStencilOp DepthFailOpVk = VK_STENCIL_OP_KEEP;
	VkCompareOp CompareOpVk = VK_COMPARE_OP_ALWAYS;
};

struct PipelineVkBlendEquationState
{
	VkBlendFactor ColorSrcFactorVk = VK_BLEND_FACTOR_ONE;
	VkBlendFactor ColorDstFactorVk = VK_BLEND_FACTOR_ZERO;
	VkBlendOp ColorOpVk = VK_BLEND_OP_ADD;
	VkBlendFactor AlphaSrcFactorVk = VK_BLEND_FACTOR_ONE;
	VkBlendFactor AlphaDstFactorVk = VK_BLEND_FACTOR_ZERO;
	VkBlendOp AlphaOpVk = VK_BLEND_OP_ADD;
};

struct PipelineVkState
{
	grlib::PipelineVkIndexBufferState IndexBuffer;
	grlib::PipelineVkBufferState VertexBuffers[grlib::VERTEX_BUFFER_MAX] = {};
	grlib::PipelineVkVertexInputState VertexInput;
#ifndef SWITCH2_EDITION
	grlib::PipelineVkBufferState StreamOutBuffers[grlib::STREAM_OUT_BUFFER_MAX] = {};
#endif
	uint64 UniformBlockPushValues[grlib::UNIFORM_BLOCK_MAX] = {};
	uint64 StorageBufferPushValues[grlib::STORAGE_BUFFER_MAX] = {};
	uint32 TexturePushValues[grlib::TEXTURE_MAX] = {};
	uint32 ImagePushValues[grlib::IMAGE_MAX] = {};
	VkShaderEXT ShadersVK[grlib::ShaderStage_COUNT] = {};
	uint8 PushDataSize = 0;
	grlib::PipelineVkColorTargetsState ColorTargets;
	grlib::PipelineVkDepthStencilTargetState DepthStencilTarget;
	grlib::PipelineVkRectState ViewportRect;
	grlib::PipelineVkRectState ScissorRect;
	bool bDepthTest = false;
	bool bDepthWrite = false;
	bool bStencilTest = false;
	bool bDepthClamp = false;
	bool bRasterizerDiscard = false;
	bool bLogicOp = false;
	VkCullModeFlags CullModeVk = VK_CULL_MODE_BACK_BIT;
	VkCompareOp DepthCompareOpVk = VK_COMPARE_OP_LESS;
	grlib::PipelineVkStencilOpState StencilOp;
	uint8 StencilReference = 0;
	uint8 StencilCompareMask = 0xFF;
	uint8 StencilWriteMask = 0xFF;
	uint32 ColorWriteBitmap = 0xFFFFFFFFU;
	uint8 BlendBitmap = 0;
	grlib::PipelineVkBlendEquationState BlendEquations[grlib::COLOR_TARGET_MAX] = {};
	VkLogicOp LogicOpVk = VK_LOGIC_OP_COPY;
	float LineWidth = 1;
	VkPolygonMode PolygonModeVk = VK_POLYGON_MODE_FILL;
	VkPrimitiveTopology PrimitiveTopologyVk = VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
};

struct PipelineVkDirtyBitmap
{
	uint32 IndexBuffer : 2;
	uint32 VertexBuffers : 2;
	uint32 VertexInput : 2;
#ifndef SWITCH2_EDITION
	uint32 StreamOutBuffers : 2;
#endif
	uint32 UniformBlocks : 2;
	uint32 StorageBuffers : 2;
	uint32 Textures : 2;
	uint32 Images : 2;
	uint32 Shaders : 2;
	uint32 Viewport : 2;
	uint32 Scissor : 2;
	uint32 DepthTest : 2;
	uint32 DepthWrite : 2;
	uint32 StencilTest : 2;
	uint32 DepthClamp : 2;
	uint32 RasterizerDiscard : 2;
	uint32 CullMode : 2;
	uint32 DepthCompareOp : 2;
	uint32 StencilOp : 2;
	uint32 StencilReference : 2;
	uint32 StencilCompareMask : 2;
	uint32 StencilWriteMask : 2;
	uint32 ColorWrite : 2;
	uint32 BlendEnable : 2;
	uint32 BlendEquations : 2;
	uint32 LogicOp : 2;
	uint32 LineWidth : 2;
	uint32 PolygonMode : 2;
	uint32 PrimitiveTopology : 2;
};

struct PipelineVkDirtyRenderingBitmap
{
	uint32 ColorTargets : 2;
	uint32 DepthStencilTarget : 2;
};

struct PipelineVkPendingQueryCopy
{
	uint32 QueryIndex = 0;
	uint32 Offset = 0;
};

struct PipelineVkDelayedFree
{
	uint32 ObjectTypeVk = 0;
	union
	{
		struct
		{
			VmaAllocation AllocationVk;
		} DeviceMemory;
		struct
		{
			VmaAllocation AllocationVk;
			VkBuffer BufferVk;
		} Buffer;
		struct
		{
			VmaAllocation AllocationVk;
			VkImage ImageVk;
		} Image;
		struct
		{
			VkImageView ImageViewVk;
		} ImageView;
		struct
		{
			VkShaderEXT ShaderVk;
		} Shader;
		struct
		{
			uint32 Index;
			uint32 CustomBorderColorIndex;
			bool bSampler;
		} Descriptor;
	};

	PipelineVkDelayedFree()
	{
	}
};

class PipelineVk : public mm::NoInstance
{
public:
	static inline uint32 VendorId = 0;
	static inline uint32 UniformBlockAlignment = UINT32_MAX;
	static inline uint32 StorageBufferAlignment = UINT32_MAX;
	static inline uint32 ImageDescriptorSize = 0;
	static inline uint32 SamplerDescriptorSize = 0;
	static inline uint32 SparseTexturePageSizesX[grlib::Format_COUNT];
	static inline uint32 SparseTexturePageSizesY[grlib::Format_COUNT];

	static void Initialize(VkInstance InInstanceVk, VkPhysicalDevice InPhysicalDeviceVk, VkDevice InDeviceVk, VmaAllocator InAllocatorVk, uint32 InQueueFamilyIndex, VkQueue InQueueVk);
	static void Finalize();
	static void DelayedFree(VmaAllocation InAllocationVk);
	static void DelayedFree(VkBuffer InBufferVk, VmaAllocation InAllocationVk);
	static void DelayedFree(VkImage InImageVk, VmaAllocation InAllocationVk);
	static void DelayedFree(VkImageView InImageViewVk);
	static void DelayedFree(VkShaderEXT InShaderVk);
	static void FlushDelayedFree(uint32 InListIndex);
	static void FlushQueryCopies();
	static void Begin();
	static void End();
	static void Invalidate();
	static void BeginRendering();
	static void EndRendering();
	static void PushGroup(const char* InName);
	static void PopGroup();
	static void SetMarker(const char* InName);
	static void SetLineWidth(float InWidth);
	static void SetPolygonMode(VkPolygonMode InPolygonModeVk);
	static void SetBlend(bool bInEnable);
	static void SetBlend(uint32 InIndex, bool bInEnable);
	static void SetBlendEquation(VkBlendFactor InColorSrcFactorVk, VkBlendFactor InColorDstFactorVk, VkBlendOp InColorOpVk, VkBlendFactor InAlphaSrcFactorVk, VkBlendFactor InAlphaDstFactorVk, VkBlendOp InAlphaOpVk);
	static void SetBlendEquation(uint32 InIndex, VkBlendFactor InColorSrcFactorVk, VkBlendFactor InColorDstFactorVk, VkBlendOp InColorOpVk, VkBlendFactor InAlphaSrcFactorVk, VkBlendFactor InAlphaDstFactorVk, VkBlendOp InAlphaOpVk);
	static void SetCullMode(VkCullModeFlags InCullModeVk);
	static void SetDepthTest(bool bInEnable);
	static void SetDepthWrite(bool bInEnable);
	static void SetDepthCompareOp(VkCompareOp InCompareOpVk);
	static void SetStencilTest(bool bInEnable);
	static void SetStencilReference(uint8 InValue);
	static void SetStencilCompareMask(uint8 InMask);
	static void SetStencilWriteMask(uint8 InMask);
	static void SetStencilOp(VkStencilOp InDepthPassOpVk, VkStencilOp InDepthFailOpVk, VkStencilOp InFailOpVk, VkCompareOp InCompareOpVk);
	static void SetColorWrite(uint32 InBitmap);
	static void SetColorWrite(bool bInRed, bool bInGreen, bool bInBlue, bool bInAlpha);
	static void SetColorWrite(uint32 InIndex, bool bInRed, bool bInGreen, bool bInBlue, bool bInAlpha);
	static void SetLogicOp(bool bInEnable, VkLogicOp InLogicOpVk);
	static void SetDepthClamp(bool bInEnable);
	static void SetRasterizerDiscard(bool bInEnable);
	static void SetViewport(int32 InX, int32 InY, uint32 InWidth, uint32 InHeight);
	static void SetScissor(int32 InX, int32 InY, uint32 InWidth, uint32 InHeight);
	static void SetIndexBuffer(uint64 InAddress, uint64 InSize, uint64 InAddressFlags, VkIndexType InIndexTypeVk);
	static void SetVertexBuffer(uint32 InIndex, uint64 InAddress, uint64 InSize, uint64 InAddressFlags, uint32 InStride, bool bInInstanced);
	static void SetVertexInput(uint32 InAttributeCount, const uint32* InAttributeLocations, const uint32* InAttributeBindings, const VkFormat* InAttributeFormats, const uint32* InAttributeOffsets, uint8 InBindingsBitmap);
	static void SetUniformBlock(uint32 InIndex, uint64 InAddress);
	static void SetStorageBuffer(uint32 InIndex, uint64 InAddress);
#ifndef SWITCH2_EDITION
	static void SetStreamOutBuffer(uint32 InIndex, uint64 InAddress, uint64 InSize, uint64 InAddressFlags);
#endif
	static void SetTexture(uint32 InIndex, uint32 InDescriptorIndex);
	static void SetSampler(uint32 InIndex, uint32 InDescriptorIndex);
	static void SetImage(uint32 InIndex, uint32 InDescriptorIndex);
	static void SetShaders(const VkShaderEXT(&InShaders)[grlib::ShaderStage_COUNT], uint8 InPushDataSize, uint8(&InPushUniformBlocks)[grlib::UNIFORM_BLOCK_MAX], uint8(&InPushStorageBuffers)[grlib::STORAGE_BUFFER_MAX], uint8(&InPushTextures)[grlib::TEXTURE_MAX], uint8(&InPushImages)[grlib::IMAGE_MAX]);
	static void SetPrimitiveTopology(VkPrimitiveTopology InPrimitiveTopologyVk);
	static void ClearTargets();
	static void SetColorTarget(VkImage InImageVk, VkImageView InImageViewVk, uint32 InWidth, uint32 InHeight);
	static void SetDepthStencilTarget(VkImageView InDepthImageViewVk, VkImageView InStencilImageViewVk, uint32 InWidth, uint32 InHeight);
	static void Barrier(VkPipelineStageFlags2 InSrcStage, VkPipelineStageFlags2 InDstStage);
	static void BarrierByRegion(VkPipelineStageFlags2 InSrcStage, VkPipelineStageFlags2 InDstStage);
	static void BarrierColorRead(VkImage InImageVk, uint32 InLayerCount, uint32 InLevelCount);
	static void BarrierDepthStencilRead(VkImage InImageVk, bool bInDepth, bool bInStencil);
#ifndef SWITCH2_EDITION
	static void BeginStreamOut();
	static void EndStreamOut();
#endif
	static void BeginQuery(uint32 InQueryIndex, bool bInPrecise);
	static void EndQuery(uint32 InQueryIndex);
	static void CopyGpuQueryResult(uint32 InQueryIndex, uint32 InOffset);
	static void CopyCpuQueryResult(uint32 InQueryIndex, uint32 InOffset);
	static void BeginConditionalRendering(uint32 InQueryIndex, uint32 InOffset);
	static void EndConditionalRendering();
	static void SetGpuQueryBufferUniformBlock(uint32 InIndex, uint32 InOffset);
	static uint32 ReadCpuQueryBuffer(uint32 InOffset);
	static void ClearColor(VkImage InImageVk, uint32 InLayerCount, uint32 InLevelCount, const float* InValue);
	static void ClearDepth(VkImage InImageVk, bool bInDepth, float InDepth, bool bInStencil, uint8 InStencil);
	static void Blit(VkCommandBuffer InCommandBufferVk, VkImage InSrcImageVk, uint32 InSrcWidth, uint32 InSrcHeight, VkImage InDstImageVk, uint32 InDstWidth, uint32 InDstHeight);
	static void Draw(uint32 InVertexCount);
	static void DrawInstanced(uint32 InVertexCount, uint32 InInstanceCount);
	static void DrawIndexed(uint32 InFirstIndex, uint32 InIndexCount);
	static void DrawIndexedInstanced(uint32 InFirstIndex, uint32 InIndexCount, uint32 InInstanceCount);
	static VkInstance GetInstance();
	static VkDevice GetDevice();
	static VkPhysicalDevice GetPhysicalDevice();
	static VmaAllocator GetAllocator();
	static uint32 GetGraphicsQueueFamilyIndex();
	static VkQueue GetGraphicsQueue();
	static VkCommandBuffer GetTransferCommandBuffer();
	static VkCommandBuffer GetRenderCommandBuffer();
	static VkCommandBuffer GetTailCommandBuffer();
	static uint32 AllocImageDescriptor(const VkImageViewCreateInfo& InCreateInfo, bool bInStorage);
	static uint32 AllocSamplerDescriptor(const VkSamplerCreateInfo& InCreateInfo);
	static void FreeImageDescriptor(uint32 InDescriptorIndex);
	static void FreeSamplerDescriptor(uint32 InDescriptorIndex, uint32 InCustomBorderColorIndex = NO_INDEX);

private:
	static inline grlib::PipelineVkState State;
	static inline grlib::PipelineVkState BoundState;
	static inline grlib::PipelineVkDirtyBitmap DirtyState;
	static inline grlib::PipelineVkDirtyRenderingBitmap DirtyRenderingState;
	static inline VkInstance InstanceVk = nullptr;
	static inline VkDevice DeviceVk = nullptr;
	static inline VkPhysicalDevice PhysicalDeviceVk = nullptr;
	static inline VmaAllocator AllocatorVk = nullptr;
	static inline uint32 GraphicsQueueFamilyIndex = 0;
	static inline VkQueue GraphicsQueueVk = nullptr;
	static inline VkCommandBuffer TransferCommandBufferVk = nullptr;
	static inline VkCommandBuffer RenderCommandBufferVk = nullptr;
	static inline VkCommandBuffer TailCommandBufferVk = nullptr;
	static inline VkCommandPool TransferCommandPoolsVk[3] = { nullptr, nullptr, nullptr };
	static inline VkCommandPool RenderCommandPoolVk_Dbl[2] = { nullptr, nullptr };
	static inline VkCommandBuffer TransferCommandBuffersVk[3] = { nullptr, nullptr, nullptr };
	static inline VkCommandBuffer RenderCommandBufferVk_Dbl[2] = { nullptr, nullptr };
	static inline VkCommandBuffer TailCommandBufferVk_Dbl[2] = { nullptr, nullptr };
	static inline uint32 TransferCommandBufferIndex = 0;
	static inline VkQueryPool QueryPoolVk = nullptr;
	static inline VmaAllocation GpuQueryBufferAllocationVk = nullptr;
	static inline VmaAllocation CpuQueryBufferAllocationVk = nullptr;
	static inline VkBuffer GpuQueryBufferVk = nullptr;
	static inline VkBuffer CpuQueryBufferVk = nullptr;
	static inline VkDeviceAddress CpuQueryBufferDeviceAddressVk = 0;
	static inline VkDeviceAddress GpuQueryBufferDeviceAddressVk = 0;
	static inline void* CpuQueryBufferAddress = nullptr;
	static inline VmaAllocation ResourceHeapAllocationVk = nullptr;
	static inline VmaAllocation SamplerHeapAllocationVk = nullptr;
	static inline VkBuffer ResourceHeapVk = nullptr;
	static inline VkBuffer SamplerHeapVk = nullptr;
	static inline VkDeviceAddress ResourceHeapDeviceAddressVk = 0;
	static inline VkDeviceAddress SamplerHeapDeviceAddressVk = 0;
	static inline void* ResourceHeapAddress = nullptr;
	static inline void* SamplerHeapAddress = nullptr;
	static inline uint32 ResourceHeapSize = 0;
	static inline uint32 ResourceHeapReservedSize = 0;
	static inline uint32 SamplerHeapSize = 0;
	static inline uint32 SamplerHeapReservedSize = 0;
	static inline mm::InlineBitmap<grlib::VK_IMAGE_DESCRIPTOR_MAX> ImageDescriptorBitmap;
	static inline mm::InlineBitmap<grlib::VK_SAMPLER_DESCRIPTOR_MAX> SamplerDescriptorBitmap;
	static inline mm::InlineVector<grlib::PipelineVkPendingQueryCopy, grlib::GPU_QUERY_MAX> PendingQueryCopies;
	static inline bool bRendering = false;
	static inline uint8 PushData[grlib::VK_PUSH_DATA_SIZE] = {};
	static inline uint8 PushUniformBlocks[grlib::UNIFORM_BLOCK_MAX] = {};
	static inline uint8 PushStorageBuffers[grlib::STORAGE_BUFFER_MAX] = {};
	static inline uint8 PushTextures[grlib::TEXTURE_MAX] = {};
	static inline uint8 PushImages[grlib::IMAGE_MAX] = {};
	static inline mm::List<grlib::PipelineVkDelayedFree> DelayedFreeList_Tri[3];
	static inline mm::Lock DelayedFreeLock_Tri[3];
};

MM_NAMESPACE_END()
