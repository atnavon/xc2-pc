#pragma once

#include "grlib.h"

MM_NAMESPACE(grlib)

class ImmediateUniformBlock : public mm::NoCopy
{
public:
	ImmediateUniformBlock();
	void* Begin(uint32 InSize);
	void End(uint32 InLocation);
	void Flush();
	void Bind(uint32 InLocation);

private:
	void* Address = nullptr;
	uint32 Offset = 0;
	uint32 Size = 0;
};

MM_NAMESPACE_END()
