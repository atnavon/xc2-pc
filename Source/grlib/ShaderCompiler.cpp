#include "ShaderCompiler.h"

#include "Debug.h"
#include "Device.h"
#include "PipelineVk.h"
#include "ShaderBinary.h"

#include "mm/AutoFreePtr.h"
#include "mm/PackedBufferBuilder.h"
#include "mm/Thread.h"
#include "mm/Threading.h"
#include "mm/Vector.h"

#include <Volk/volk.h>

constexpr uint64 FNV1a(uint64 InHash, const uint8* InBuffer, uint64 InSize)
{
	static constexpr uint64 Prime = 0x100000001B3;

	for (uint64 i = 0; i < InSize; ++i)
	{
		InHash = (InHash ^ (uint64)InBuffer[i]) * Prime;
	}

	return InHash;
}

template <typename TType>
constexpr uint64 FNV1a(uint64 InHash, const TType& InValue)
{
	struct Bytes
	{
		uint8 Data[sizeof(TType)];
	};

	return FNV1a(InHash, mm::BitCast<Bytes>(InValue).Data, sizeof(InValue));
}

static uint64 HashProgram(const grlib::bin::ShaderProgram* InBinProgram, const void* InBinControlData, const void* InBinProgramData)
{
	static constexpr uint32 KeyVersion = 1;

	uint64 Hash = FNV1a(0xCBF29CE484222325, KeyVersion);

	for (uint32 i = 0; i < InBinProgram->StageCount; ++i)
	{
		const grlib::bin::ShaderProgramStage* BinStage = mm::Mem::Offset<grlib::bin::ShaderProgramStage>(InBinProgram, InBinProgram->StagesOffset, i);
		const uint8* BinStageProgramData = mm::Mem::Offset<uint8>(InBinProgramData, BinStage->ProgramDataOffset);
		const uint8* BinStageControlData = mm::Mem::Offset<uint8>(InBinControlData, BinStage->ControlDataOffset);

		Hash = FNV1a(Hash, BinStage->Type);
		Hash = FNV1a(Hash, BinStage->ProgramDataSize);
		Hash = FNV1a(Hash, BinStageProgramData, BinStage->ProgramDataSize);
		Hash = FNV1a(Hash, BinStage->ControlDataSize);
		Hash = FNV1a(Hash, BinStageControlData, BinStage->ControlDataSize);
	}

	return Hash;
}

static constexpr const char* CacheBasePath = "vk/";

#define SHADER_CACHE_SPIRV_MAGIC 'CMPS'
#define SHADER_CACHE_BINARY_MAGIC 'CMPB'
#define SHADER_CACHE_SPIRV_VERSION 3
#define SHADER_CACHE_BINARY_VERSION 4

struct BindingData
{
	uint8 UniformBlocks[grlib::UNIFORM_BLOCK_MAX];
	uint8 StorageBuffers[grlib::STORAGE_BUFFER_MAX];
	uint8 Textures[grlib::TEXTURE_MAX];
	uint8 Images[grlib::IMAGE_MAX];
	uint8 PushDataSize;
};

grlib::ShaderCompiler::ShaderCompiler()
{
}

grlib::ShaderCompiler::~ShaderCompiler()
{
	Finalize();
}

void grlib::ShaderCompiler::Initialize(const grlib::ShaderCompilerParams& InParams)
{
	Params = InParams;

	CachedPrograms.Initialize(grlib::Mem_System);

	if (mm::OneOf(InParams.Mode, grlib::ShaderCompilerMode_PreloadBinary, grlib::ShaderCompilerMode_PreloadAll))
	{
		mm::Vector<mm::Str256> Files;

		Files.Initialize(grlib::Mem_Temp);

		if (InParams.Mode == grlib::ShaderCompilerMode_PreloadAll)
		{
			Params.CacheEnumCallback(CacheBasePath, grlib::ShaderCompilerFormat_SpirV, Files);
		}
		else
		{
			Params.CacheEnumCallback(CacheBasePath, grlib::ShaderCompilerFormat_Binary, Files);
		}

		for (const mm::Str256& File : Files)
		{
			if (not CachedPrograms.Contains(File))
			{
				grlib::CompiledShaderProgram* CompiledProgram = mm::New<grlib::CompiledShaderProgram>(MM_TAG_ALLOC(grlib::Mem_Shader));

				CompiledProgram->RefCount = 0;
				CompiledProgram->CacheKey = File;
				CompiledProgram->State = grlib::CompiledProgramState_CompileQueued;

				CachedPrograms[CompiledProgram->CacheKey] = CompiledProgram;

				CompileQueue.Add(CompiledProgram);
			}
		}

		CompileSemaphore.Notify(CompileQueue.GetSize());
	}

	for (uint32 i = 0; i < InParams.ThreadCount; ++i)
	{
		Threads.Add(mm::Thread::Create(grlib::Mem_System, mm::Str32::Format("Shader compiler %d", i), true, mm::ThreadCallback(this, &grlib::ShaderCompiler::ThreadEntry), 0, mm::CPU(), mm::ThreadPriority_Normal));
	}
}

