#include "Shader.h"

#include "ShaderBinary.h"
#include "ShaderProgram.h"

#include "mm/InlineString.h"
#include "mm/PackedBufferBuilder.h"

bool grlib::Shader::IsSupported(const grlib::bin::Shader* InBinShader)
{
	if (InBinShader->Magic != grlib::bin::SHADER_MAGIC)
	{
		return false;
	}

	if ((InBinShader->Version >> 1) != 0x801)
	{
		return false;
	}

	return true;
}

void grlib::Shader::ReserveWork(mm::PackedBufferBuilder& InBuilder, const grlib::bin::Shader* InBinShader, bool bDeclarationTable)
{
	if (not IsSupported(InBinShader))
	{
		return;
	}

	InBuilder.Reserve<grlib::ShaderProgram>(InBinShader->ProgramCount);

	if (bDeclarationTable)
	{
		InBuilder.Reserve<uint8>(InBinShader->DeclarationCount);
	}
}

grlib::Shader::Shader()
{
}

grlib::Shader::~Shader()
{
	Finalize();
}

void grlib::Shader::Initialize(mm::PackedBufferBuilder& InBuilder, const grlib::bin::Shader* InBinShader, const char* InName, const void* InBinProgramData, const void* InBinControlData, bool bDeclarationTable)
{
	Finalize();

	if (not IsSupported(InBinShader))
	{
		return;
	}

	BinShader = InBinShader;
	Programs = InBuilder.AddMany<grlib::ShaderProgram>(InBinShader->ProgramCount);
	ProgramCount = InBinShader->ProgramCount;
	ActiveProgramIndex = 0;

	if (bDeclarationTable)
	{
		DeclarationValueTable = InBuilder.AddMany<uint8>(InBinShader->DeclarationCount);
	}
	else
	{
		DeclarationValueTable = nullptr;
	}

	const grlib::bin::ShaderProgramInfo* BinProgramInfos = mm::Mem::Offset<grlib::bin::ShaderProgramInfo>(BinShader, BinShader->ProgramInfosOffset);
	const grlib::bin::ShaderNvnDataInfo* BinNvnDataInfos = mm::Mem::Offset<grlib::bin::ShaderNvnDataInfo>(BinShader, BinShader->NvnDataInfosOffset);

	for (uint32 i = 0; i < ProgramCount; ++i)
	{
		const grlib::bin::ShaderProgram* BinShaderProgram = mm::Mem::Offset<grlib::bin::ShaderProgram>(BinShader, BinProgramInfos[i].Offset);
		const void* BinProgramData = mm::Mem::Offset(InBinProgramData, BinShader->ProgramDataSectionOffset + BinNvnDataInfos[i].ProgramDataOffset);
		const void* BinControlData = mm::Mem::Offset(InBinControlData, BinShader->ControlDataSectionOffset + BinNvnDataInfos[i].ControlDataOffset);

		Programs[i].Initialize(BinShaderProgram, BinProgramData, BinControlData);
	}
}

void grlib::Shader::Finalize()
{
	for (uint32 i = 0; i < ProgramCount; ++i)
	{
		Programs[i].Finalize();
	}

	ProgramCount = 0;
}

const grlib::bin::Shader* grlib::Shader::GetBinShader() const
{
	return BinShader;
}

uint32 grlib::Shader::GetProgramCount() const
{
	return ProgramCount;
}

grlib::ShaderProgram* grlib::Shader::GetProgram(uint32 InIndex)
{
	MM_ASSERT(InIndex < ProgramCount);

	return &Programs[InIndex];
}

grlib::ShaderProgram* grlib::Shader::GetActiveProgram()
{
	MM_ASSERT(ActiveProgramIndex < ProgramCount);

	return &Programs[ActiveProgramIndex];
}

uint32 grlib::Shader::GetDeclarationCount() const
{
	return BinShader->DeclarationCount;
}

uint32 grlib::Shader::GetDeclarationIndex(const char* InName)
{
	const grlib::bin::ShaderDeclaration* BinDeclarations = mm::Mem::Offset<grlib::bin::ShaderDeclaration>(BinShader, BinShader->DeclarationsOffset);

	for (uint32 i = 0; i < BinShader->DeclarationCount; ++i)
	{
		const grlib::bin::ShaderDeclaration* BinDeclaration = &BinDeclarations[i];
		const char* BinDeclarationName = mm::Mem::Offset<char>(BinShader, BinDeclaration->NameOffset);

		if (mm::String::Equals(BinDeclarationName, InName))
		{
			return i;
		}
	}

	return NO_INDEX;
}

void grlib::Shader::SetDeclaration(uint32 InIndex, uint8 InValue)
{
	if (InIndex == NO_INDEX)
	{
		return;
	}

	if (InIndex >= BinShader->DeclarationCount)
	{
		return;
	}

	const grlib::bin::ShaderDeclaration* BinDeclarations = mm::Mem::Offset<grlib::bin::ShaderDeclaration>(BinShader, BinShader->DeclarationsOffset);
	const grlib::bin::ShaderDeclaration* BinDeclaration = &BinDeclarations[InIndex];

	ActiveProgramIndex -= DeclarationValueTable[InIndex] * BinDeclaration->IndexMultiplier;

	uint8 TableValue = mm::Math::Min<uint8>(InValue, BinDeclaration->ValueMax) - 1;

	DeclarationValueTable[InIndex] = TableValue;
	ActiveProgramIndex += TableValue * BinDeclaration->IndexMultiplier;
}

void grlib::Shader::SetDeclarationByName(const char* InName, uint8 InValue)
{
	SetDeclaration(GetDeclarationIndex(InName), InValue);
}

void grlib::Shader::BindProgram() const
{
	MM_ASSERT(ActiveProgramIndex < ProgramCount);

	Programs[ActiveProgramIndex].BindProgram();
}

void grlib::Shader::RequestCompile()
{
	for (uint32 i = 0; i < ProgramCount; ++i)
	{
		Programs[i].RequestCompile();
	}
}

bool grlib::Shader::IsCompiled() const
{
	for (uint32 i = 0; i < ProgramCount; ++i)
	{
		if (not Programs[i].IsCompiled())
		{
			return false;
		}
	}

	return true;
}
