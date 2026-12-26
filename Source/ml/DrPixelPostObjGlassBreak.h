#pragma once

#include "ml.h"

#include "DrPixelPostObj.h"

#include "grlib/Buffer1.h"
#include "grlib/Buffer2.h"
#include "grlib/ColorTarget.h"
#include "grlib/IndexBuffer.h"
#include "grlib/VertexBuffer.h"

MM_NAMESPACE(ml)

enum DrPixelPostObjGlassBreakFlag : uint8
{
	DrPixelPostObjGlassBreakFlag_Reset,
	DrPixelPostObjGlassBreakFlag_Capture,
	DrPixelPostObjGlassBreakFlag_Enable,
	DrPixelPostObjGlassBreakFlag_COUNT,
};

MM_ENUM_BITMAP(DrPixelPostObjGlassBreakFlag, DrPixelPostObjGlassBreakFlags);

class DrPixelPostObjGlassBreak : public ml::DrPixelPostObj
{
public:
	explicit DrPixelPostObjGlassBreak(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	~DrPixelPostObjGlassBreak();
	void InitializeTargets(ml::DrViewResizeState InState);
	void Update();
	void Reset();
	void Render();
	void RenderCapture();
	void RenderPresent();
	void Enable();
	void Disable();

private:
	ml::DrPixelPostObjGlassBreakFlags Flags;
	const ml::bin::DrGlassBreakData* BinData = nullptr;
	ml::DrPixelPostObjGlassBreakShard* Shards = nullptr;
	uint32 ShardCount = 0;
	float TimeElapsed = 0.0f;
	mm::Mat44 ProjMatrix = mm::Mat44::Identity;
	grlib::ColorTarget CaptureTarget;
	grlib::Buffer1 DataBuffer;
	grlib::VertexBuffer VertexBuffer;
	grlib::IndexBuffer IndexBuffer;
	grlib::Buffer2 UniformBlock;
};

struct DrPixelPostObjGlassBreakShard
{
	mm::Vec3 Position;
	mm::Vec3 LinearVelocity;
	mm::Vec3 RotationAxis;
	float RotationAngle;
	float AngularVelocity;
};

MM_NAMESPACE_END()