void grlib::ShaderCompiler::Finalize()
{
	bExit = true;
	CompileSemaphore.Notify(Threads.GetSize());

	for (uint32 i = 0; i < Threads.GetSize(); ++i)
	{
		Threads[i]->Join();

		mm::SafeRelease(Threads[i]);
	}

	for (auto& Pair : CachedPrograms)
	{
		MM_ASSERT(not Pair.Value->RefCount);

		Free(Pair.Value);
	}

	CachedPrograms.Finalize();
}

void grlib::ShaderCompiler::ThreadEntry()
{
	while (not bExit)
	{
		CompileSemaphore.Wait();
		CompileQueueLock.Enter();

		grlib::CompiledShaderProgram* CompiledProgram = CompileQueue.PopFront();

		CompileQueueLock.Leave();

		if (CompiledProgram)
		{
			Compile(CompiledProgram);
		}
	}
}

grlib::CompiledShaderProgram* grlib::ShaderCompiler::Request(const grlib::bin::ShaderProgram* InBinProgram, const void* InBinControlData, const void* InBinProgramData)
{
	uint64 Hash = HashProgram(InBinProgram, InBinControlData, InBinProgramData);
	mm::Str256 CacheKey = CacheBasePath;

	CacheKey.AppendFormat("%016llx", Hash);

	grlib::CompiledShaderProgram* CompiledProgram = CachedPrograms.FindRef(CacheKey);

	if (not CompiledProgram)
	{
		CompiledProgram = mm::New<grlib::CompiledShaderProgram>(MM_TAG_ALLOC(grlib::Mem_Shader));

		CompiledProgram->RefCount = 1;
		CompiledProgram->CacheKey = CacheKey;
		CompiledProgram->State = grlib::CompiledProgramState_CompileQueued;
		CompiledProgram->BinProgram = InBinProgram;
		CompiledProgram->BinControlData = InBinControlData;
		CompiledProgram->BinProgramData = InBinProgramData;

		CompileQueueLock.Enter();
		CompileQueue.Add(CompiledProgram);
		CompileQueueLock.Leave();
		CompileSemaphore.Notify();

		CachedPrograms[CompiledProgram->CacheKey] = CompiledProgram;

		return CompiledProgram;
	}
	else
	{
		CompiledProgram->RefCount++;
	}

	return CompiledProgram;
}

void grlib::ShaderCompiler::Release(grlib::CompiledShaderProgram* InCompiledProgram, const grlib::bin::ShaderProgram* InBinProgram)
{
	InCompiledProgram->RefCount--;

	if (not InCompiledProgram->RefCount and Params.Mode == grlib::ShaderCompilerMode_OnDemand)
	{
		if (InCompiledProgram->BinProgram == InBinProgram)
		{
			Wait(InCompiledProgram);
		}

		CachedPrograms.Remove(InCompiledProgram->CacheKey);

		Free(InCompiledProgram);
	}
}

void grlib::ShaderCompiler::Wait(grlib::CompiledShaderProgram* InCompiledProgram, grlib::CompiledProgramState InState)
{
	if (InCompiledProgram->State < InState)
	{
		CompileQueueLock.Enter();

		if (CompileQueue.Remove(InCompiledProgram))
		{
			CompileQueue.AddFront(InCompiledProgram);
		}

		CompileQueueLock.Leave();

		while (InCompiledProgram->State < InState)
		{
			mm::Threading::Spin();
		}
	}
}

