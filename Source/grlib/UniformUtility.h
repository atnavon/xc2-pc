#pragma once

#include "grlib.h"

#include "BufferWriter.h"

MM_NAMESPACE(grlib)

class UniformUtility : public mm::NoCopy
{
public:
	explicit UniformUtility(grlib::ShaderProgram* InProgram, const char* InName);
	explicit UniformUtility(grlib::ShaderProgram* InProgram, uint32 InLocation);
	~UniformUtility();
	grlib::BufferWriter BeginUniformBlock();
	grlib::BufferWriter BeginUniformBlock(void* InAddress);
	void EndUniformBlock();
	void SetValueVec4(const char* InName, const mm::Vec4& InValue);
	void SetValueVec4(const char* InName, float InX, float InY, float InZ, float InW);
	void SetValueMat34(const char* InName, const mm::Mat44& InValue);
	void SetValueMat44(const char* InName, const mm::Mat44& InValue);
	void SetValueVec4Array(const char* InName, const mm::Vec4* InArray, uint32 InSize);
	void SetValueFloatArray(const char* InName, const float* InArray, uint32 InSize);
	void SetValueUInt32Array(const char* InName, const uint32* InArray, uint32 InSize);
	grlib::BufferWriter GetValue(const char* InName);
	uint32 GetValueOffset(const char* InName);

	template <uint32 TSize>
	void SetValueVec4Array(const char* InName, mm::Vec4(&InArray)[TSize])
	{
		SetValueVec4Array(InName, InArray, TSize);
	}

	template <uint32 TSize>
	void SetValueFloatArray(const char* InName, float(&InArray)[TSize])
	{
		SetValueFloatArray(InName, InArray, TSize);
	}

	template <uint32 TSize>
	void SetValueUInt32Array(const char* InName, uint32(&InArray)[TSize])
	{
		SetValueUInt32Array(InName, InArray, TSize);
	}

private:
	grlib::ShaderProgram* Program = nullptr;
	uint32 Location = NO_INDEX;
	uint32 GlobalUniformBlockOffset = NO_INDEX;
	uint32 Size = 0;
	void* Address = nullptr;
};

MM_NAMESPACE_END()
