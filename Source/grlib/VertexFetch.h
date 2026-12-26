#pragma once

#include "grlib.h"

MM_NAMESPACE(grlib)

struct VertexFetchInput
{
	uint32 Stream;
	uint32 Index;
	uint32 Offset;
	grlib::Format Format;
};

class VertexFetch : public mm::NoCopy
{
public:
	~VertexFetch();
	void Initialize(const grlib::VertexFetchInput* InInputs, uint32 InInputCount);
	void Finalize();
	void BindVertexFetch() const;

private:
	uint32 Locations[grlib::VERTEX_ATTRIBUTE_MAX] = {};
	uint32 Bindings[grlib::VERTEX_ATTRIBUTE_MAX] = {};
	uint32 FormatsVk[grlib::VERTEX_ATTRIBUTE_MAX] = {};
	uint32 Offsets[grlib::VERTEX_ATTRIBUTE_MAX] = {};
	uint32 Count = 0;
	uint8 BindingsBitmap = 0;
};

MM_NAMESPACE_END()
