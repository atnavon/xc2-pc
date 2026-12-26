#pragma once

#include "grlib.h"

#include "Shader.h"
#include "ShaderBinary.h"

#include "mm/PackedBufferBuilder.h"

MM_NAMESPACE(grlib)

template <typename TShaderType>
class ShaderList : public mm::NoCopy
{
public:
	~ShaderList()
	{
		Finalize();
	}

	void Initialize(const void* InBinData, uint32 InTag, bool bInDeclarationTable)
	{
		Finalize();

		if (not InBinData)
		{
			return;
		}

		BinShaderList = mm::Cast<grlib::bin::ShaderList>(InBinData);

		if (BinShaderList->Tag != InTag)
		{
			MM_ASSERT(false);

			return;
		}

		ShaderCount = BinShaderList->ShaderCount;
		CategoryCount = BinShaderList->CategoryCount;

		const grlib::bin::ShaderInfo* BinShaderInfos = mm::Mem::Offset<grlib::bin::ShaderInfo>(BinShaderList, BinShaderList->ShaderInfosOffset);

		mm::PackedBufferBuilder WorkBuilder;

		WorkBuilder.Reserve<TShaderType>(ShaderCount);

		for (uint32 i = 0; i < ShaderCount; ++i)
		{
			const grlib::bin::Shader* BinShader = mm::Mem::Offset<grlib::bin::Shader>(BinShaderList, BinShaderList->ShaderSectionOffset + BinShaderInfos[i].Offset);

			grlib::Shader::ReserveWork(WorkBuilder, BinShader, bInDeclarationTable);
		}

		WorkBuffer = WorkBuilder.Allocate(MM_TAG_ALLOC(grlib::Mem_Shader));
		Shaders = WorkBuilder.AddMany<TShaderType>(ShaderCount);

		const void* BinProgramData = mm::Mem::Offset(BinShaderList, BinShaderList->ProgramDataSectionOffset);
		const void* BinControlData = mm::Mem::Offset(BinShaderList, BinShaderList->ControlDataSectionOffset);
		const uint32* BinNameOffsets = mm::Mem::Offset<uint32>(BinShaderList, BinShaderList->NameOffsetsOffset);

		for (uint32 i = 0; i < ShaderCount; ++i)
		{
			const grlib::bin::Shader* BinShader = mm::Mem::Offset<grlib::bin::Shader>(BinShaderList, BinShaderList->ShaderSectionOffset + BinShaderInfos[i].Offset);

			Shaders[i].Initialize(WorkBuilder, BinShader, mm::Mem::Offset<char>(BinShaderList, BinNameOffsets[i]), BinProgramData, BinControlData, bInDeclarationTable);
		}
	}

	void Finalize()
	{
		for (uint32 i = 0; i < ShaderCount; ++i)
		{
			Shaders[i].Finalize();
		}

		Shaders = nullptr;
		ShaderCount = 0;

		mm::SafeFree(grlib::Mem_Shader, WorkBuffer);
	}

	uint32 GetShaderCount() const
	{
		return ShaderCount;
	}

	uint32 GetCategoryCount() const
	{
		return CategoryCount;
	}

	uint32 GetCategoryFirstShaderIndex(uint32 InCategoryIndex) const
	{
		MM_ASSERT(InCategoryIndex < BinShaderList->CategoryCount);

		const grlib::bin::ShaderCategory* BinCategory = mm::Mem::Offset<grlib::bin::ShaderCategory>(BinShaderList, BinShaderList->CategoriesOffset, InCategoryIndex);

		return BinCategory->FirstShaderIndex;
	}

	uint32 GetCategoryShaderCount(uint32 InCategoryIndex) const
	{
		MM_ASSERT(InCategoryIndex < BinShaderList->CategoryCount);

		const grlib::bin::ShaderCategory* BinCategory = mm::Mem::Offset<grlib::bin::ShaderCategory>(BinShaderList, BinShaderList->CategoriesOffset, InCategoryIndex);

		return BinCategory->ShaderCount;
	}

	TShaderType* GetShader(uint32 InIndex) const
	{
		MM_ASSERT(InIndex < ShaderCount);

		return &Shaders[InIndex];
	}

	void RequestCompile()
	{
		if (not bCompileRequested)
		{
			for (uint32 i = 0; i < ShaderCount; ++i)
			{
				Shaders[i].RequestCompile();
			}

			bCompileRequested = true;
		}
	}

	bool IsCompiled() const
	{
		for (uint32 i = 0; i < ShaderCount; ++i)
		{
			if (not Shaders[i].IsCompiled())
			{
				return false;
			}
		}

		return true;
	}

private:
	const grlib::bin::ShaderList* BinShaderList = nullptr;
	uint32 ShaderCount = 0;
	uint32 CategoryCount = 0;
	TShaderType* Shaders = nullptr;
	void* WorkBuffer = nullptr;
	bool bCompileRequested = false;
};

MM_NAMESPACE_END()
