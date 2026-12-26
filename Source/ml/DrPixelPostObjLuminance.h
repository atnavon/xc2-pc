#pragma once

#include "ml.h"

#include "DrPixelPostObj.h"

#include "grlib/Buffer1.h"
#include "grlib/TextureReadBuffer.h"

MM_NAMESPACE(ml)

enum DrPixelPostObjLuminanceFlag : uint8
{
	DrPixelPostObjLuminanceFlag_BufferFlipFlop,
	DrPixelPostObjLuminanceFlag_BufferValidEven,
	DrPixelPostObjLuminanceFlag_BufferValidOdd,
	DrPixelPostObjLuminanceFlag_COUNT,
};

MM_ENUM_BITMAP(DrPixelPostObjLuminanceFlag, DrPixelPostObjLuminanceFlags);

class DrPixelPostObjLuminance : public ml::DrPixelPostObj
{
public:
	explicit DrPixelPostObjLuminance(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	~DrPixelPostObjLuminance();
	void Update();
	void Render();
	void RenderReference();
	void RenderCalc();
	grlib::ColorTarget* GetLuminanceReferenceTarget();

private:
	static constexpr uint32 LUMINANCE_DOWN_INITIAL_SIZE = 128;
	static constexpr uint32 LUMINANCE_DOWN_PASS_COUNT = 5;

	ml::DrPixelPostObjLuminanceFlags Flags;
	int32 ResetFrameCounter = 0;
	float TonemapStrength = 1.0f;
	grlib::ColorTarget* LuminanceDownColorTargets[LUMINANCE_DOWN_PASS_COUNT + 1];
	grlib::ColorTarget* LuminanceColorTarget_Dbl[2];
	grlib::TextureReadBuffer LuminanceTextureReadBuffer_Dbl[2];
};

MM_NAMESPACE_END()
