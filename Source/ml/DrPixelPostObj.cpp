#include "DrPixelPostObj.h"

#include "DrManager.h"

void ml::DrPixelPostObj::MakeGaussKernelHor(mm::Vec4* OutOffsets, int32 InKernelRadius, float InWidth, float InStrength, float InDeviation)
{
	int32 OffsetCount = InKernelRadius * 2 + 1;
	float Offset = 1.0f / InWidth;
	float DeviationSqr2 = mm::Math::Sqr(InDeviation) * 2.0f;
	float TotalStrength = 0.0f;

	for (int32 j = 0; j < OffsetCount; ++j)
	{
		float Gauss = (1.0f / mm::Math::Sqrt(DeviationSqr2 * MM_PI)) * mm::Math::Exp(-mm::Math::Sqr(-InKernelRadius + j) / DeviationSqr2);

		OutOffsets[j].X = Offset * (-InKernelRadius + j);
		OutOffsets[j].Y = 0.0f;
		OutOffsets[j].Z = Gauss;
		OutOffsets[j].W = 0.0f;

		TotalStrength += Gauss;
	}

	for (int32 j = 0; j < OffsetCount; ++j)
	{
		OutOffsets[j].Z = (OutOffsets[j].Z / TotalStrength) * InStrength;
	}
}

void ml::DrPixelPostObj::MakeGaussKernelVert(mm::Vec4* OutOffsets, int32 InKernelRadius, float InHeight, float InStrength, float InDeviation)
{
	int32 OffsetCount = InKernelRadius * 2 + 1;
	float Offset = 1.0f / InHeight;
	float DeviationSqr2 = mm::Math::Sqr(InDeviation) * 2.0f;
	float TotalStrength = 0.0f;

	for (int32 j = 0; j < OffsetCount; ++j)
	{
		float Gauss = (1.0f / mm::Math::Sqrt(DeviationSqr2 * MM_PI)) * mm::Math::Exp(-mm::Math::Sqr(-InKernelRadius + j) / DeviationSqr2);

		OutOffsets[j].X = 0.0f;
		OutOffsets[j].Y = Offset * (-InKernelRadius + j);
		OutOffsets[j].Z = Gauss;
		OutOffsets[j].W = 0.0f;

		TotalStrength += Gauss;
	}

	for (int32 j = 0; j < OffsetCount; ++j)
	{
		OutOffsets[j].Z = (OutOffsets[j].Z / TotalStrength) * InStrength;
	}
}

ml::DrPixelPostObj::DrPixelPostObj(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
{
	DrawManager = InDrawManager;
	PixelManager = InPixelManager;
	PostManager = InPixelPostManager;
	ViewIndex = InDrawManager->GetActiveViewIndex();
}

mm::Vec2ui16 ml::DrPixelPostObj::GetReferenceSize() const
{
	const ml::DrRenderView& View = DrawManager->GetView();
	uint16 Height = 720;

	if (not DrawManager->IsUpscaleView(View.ViewIndex))
	{
		Height = mm::Math::Min(Height, View.OutputHeight);
	}

	return mm::Vec2ui16(Height * View.OutputWidth / View.OutputHeight, Height);
}
