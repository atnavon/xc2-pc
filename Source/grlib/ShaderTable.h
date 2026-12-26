#pragma once

#include "grlib.h"

MM_NAMESPACE(grlib)

class ShaderTable : public mm::NoCopy
{
public:
	void SetValueTable(uint8* InValueTable);
	void SetShader(grlib::Shader* InShader);
	void SetDeclaration(uint32 InIndex, uint8 InValue);
	grlib::Shader* GetShader();
	grlib::ShaderProgram* GetActiveProgram();
	void BindProgram();

private:
	grlib::Shader* Shader = nullptr;
	uint8* DeclarationValueTable = nullptr;
	uint32 ActiveProgramIndex = 0;
};

MM_NAMESPACE_END()