void grlib::ShaderCompiler::Boost(grlib::CompiledShaderProgram* InCompiledProgram)
{
	if (InCompiledProgram->State == grlib::CompiledProgramState_CompileQueued)
	{
		CompileQueueLock.Enter();

		if (CompileQueue.Remove(InCompiledProgram))
		{
			InCompiledProgram->State = grlib::CompiledProgramState_CompileQueuedBoost;

			CompileQueue.AddFront(InCompiledProgram);
		}

		CompileQueueLock.Leave();
	}
}

void grlib::ShaderCompiler::Compile(grlib::CompiledShaderProgram* InCompiledProgram)
{
	InCompiledProgram->State = grlib::CompiledProgramState_Compiling;

	bool bCompiled = false;
	bool bBinaryCache = false;

	if (not grlib::Debug::IsNsightConnected())
	{
		if (CompileFromCache(InCompiledProgram, grlib::ShaderCompilerFormat_Binary))
		{
			bCompiled = true;
			bBinaryCache = true;
		}
	}

	if (not bCompiled and CompileFromCache(InCompiledProgram, grlib::ShaderCompilerFormat_SpirV))
	{
		bCompiled = true;
	}

	InCompiledProgram->BinProgram = nullptr;
	InCompiledProgram->BinControlData = nullptr;
	InCompiledProgram->BinProgramData = nullptr;

	if (bCompiled)
	{
		InCompiledProgram->State = grlib::CompiledProgramState_Compiled;

		for (uint32 i = 0; i < grlib::ShaderStage_COUNT; ++i)
		{
			if (InCompiledProgram->ShadersVk[i])
			{
				grlib::Debug::SetObjectName(VK_OBJECT_TYPE_SHADER_EXT, InCompiledProgram->ShadersVk[i], InCompiledProgram->CacheKey);
			}
		}

		if (not bBinaryCache)
		{
			SaveToBinaryCache(InCompiledProgram);
		}

		InCompiledProgram->State = grlib::CompiledProgramState_Ready;
	}
	else
	{
		if (InCompiledProgram->RefCount)
		{
			mm::Log::Error("ShaderProgram", "Failed to load shader cache entry %s", InCompiledProgram->CacheKey);
		}

		InCompiledProgram->State = grlib::CompiledProgramState_Error;
	}
}

