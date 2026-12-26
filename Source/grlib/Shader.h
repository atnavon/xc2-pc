#pragma once

#include "grlib.h"

MM_NAMESPACE(grlib)

class Shader : public mm::NoCopy
{
public:
	static bool IsSupported(const grlib::bin::Shader* InBinShader);
	static void ReserveWork(mm::PackedBufferBuilder& InBuilder, const grlib::bin::Shader* InBinShader, bool bDeclarationTable);

	Shader();
	virtual ~Shader();
	void Initialize(mm::PackedBufferBuilder& InBuilder, const grlib::bin::Shader* InBinShader, const char* InName, const void* InBinProgramData, const void* InBinControlData, bool bDeclarationTable);
	void Finalize();
	const grlib::bin::Shader* GetBinShader() const;
	uint32 GetProgramCount() const;
	grlib::ShaderProgram* GetProgram(uint32 InIndex);
	grlib::ShaderProgram* GetActiveProgram();
	uint32 GetDeclarationCount() const;
	uint32 GetDeclarationIndex(const char* InName);
	void SetDeclaration(uint32 InIndex, uint8 InValue);
	void SetDeclarationByName(const char* InName, uint8 InValue);
	void BindProgram() const;
	void RequestCompile();
	bool IsCompiled() const;

private:
	const grlib::bin::Shader* BinShader = nullptr;
	grlib::ShaderProgram* Programs = nullptr;
	uint32 ProgramCount = 0;
	uint8* DeclarationValueTable = nullptr;
	uint32 ActiveProgramIndex = 0;
};

MM_NAMESPACE_END()
