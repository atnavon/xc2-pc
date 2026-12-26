#pragma once

#include "ml.h"

#include "DrMdoQuery.h"

#include "grlib/Buffer1.h"
#include "grlib/Buffer2.h"

MM_NAMESPACE(ml)

class DrMdoQueryRenderer : public mm::NoCopy
{
public:
	explicit DrMdoQueryRenderer(ml::DrManager* InDrawManager);
	~DrMdoQueryRenderer();
	void BeginRender(bool bInFullResDepth);
	void EndRender();
	bool AddQueryData(uint32& OutInstanceBufferOffset, const mm::Vec3& InPos, float InScale);
	void Render(uint32 InInstanceBufferOffset, bool bInEffect);

private:
	ml::DrManager* DrawManager = nullptr;
	uint8 ActiveType = NO_INDEX;
	uint32 TypeDeclarationIndex = NO_INDEX;
	grlib::Buffer2 UniformBlock;
	grlib::Buffer1 DummyVertexBuffer;
};

MM_NAMESPACE_END()
