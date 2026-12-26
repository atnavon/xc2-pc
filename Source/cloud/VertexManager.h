#pragma once

#include "cloud.h"

MM_NAMESPACE(cloud)

enum VertexType : uint32
{
	VertexType_ScreenQuad,
	VertexType_PlaneQuad,
	VertexType_PlaneQuadSides,
	VertexType_PlaneBox,
	VertexType_HalfSphere,
	VertexType_COUNT,
};

class VertexManager : public mm::NoCopy
{
public:
	VertexManager();
	~VertexManager();
	void Initialize();
	void InitializeHalfSphere();
	void Draw(cloud::VertexType InType);

private:
	grlib::VertexBuffer* VertexBuffers[cloud::VertexType_COUNT];
	grlib::IndexBuffer* IndexBuffers[cloud::VertexType_COUNT];
};

MM_NAMESPACE_END()
