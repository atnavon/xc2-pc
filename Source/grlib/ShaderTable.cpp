#include "ShaderTable.h"

#include "Shader.h"
#include "ShaderBinary.h"
#include "ShaderProgram.h"

void grlib::ShaderTable::SetValueTable(uint8* InValueTable)
{
	DeclarationValueTable = InValueTable;
}

void grlib::ShaderTable::SetShader(grlib::Shader* InShader)
{
	Shader = InShader;

	const grlib::bin::Shader* BinShader = Shader->GetBinShader();

	mm::Mem::ZeroN(DeclarationValueTable, BinShader->DeclarationCount);

	ActiveProgramIndex = 0;
}

void grlib::ShaderTable::SetDeclaration(uint32 InIndex, uint8 InValue)
{
	if (InIndex == NO_INDEX)
	{
		return;
	}

	const grlib::bin::Shader* BinShader = Shader->GetBinShader();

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

grlib::Shader* grlib::ShaderTable::GetShader()
{
	return Shader;
}

grlib::ShaderProgram* grlib::ShaderTable::GetActiveProgram()
{
	return Shader->GetProgram(ActiveProgramIndex);
}

void grlib::ShaderTable::BindProgram()
{
	GetActiveProgram()->BindProgram();
}