bool grlib::ShaderCompiler::CompileFromCache(grlib::CompiledShaderProgram* InCompiledProgram, grlib::ShaderCompilerFormat InFormat)
{
	mm::AutoFreePtr<void> BinCacheData;
	const grlib::bin::ShaderProgram* BinProgram = InCompiledProgram->BinProgram;
	const void* BinControlData = InCompiledProgram->BinControlData;
	const void* BinProgramData = InCompiledProgram->BinProgramData;

	if (InFormat == grlib::ShaderCompilerFormat_Binary or not BinProgram or BinProgram->ProgramDataMagic != SHADER_CACHE_SPIRV_MAGIC)
	{
		BinCacheData = mm::AutoFreePtr(grlib::Mem_Temp, Params.CacheReadCallback(InCompiledProgram->CacheKey, InFormat, grlib::Mem_Temp));

		if (not BinCacheData)
		{
			return false;
		}

		BinProgram = mm::Cast<grlib::bin::ShaderProgram>(BinCacheData.Get());
		BinControlData = mm::Mem::Offset(BinCacheData, BinProgram->CacheControlDataOffset);
		BinProgramData = mm::Mem::Offset(BinCacheData, BinProgram->CacheProgramDataOffset);
	}

	uint32 Magic;
	uint32 Version;

	if (InFormat == grlib::ShaderCompilerFormat_Binary)
	{
		Magic = SHADER_CACHE_BINARY_MAGIC;
		Version = SHADER_CACHE_BINARY_VERSION;
	}
	else
	{
		Magic = SHADER_CACHE_SPIRV_MAGIC;
		Version = SHADER_CACHE_SPIRV_VERSION;
	}

	if (BinProgram->ProgramDataMagic != Magic or BinProgram->ProgramDataVersion != Version)
	{
		return false;
	}

	static constexpr grlib::ShaderStage StageOrder[] =
	{
		grlib::ShaderStage_Vertex,
		grlib::ShaderStage_TessControl,
		grlib::ShaderStage_TessEvaluation,
		grlib::ShaderStage_Geometry,
		grlib::ShaderStage_Fragment,
		grlib::ShaderStage_Compute,
	};

	const grlib::bin::ShaderProgramStage* BinStagesByType[grlib::ShaderStage_COUNT] = {};
	const grlib::bin::ShaderProgramStage* BinSortedStages[grlib::ShaderStage_COUNT] = {};
	uint32 StageCount = 0;

	for (uint32 i = 0; i < BinProgram->StageCount; ++i)
	{
		const grlib::bin::ShaderProgramStage* BinStage = mm::Mem::Offset<grlib::bin::ShaderProgramStage>(BinProgram, BinProgram->StagesOffset, i);

		BinStagesByType[BinStage->Type] = BinStage;
	}

	for (grlib::ShaderStage Stage : StageOrder)
	{
		if (BinStagesByType[Stage])
		{
			BinSortedStages[StageCount] = BinStagesByType[Stage];
			StageCount++;
		}
	}

	uint32 StagesVk[grlib::ShaderStage_COUNT] = {};

	for (uint32 i = 0; i < StageCount; ++i)
	{
		switch (BinSortedStages[i]->Type)
		{
			case grlib::ShaderStage_Vertex:
				StagesVk[i] = VK_SHADER_STAGE_VERTEX_BIT;
				break;
			case grlib::ShaderStage_Fragment:
				StagesVk[i] = VK_SHADER_STAGE_FRAGMENT_BIT;
				break;
			case grlib::ShaderStage_Geometry:
				StagesVk[i] = VK_SHADER_STAGE_GEOMETRY_BIT;
				break;
			case grlib::ShaderStage_TessControl:
				StagesVk[i] = VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT;
				break;
			case grlib::ShaderStage_TessEvaluation:
				StagesVk[i] = VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT;
				break;
			case grlib::ShaderStage_Compute:
				StagesVk[i] = VK_SHADER_STAGE_COMPUTE_BIT;
				break;
		}
	}

	if (InFormat == grlib::ShaderCompilerFormat_Binary)
	{
		const BindingData* BinBindingData = mm::Mem::Offset<BindingData>(BinProgram, BinProgram->CacheBindingDataOffset);

		mm::Mem::Copy(InCompiledProgram->UniformBlockMap, BinBindingData->UniformBlocks);
		mm::Mem::Copy(InCompiledProgram->StorageBufferMap, BinBindingData->StorageBuffers);
		mm::Mem::Copy(InCompiledProgram->TextureMap, BinBindingData->Textures);
		mm::Mem::Copy(InCompiledProgram->ImageMap, BinBindingData->Images);

		InCompiledProgram->PushDataSize = BinBindingData->PushDataSize;
	}
	else
	{
		uint8 PushDataCount = 0;

		mm::Mem::Set(InCompiledProgram->UniformBlockMap, UINT8_MAX);

		for (uint32 i = 0; i < BinProgram->UniformBlockLocationCount; ++i)
		{
			if (*mm::Mem::Offset<int8>(BinProgram, BinProgram->UniformBlockLocationsOffset, i) >= 0)
			{
				InCompiledProgram->UniformBlockMap[i] = PushDataCount;

				PushDataCount += 2;
			}
		}

		mm::Mem::Set(InCompiledProgram->StorageBufferMap, UINT8_MAX);

		for (uint32 i = 0; i < BinProgram->StorageBufferLocationCount; ++i)
		{
			if (*mm::Mem::Offset<int8>(BinProgram, BinProgram->StorageBufferLocationsOffset, i) >= 0)
			{
				InCompiledProgram->StorageBufferMap[i] = PushDataCount;

				PushDataCount += 2;
			}
		}

		mm::Mem::Set(InCompiledProgram->TextureMap, UINT8_MAX);

		for (uint32 i = 0; i < BinProgram->TextureLocationCount; ++i)
		{
			if (*mm::Mem::Offset<int8>(BinProgram, BinProgram->TextureLocationsOffset, i) >= 0)
			{
				InCompiledProgram->TextureMap[i] = PushDataCount;

				PushDataCount += 1;
			}
		}

		mm::Mem::Set(InCompiledProgram->ImageMap, UINT8_MAX);

		for (uint32 i = 0; i < BinProgram->ImageLocationCount; ++i)
		{
			if (*mm::Mem::Offset<int8>(BinProgram, BinProgram->ImageLocationsOffset, i) >= 0)
			{
				InCompiledProgram->ImageMap[(i * 2) + 0] = PushDataCount;
				InCompiledProgram->ImageMap[(i * 2) + 1] = PushDataCount + 1;

				PushDataCount += 2;
			}
		}

		InCompiledProgram->PushDataSize = PushDataCount * sizeof(uint32);
	}

	VkDescriptorSetAndBindingMappingEXT Mappings[grlib::UNIFORM_BLOCK_MAX + grlib::STORAGE_BUFFER_MAX + grlib::TEXTURE_MAX + grlib::IMAGE_MAX] = {};
	uint32 MappingCount = 0;

	for (uint32 i = 0; i < grlib::UNIFORM_BLOCK_MAX; ++i)
	{
		if (InCompiledProgram->UniformBlockMap[i] != UINT8_MAX)
		{
			Mappings[MappingCount].sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_AND_BINDING_MAPPING_EXT;
			Mappings[MappingCount].firstBinding = i;
			Mappings[MappingCount].bindingCount = 1;
			Mappings[MappingCount].resourceMask = VK_SPIRV_RESOURCE_TYPE_UNIFORM_BUFFER_BIT_EXT;
			Mappings[MappingCount].source = VK_DESCRIPTOR_MAPPING_SOURCE_PUSH_ADDRESS_EXT;
			Mappings[MappingCount].sourceData.pushAddressOffset = InCompiledProgram->UniformBlockMap[i] * sizeof(uint32);

			MappingCount++;
		}
	}

	for (uint32 i = 0; i < grlib::STORAGE_BUFFER_MAX; ++i)
	{
		if (InCompiledProgram->StorageBufferMap[i] != UINT8_MAX)
		{
			Mappings[MappingCount].sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_AND_BINDING_MAPPING_EXT;
			Mappings[MappingCount].firstBinding = i;
			Mappings[MappingCount].bindingCount = 1;
			Mappings[MappingCount].resourceMask = VK_SPIRV_RESOURCE_TYPE_READ_WRITE_STORAGE_BUFFER_BIT_EXT;
			Mappings[MappingCount].source = VK_DESCRIPTOR_MAPPING_SOURCE_PUSH_ADDRESS_EXT;
			Mappings[MappingCount].sourceData.pushAddressOffset = InCompiledProgram->StorageBufferMap[i] * sizeof(uint32);

			MappingCount++;
		}
	}

	for (uint32 i = 0; i < grlib::TEXTURE_MAX; ++i)
	{
		if (InCompiledProgram->TextureMap[i] != UINT8_MAX)
		{
			Mappings[MappingCount].sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_AND_BINDING_MAPPING_EXT;
			Mappings[MappingCount].firstBinding = i;
			Mappings[MappingCount].bindingCount = 1;
			Mappings[MappingCount].resourceMask = VK_SPIRV_RESOURCE_TYPE_COMBINED_SAMPLED_IMAGE_BIT_EXT;
			Mappings[MappingCount].source = VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_PUSH_INDEX_EXT;
			Mappings[MappingCount].sourceData.pushIndex.useCombinedImageSamplerIndex = VK_TRUE;
			Mappings[MappingCount].sourceData.pushIndex.pushOffset = InCompiledProgram->TextureMap[i] * sizeof(uint32);
			Mappings[MappingCount].sourceData.pushIndex.heapIndexStride = grlib::PipelineVk::ImageDescriptorSize;
			Mappings[MappingCount].sourceData.pushIndex.samplerPushOffset = InCompiledProgram->TextureMap[i] * sizeof(uint32);
			Mappings[MappingCount].sourceData.pushIndex.samplerHeapIndexStride = grlib::PipelineVk::SamplerDescriptorSize;

			MappingCount++;
		}
	}

	for (uint32 i = 0; i < grlib::IMAGE_MAX; ++i)
	{
		if (InCompiledProgram->ImageMap[i] != UINT8_MAX)
		{
			Mappings[MappingCount].sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_AND_BINDING_MAPPING_EXT;
			Mappings[MappingCount].firstBinding = i;
			Mappings[MappingCount].bindingCount = 1;

			if (mm::Math::Even(i))
			{
				Mappings[MappingCount].resourceMask = VK_SPIRV_RESOURCE_TYPE_READ_ONLY_IMAGE_BIT_EXT;
			}
			else
			{
				Mappings[MappingCount].resourceMask = VK_SPIRV_RESOURCE_TYPE_READ_WRITE_IMAGE_BIT_EXT;
			}

			Mappings[MappingCount].source = VK_DESCRIPTOR_MAPPING_SOURCE_HEAP_WITH_PUSH_INDEX_EXT;
			Mappings[MappingCount].sourceData.pushIndex.pushOffset = InCompiledProgram->ImageMap[i] * sizeof(uint32);
			Mappings[MappingCount].sourceData.pushIndex.heapIndexStride = grlib::PipelineVk::ImageDescriptorSize;

			MappingCount++;
		}
	}

	VkShaderDescriptorSetAndBindingMappingInfoEXT SetAndBindingMappingInfo = {};

	SetAndBindingMappingInfo.sType = VK_STRUCTURE_TYPE_SHADER_DESCRIPTOR_SET_AND_BINDING_MAPPING_INFO_EXT;
	SetAndBindingMappingInfo.pNext = nullptr;
	SetAndBindingMappingInfo.mappingCount = MappingCount;
	SetAndBindingMappingInfo.pMappings = Mappings;

	VkShaderEXT StageShadersVk[grlib::ShaderStage_COUNT] = {};
	VkShaderCreateInfoEXT ShaderCreateInfos[grlib::ShaderStage_COUNT] = {};

	for (uint32 i = 0; i < StageCount; ++i)
	{
		const grlib::bin::ShaderProgramStage* BinStage = BinSortedStages[i];
		const uint32 Size = *mm::Mem::Offset<uint32>(BinControlData, BinStage->ControlDataOffset);

		if (Size == 0)
		{
			return false;
		}

		ShaderCreateInfos[i].sType = VK_STRUCTURE_TYPE_SHADER_CREATE_INFO_EXT;
		ShaderCreateInfos[i].pNext = &SetAndBindingMappingInfo;
		ShaderCreateInfos[i].flags = VK_SHADER_CREATE_DESCRIPTOR_HEAP_BIT_EXT;

		if (BinStage->Type != grlib::ShaderStage_Compute)
		{
			ShaderCreateInfos[i].flags |= VK_SHADER_CREATE_LINK_STAGE_BIT_EXT;
		}

		ShaderCreateInfos[i].stage = VkShaderStageFlagBits(StagesVk[i]);

		if (i != StageCount - 1)
		{
			ShaderCreateInfos[i].nextStage = VkShaderStageFlagBits(StagesVk[i + 1]);
		}

		switch (InFormat)
		{
			case grlib::ShaderCompilerFormat_Binary:
				ShaderCreateInfos[i].codeType = VK_SHADER_CODE_TYPE_BINARY_EXT;
				break;
			case grlib::ShaderCompilerFormat_SpirV:
				ShaderCreateInfos[i].codeType = VK_SHADER_CODE_TYPE_SPIRV_EXT;
				break;
			default:
				MM_UNREACHABLE();
		}

		ShaderCreateInfos[i].codeSize = Size;
		ShaderCreateInfos[i].pCode = mm::Mem::Offset<uint8>(BinProgramData, BinStage->ProgramDataOffset);
		ShaderCreateInfos[i].pName = "main";
	}

	VkResult Result = vkCreateShadersEXT(grlib::PipelineVk::GetDevice(), StageCount, ShaderCreateInfos, nullptr, StageShadersVk);

	if (Result != VK_SUCCESS)
	{
		for (uint32 i = 0; i < StageCount; ++i)
		{
			if (StageShadersVk[i])
			{
				vkDestroyShaderEXT(grlib::PipelineVk::GetDevice(), StageShadersVk[i], nullptr);
			}
		}

		return false;
	}

	for (uint32 i = 0; i < StageCount; ++i)
	{
		InCompiledProgram->ShadersVk[BinSortedStages[i]->Type] = StageShadersVk[i];
	}

	return true;
}

