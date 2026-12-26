#pragma once

#include "grlib.h"

#include "mm/Atomic.h"
#include "mm/HashMap.h"
#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/IntrusiveList.h"
#include "mm/Lock.h"
#include "mm/PtrSingleton.h"
#include "mm/Semaphore.h"

MM_NAMESPACE(grlib)

enum CompiledProgramState : uint8
{
	CompiledProgramState_None,
	CompiledProgramState_CompileQueued,
	CompiledProgramState_CompileQueuedBoost,
	CompiledProgramState_Compiling,
	CompiledProgramState_Compiled,
	CompiledProgramState_Ready,
	CompiledProgramState_Error,
};

struct CompiledShaderProgram
{
	MM_INTRUSIVE_LIST_OBJ(grlib::CompiledShaderProgram);
	uint16 RefCount = 0;
	mm::Atomic<grlib::CompiledProgramState> State;
	VkShaderEXT ShadersVk[grlib::ShaderStage_COUNT] = {};
	uint8 UniformBlockMap[grlib::UNIFORM_BLOCK_MAX] = {};
	uint8 StorageBufferMap[grlib::STORAGE_BUFFER_MAX] = {};
	uint8 TextureMap[grlib::TEXTURE_MAX] = {};
	uint8 ImageMap[grlib::IMAGE_MAX] = {};
	uint8 PushDataSize = 0;
	const grlib::bin::ShaderProgram* BinProgram = nullptr;
	const void* BinControlData = nullptr;
	const void* BinProgramData = nullptr;
	mm::Str64 CacheKey;
};

enum ShaderCompilerMode : uint8
{
	ShaderCompilerMode_OnDemand,
	ShaderCompilerMode_Cache,
	ShaderCompilerMode_PreloadBinary,
	ShaderCompilerMode_PreloadAll,
};

enum ShaderCompilerFormat : uint8
{
	ShaderCompilerFormat_Binary,
	ShaderCompilerFormat_SpirV,
};

using ShaderCompilerEnumCallback = void (*)(const char* InPath, grlib::ShaderCompilerFormat InFormat, mm::Vector<mm::Str256>& InFiles);
using ShaderCompilerReadCallback = void* (*)(const char* InPath, grlib::ShaderCompilerFormat InFormat, mm::MemHandle InMemHandle);
using ShaderCompilerWriteCallback = void (*)(const char* InPath, const void* InData, uint32 InSize);

struct ShaderCompilerParams
{
	uint32 ThreadCount = 4;
	grlib::ShaderCompilerMode Mode = grlib::ShaderCompilerMode_OnDemand;
	grlib::ShaderCompilerEnumCallback CacheEnumCallback = nullptr;
	grlib::ShaderCompilerReadCallback CacheReadCallback = nullptr;
	grlib::ShaderCompilerWriteCallback CacheWriteCallback = nullptr;
};

class ShaderCompiler : public mm::PtrSingleton<grlib::ShaderCompiler>
{
public:
	ShaderCompiler();
	virtual ~ShaderCompiler() override;
	void Initialize(const grlib::ShaderCompilerParams& InParams);
	void Finalize();
	void ThreadEntry();
	grlib::CompiledShaderProgram* Request(const grlib::bin::ShaderProgram* InBinProgram, const void* InBinControlData, const void* InBinProgramData);
	void Release(grlib::CompiledShaderProgram* InCompiledProgram, const grlib::bin::ShaderProgram* InBinProgram);
	void Wait(grlib::CompiledShaderProgram* InCompiledProgram, grlib::CompiledProgramState InState = grlib::CompiledProgramState_Compiled);
	void Boost(grlib::CompiledShaderProgram* InCompiledProgram);
	void Compile(grlib::CompiledShaderProgram* InCompiledProgram);
	bool CompileFromCache(grlib::CompiledShaderProgram* InCompiledProgram, grlib::ShaderCompilerFormat InFormat);
	void SaveToBinaryCache(grlib::CompiledShaderProgram* InCompiledProgram);
	void Free(grlib::CompiledShaderProgram* InCompiledProgram);

private:
	grlib::ShaderCompilerParams Params;
	bool bExit = false;
	mm::Semaphore CompileSemaphore;
	mm::IntrusiveList<grlib::CompiledShaderProgram> CompileQueue;
	mm::Lock CompileQueueLock;
	mm::InlineVector<mm::Thread*, 32> Threads;
	mm::HashMap<const char*, grlib::CompiledShaderProgram*> CachedPrograms;
};

MM_NAMESPACE_END()
