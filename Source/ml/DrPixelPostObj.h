#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrPixelPostObj : public mm::NoCopy
{
public:
	static void MakeGaussKernelHor(mm::Vec4* OutOffsets, int32 InKernelRadius, float InWidth, float InStrength, float InDeviation);
	static void MakeGaussKernelVert(mm::Vec4* OutOffsets, int32 InKernelRadius, float InHeight, float InStrength, float InDeviation);

	explicit DrPixelPostObj(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager);
	mm::Vec2ui16 GetReferenceSize() const;

protected:
	ml::DrManager* DrawManager = nullptr;
	ml::DrPixelManager* PixelManager = nullptr;
	ml::DrPixelPostManager* PostManager = nullptr;
	uint8 ViewIndex = UINT8_MAX;
};

MM_NAMESPACE_END()
