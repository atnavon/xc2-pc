#include "ShaderProgram.h"

#include "PipelineVk.h"
#include "ShaderBinary.h"
#include "ShaderCompiler.h"

grlib::ShaderProgram::ShaderProgram()
{
}

grlib::ShaderProgram::~ShaderProgram()
{
	Finalize();
}

void grlib::ShaderProgram::Initialize(const grlib::bin::ShaderProgram* InBinShaderProgram, const void* InBinProgramData, const void* InBinControlData)
{
	Finalize();

	BinShaderProgram = InBinShaderProgram;

	const grlib::bin::ShaderProgramStage* BinStage = mm::Mem::Offset<grlib::bin::ShaderProgramStage>(BinShaderProgram, BinShaderProgram->StagesOffset);

	if (BinStage->Type == grlib::ShaderStage_Compute)
	{
		return;
	}

	CompiledProgram = grlib::ShaderCompiler::Get().Request(InBinShaderProgram, InBinControlData, InBinProgramData);
}

void grlib::ShaderProgram::Finalize()
{
	if (CompiledProgram)
	{
		grlib::ShaderCompiler::Get().Release(CompiledProgram, BinShaderProgram);

		CompiledProgram = nullptr;
	}

	BinShaderProgram = nullptr;
}

const grlib::bin::ShaderBuffer* grlib::ShaderProgram::GetBinUniformBlock(const char* InName)
{
	for (uint32 i = 0; i < BinShaderProgram->UniformBlockCount; ++i)
	{
		const grlib::bin::ShaderBuffer* BinUniformBlock = mm::Mem::Offset<grlib::bin::ShaderBuffer>(BinShaderProgram, BinShaderProgram->UniformBlocksOffset, i);
		const char* BinName = mm::Mem::Offset<char>(BinShaderProgram, BinUniformBlock->NameOffset);

		if (mm::String::Equals(BinName, InName))
		{
			return BinUniformBlock;
		}
	}

	return nullptr;
}

const grlib::bin::ShaderBuffer* grlib::ShaderProgram::GetBinUniformBlock(uint32 InLocation)
{
	if (InLocation >= BinShaderProgram->UniformBlockLocationCount)
	{
		return nullptr;
	}

	const int8* BinIndexPtr = mm::Mem::Offset<int8>(BinShaderProgram, BinShaderProgram->UniformBlockLocationsOffset, InLocation);

	if (*BinIndexPtr < 0)
	{
		return nullptr;
	}

	return mm::Mem::Offset<grlib::bin::ShaderBuffer>(BinShaderProgram, BinShaderProgram->UniformBlocksOffset, *BinIndexPtr);
}

uint32 grlib::ShaderProgram::GetUniformBlockLocation(const char* InName)
{
	if (const grlib::bin::ShaderBuffer* BinUniformBlock = GetBinUniformBlock(InName))
	{
		return BinUniformBlock->Location;
	}

	return NO_INDEX;
}

uint32 grlib::ShaderProgram::GetUniformBlockSize(uint32 InLocation)
{
	if (const grlib::bin::ShaderBuffer* BinUniformBlock = GetBinUniformBlock(InLocation))
	{
		return BinUniformBlock->Size;
	}

	return 0;
}

uint32 grlib::ShaderProgram::GetUniformBlockValueOffset(uint32 InLocation, const char* InValueName)
{
	if (const grlib::bin::ShaderBuffer* BinUniformBlock = GetBinUniformBlock(InLocation))
	{
		for (uint32 i = 0; i < BinUniformBlock->ValueCount; ++i)
		{
			const grlib::bin::ShaderValue* BinValue = mm::Mem::Offset<grlib::bin::ShaderValue>(BinShaderProgram, BinShaderProgram->ValuesOffset, BinUniformBlock->FirstValueIndex + i);
			const char* BinValueName = mm::Mem::Offset<char>(BinShaderProgram, BinValue->NameOffset);

			if (mm::String::Equals(BinValueName, InValueName))
			{
				return BinValue->Offset;
			}
		}
	}

	return NO_INDEX;
}

const grlib::bin::ShaderTexture* grlib::ShaderProgram::GetBinTexture(const char* InName)
{
	for (uint32 i = 0; i < BinShaderProgram->TextureCount; ++i)
	{
		const grlib::bin::ShaderTexture* BinTexture = mm::Mem::Offset<grlib::bin::ShaderTexture>(BinShaderProgram, BinShaderProgram->TexturesOffset, i);
		const char* BinName = mm::Mem::Offset<char>(BinShaderProgram, BinTexture->NameOffset);

		if (mm::String::Equals(BinName, InName))
		{
			return BinTexture;
		}
	}

	return nullptr;
}

uint32 grlib::ShaderProgram::GetTextureLocation(const char* InName)
{
	for (uint32 i = 0; i < BinShaderProgram->TextureCount; ++i)
	{
		const grlib::bin::ShaderTexture* BinTexture = mm::Mem::Offset<grlib::bin::ShaderTexture>(BinShaderProgram, BinShaderProgram->TexturesOffset, i);
		const char* BinName = mm::Mem::Offset<char>(BinShaderProgram, BinTexture->NameOffset);

		if (mm::String::Equals(BinName, InName))
		{
			return BinTexture->Location;
		}
	}

	return NO_INDEX;
}

void grlib::ShaderProgram::BindProgram()
{
	if (not CompiledProgram)
	{
		return;
	}

	grlib::ShaderCompiler::Get().Wait(CompiledProgram);

	grlib::PipelineVk::SetShaders(
		CompiledProgram->ShadersVk,
		CompiledProgram->PushDataSize,
		CompiledProgram->UniformBlockMap,
		CompiledProgram->StorageBufferMap,
		CompiledProgram->TextureMap,
		CompiledProgram->ImageMap);
}

void grlib::ShaderProgram::RequestCompile()
{
	if (CompiledProgram)
	{
		grlib::ShaderCompiler::Get().Boost(CompiledProgram);
	}
}

bool grlib::ShaderProgram::IsCompiled() const
{
	return CompiledProgram and CompiledProgram->State >= grlib::CompiledProgramState_Compiled;
}