void grlib::ShaderCompiler::SaveToBinaryCache(grlib::CompiledShaderProgram* InCompiledProgram)
{
	if (grlib::Debug::IsNsightConnected())
	{
		return;
	}

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<grlib::bin::ShaderProgram>();

	uint32 StageCount = 0;
	grlib::ShaderStage StageTypes[grlib::ShaderStage_COUNT] = {};
	uint64 StageSizes[grlib::ShaderStage_COUNT] = {};

	for (uint32 i = 0; i < grlib::ShaderStage_COUNT; ++i)
	{
		if (InCompiledProgram->ShadersVk[i])
		{
			StageTypes[StageCount] = grlib::ShaderStage(i);
			StageCount++;
		}
	}

	Builder.Reserve<BindingData>();
	Builder.Reserve<grlib::bin::ShaderProgramStage>(StageCount);
	Builder.Reserve<uint32>(StageCount);

	for (uint32 i = 0; i < StageCount; ++i)
	{
		vkGetShaderBinaryDataEXT(grlib::PipelineVk::GetDevice(), InCompiledProgram->ShadersVk[StageTypes[i]], &StageSizes[i], nullptr);

		Builder.ReserveRaw(StageSizes[i], 16);
	}

	mm::AutoFreePtr BinBufferData(grlib::Mem_Temp, Builder.Allocate(MM_TAG_ALLOC(grlib::Mem_Temp)));
	grlib::bin::ShaderProgram* BinProgram = Builder.Add<grlib::bin::ShaderProgram>();

	BindingData* BinBindingData = Builder.Add<BindingData>();

	BinProgram->CacheBindingDataOffset = mm::Mem::OffsetOf(BinProgram, BinBindingData);

	mm::Mem::Copy(BinBindingData->UniformBlocks, InCompiledProgram->UniformBlockMap);
	mm::Mem::Copy(BinBindingData->StorageBuffers, InCompiledProgram->StorageBufferMap);
	mm::Mem::Copy(BinBindingData->Textures, InCompiledProgram->TextureMap);
	mm::Mem::Copy(BinBindingData->Images, InCompiledProgram->ImageMap);

	BinBindingData->PushDataSize = InCompiledProgram->PushDataSize;

	grlib::bin::ShaderProgramStage* BinStages = Builder.AddMany<grlib::bin::ShaderProgramStage>(StageCount);
	uint32* BinSizes = Builder.AddMany<uint32>(StageCount);

	for (uint32 i = 0; i < StageCount; ++i)
	{
		void* BinProgramData = Builder.AddRaw(StageSizes[i], 16);

		vkGetShaderBinaryDataEXT(grlib::PipelineVk::GetDevice(), InCompiledProgram->ShadersVk[StageTypes[i]], &StageSizes[i], BinProgramData);

		BinStages[i].Type = StageTypes[i];
		BinStages[i].ProgramDataOffset = mm::Mem::OffsetOf(BinProgram, BinProgramData);
		BinStages[i].ProgramDataSize = StageSizes[i];
		BinStages[i].ControlDataOffset = mm::Mem::OffsetOf(BinProgram, &BinSizes[i]);
		BinStages[i].ControlDataSize = sizeof(uint32);

		BinSizes[i] = StageSizes[i];
	}

	BinProgram->StagesOffset = mm::Mem::OffsetOf(BinProgram, BinStages);
	BinProgram->StageCount = StageCount;

	for (uint32 i = 0; i < StageCount; ++i)
	{
		BinProgram->ControlDataSize += BinStages[i].ControlDataSize;
		BinProgram->ProgramDataSize += BinStages[i].ProgramDataSize;
	}

	BinProgram->ProgramDataMagic = SHADER_CACHE_BINARY_MAGIC;
	BinProgram->ProgramDataVersion = SHADER_CACHE_BINARY_VERSION;

	Params.CacheWriteCallback(InCompiledProgram->CacheKey, BinBufferData, Builder.GetSize());
}

void grlib::ShaderCompiler::Free(grlib::CompiledShaderProgram* InCompiledProgram)
{
	if (InCompiledProgram->State < grlib::CompiledProgramState_Ready)
	{
		CompileQueueLock.Enter();

		bool bWait = not CompileQueue.Remove(InCompiledProgram);

		CompileQueueLock.Leave();

		if (bWait)
		{
			while (InCompiledProgram->State < grlib::CompiledProgramState_Ready)
			{
				mm::Threading::Yield();
			}
		}
	}

	for (uint32 i = 0; i < grlib::ShaderStage_COUNT; ++i)
	{
		if (InCompiledProgram->ShadersVk[i])
		{
			grlib::PipelineVk::DelayedFree(InCompiledProgram->ShadersVk[i]);

			InCompiledProgram->ShadersVk[i] = nullptr;
		}
	}

	mm::Delete(grlib::Mem_Shader, InCompiledProgram);
}
