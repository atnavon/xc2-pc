#pragma once

#include "ptlib.h"

#include "grlib/VertexBuffer.h"

MM_NAMESPACE(ptlib)

class RenderStreamKizuna : public mm::NoCopy
{
public:
	RenderStreamKizuna();
	~RenderStreamKizuna();
	void* Lock();
	void Unlock();
	grlib::VertexBuffer* GetVertexBuffer();

private:
	grlib::VertexBuffer VertexBuffer;
};

MM_NAMESPACE_END()
