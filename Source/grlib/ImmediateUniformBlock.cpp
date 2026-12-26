#include "ImmediateUniformBlock.h"

#include "SystemContext.h"

grlib::ImmediateUniformBlock::ImmediateUniformBlock()
{
}

void* grlib::ImmediateUniformBlock::Begin(uint32 InSize)
{
	MM_ASSERT(not Address);

	Size = InSize;

	grlib::SystemContext::Get().BeginGlobalUniformBlock(InSize, Offset, Address);

	return Address;
}

void grlib::ImmediateUniformBlock::End(uint32 InLocation)
{
	Flush();
	Bind(InLocation);
}

void grlib::ImmediateUniformBlock::Flush()
{
	MM_ASSERT(Address);
	MM_ASSERT(Size);

	grlib::SystemContext::Get().FlushGlobalUniformBlock(Offset, Size);

	Address = nullptr;
}

void grlib::ImmediateUniformBlock::Bind(uint32 InLocation)
{
	MM_ASSERT(not Address);
	MM_ASSERT(Size);

	grlib::SystemContext::Get().BindGlobalUniformBlock(InLocation, Offset, Size);
}
