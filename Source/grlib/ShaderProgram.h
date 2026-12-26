#pragma once

#include "grlib.h"

MM_NAMESPACE(grlib)

class ShaderProgram : public mm::NoCopy
{
public:
	ShaderProgram();
	~ShaderProgram();
	void Initialize(const grlib::bin::ShaderProgram* InBinShaderProgram, const void* InBinProgramData, const void* InBinControlData);
	void Finalize();
	const grlib::bin::ShaderBuffer* GetBinUniformBlock(const char* InName);
	const grlib::bin::ShaderBuffer* GetBinUniformBlock(uint32 InLocation);
	uint32 GetUniformBlockLocation(const char* InName);
	uint32 GetUniformBlockSize(uint32 InLocation);
	uint32 GetUniformBlockValueOffset(uint32 InLocation, const char* InValueName);
	const grlib::bin::ShaderTexture* GetBinTexture(const char* InName);
	uint32 GetTextureLocation(const char* InName);
	void BindProgram();
	void RequestCompile();
	bool IsCompiled() const;

private:
	const grlib::bin::ShaderProgram* BinShaderProgram = nullptr;
	grlib::CompiledShaderProgram* CompiledProgram = nullptr;
};

MM_NAMESPACE_END()
