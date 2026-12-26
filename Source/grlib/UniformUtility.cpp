#include "UniformUtility.h"

#include "Shader.h"
#include "ShaderProgram.h"
#include "SystemContext.h"

grlib::UniformUtility::UniformUtility(grlib::ShaderProgram* InProgram, const char* InName)
{
	Program = InProgram;
	Location = Program->GetUniformBlockLocation(InName);

	if (Location == NO_INDEX)
	{
		Size = 0;
	}
	else
	{
		Size = Program->GetUniformBlockSize(Location);
	}
}

grlib::UniformUtility::UniformUtility(grlib::ShaderProgram* InProgram, uint32 InLocation)
{
	Program = InProgram;
	Location = InLocation;
	Size = Program->GetUniformBlockSize(Location);
}

grlib::UniformUtility::~UniformUtility()
{
	MM_ASSERT(GlobalUniformBlockOffset == NO_INDEX);
	MM_ASSERT(Address == nullptr);
}

grlib::BufferWriter grlib::UniformUtility::BeginUniformBlock()
{
	MM_ASSERT(GlobalUniformBlockOffset == NO_INDEX);
	MM_ASSERT(Address == nullptr);

	if (Size > 0)
	{
		grlib::SystemContext::Get().BeginGlobalUniformBlock(Size, GlobalUniformBlockOffset, Address);
	}

	return grlib::BufferWriter(Address);
}

grlib::BufferWriter grlib::UniformUtility::BeginUniformBlock(void* InAddress)
{
	MM_ASSERT(GlobalUniformBlockOffset == NO_INDEX);
	MM_ASSERT(Address == nullptr);

	Address = InAddress;

	return grlib::BufferWriter(Address);
}

void grlib::UniformUtility::EndUniformBlock()
{
	if (GlobalUniformBlockOffset != NO_INDEX)
	{
		grlib::SystemContext::Get().FlushGlobalUniformBlock(GlobalUniformBlockOffset, Size);
		grlib::SystemContext::Get().BindGlobalUniformBlock(Location, GlobalUniformBlockOffset, Size);

		GlobalUniformBlockOffset = NO_INDEX;
	}

	Address = nullptr;
}

void grlib::UniformUtility::SetValueVec4(const char* InName, const mm::Vec4& InValue)
{
	if (grlib::BufferWriter Writer = GetValue(InName))
	{
		Writer.Vec4(InValue);
	}
}

void grlib::UniformUtility::SetValueVec4(const char* InName, float InX, float InY, float InZ, float InW)
{
	if (grlib::BufferWriter Writer = GetValue(InName))
	{
		Writer.Vec4(InX, InY, InZ, InW);
	}
}

void grlib::UniformUtility::SetValueMat34(const char* InName, const mm::Mat44& InValue)
{
	if (grlib::BufferWriter Writer = GetValue(InName))
	{
		Writer.Mat34(InValue);
	}
}

void grlib::UniformUtility::SetValueMat44(const char* InName, const mm::Mat44& InValue)
{
	if (grlib::BufferWriter Writer = GetValue(InName))
	{
		Writer.Mat44(InValue);
	}
}

void grlib::UniformUtility::SetValueVec4Array(const char* InName, const mm::Vec4* InArray, uint32 InSize)
{
	if (grlib::BufferWriter Writer = GetValue(InName))
	{
		Writer.Vec4Array(InArray, InSize);
	}
}

void grlib::UniformUtility::SetValueFloatArray(const char* InName, const float* InArray, uint32 InSize)
{
	if (grlib::BufferWriter Writer = GetValue(InName))
	{
		Writer.FloatArray(InArray, InSize);
	}
}

void grlib::UniformUtility::SetValueUInt32Array(const char* InName, const uint32* InArray, uint32 InSize)
{
	if (grlib::BufferWriter Writer = GetValue(InName))
	{
		Writer.UInt32Array(InArray, InSize);
	}
}

grlib::BufferWriter grlib::UniformUtility::GetValue(const char* InName)
{
	uint32 Offset = GetValueOffset(InName);

	if (Offset == NO_INDEX)
	{
		return grlib::BufferWriter();
	}

	return grlib::BufferWriter(Address, Offset);
}

uint32 grlib::UniformUtility::GetValueOffset(const char* InName)
{
	return Program->GetUniformBlockValueOffset(Location, InName);
}
