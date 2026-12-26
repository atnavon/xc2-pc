#include "DrPixelPostObjHistogram.h"

#include "DrAPCache.h"
#include "DrFogManager.h"
#include "DrLightManager.h"
#include "DrManager.h"
#include "DrOccQuery.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPixelPostObjLuminance.h"
#include "DrPostParams.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdManager.h"

#include "grlib/ColorTarget.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

ml::DrPixelPostObjHistogram::DrPixelPostObjHistogram(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
	OcclusionQuery = mm::New<ml::DrOccQuery>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));

	Reset(32.0f);
}

ml::DrPixelPostObjHistogram::~DrPixelPostObjHistogram()
{
	mm::Delete(DrawManager->GetSysMem(), OcclusionQuery);
}

void ml::DrPixelPostObjHistogram::Update()
{
	if (DrawManager->IsViewRenderSkip(ViewIndex))
	{
		return;
	}

	OcclusionQuery->Update();

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (PostParams.bTonemapReset)
	{
		for (uint32 i = 0; i < BIN_COUNT; ++i)
		{
			SamplePassedBins[i] = 0;
			WeightBins[i] = 0.0f;
		}

		ResetFrameCounter = BIN_COUNT;
	}

	uint32 PrevBinIndex = (BinIndex + BIN_COUNT - 1) % BIN_COUNT;

	SamplePassedBins[PrevBinIndex] = OcclusionQuery->GetSamplesPassed();

	float TotalSamplesPassed = 0.0f;

	for (uint32 i = 0; i < BIN_COUNT; ++i)
	{
		TotalSamplesPassed += SamplePassedBins[i];
	}

	for (uint32 i = 0; i < BIN_COUNT; ++i)
	{
		WeightBins[i] = TotalSamplesPassed > 0.0f ? SamplePassedBins[i] / TotalSamplesPassed : 0.0f;
	}

	BinIndex = (BinIndex + 1) % BIN_COUNT;
	bInRange = false;

	if (ResetFrameCounter >= 1)
	{
		SmoothedLuminanceMin = PostParams.TonemapHistogramLow * PostParams.TonemapStrengthMax;
		SmoothedLuminanceMax = PostParams.TonemapHistogramHigh * PostParams.TonemapStrengthMax;

		--ResetFrameCounter;
	}
	else
	{
		grlib::Texture* ReferenceTarget = PostManager->GetLuminance().GetLuminanceReferenceTarget();
		float Width = ReferenceTarget->GetWidth();
		float Height = ReferenceTarget->GetHeight();

		if ((TotalSamplesPassed / (Width * Height)) < 0.05f)
		{
			return;
		}

		float LuminanceMin = GetLuminanceByWeight(PostParams.TonemapHistogramLow, true);
		float LuminanceMax = GetLuminanceByWeight(PostParams.TonemapHistogramHigh, false);
		float ChangeRate = mm::Math::RateAlpha(0.05f, DrawManager->GetSpeed());

		SmoothedLuminanceMin = SmoothedLuminanceMin + (LuminanceMin - SmoothedLuminanceMin) * ChangeRate;
		SmoothedLuminanceMax = SmoothedLuminanceMax + (LuminanceMax - SmoothedLuminanceMax) * ChangeRate;

		bInRange = true;
	}

	PixelManager->SetTonemapAvgLuminanceRange(SmoothedLuminanceMin, SmoothedLuminanceMax);
}

void ml::DrPixelPostObjHistogram::Render()
{
	GRL_DRAW_SCOPE("Histogram");

	grlib::State::SetColorWrite(false);

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrFogManager& FogManager = DrawManager->GetFogManager();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_queryHistgram);

	bool bDepthCheck = not FogManager.IsFogEnable() or not PostParams.bSkyRender;

	Shader.SetDeclarationByName("DEPTH_CHECK", bDepthCheck ? 1 : 2);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::ColorTarget* LuminanceTarget = PostManager->GetLuminance().GetLuminanceReferenceTarget();

	grlib::State::SetColorTargetOnly(LuminanceTarget, true);

	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		float LuminanceLow = BinIndex > 0 ? LuminanceBins[BinIndex - 1] : 0.0f;
		float LuminanceHigh = LuminanceBins[BinIndex];
		float SkyLuminance = DrawManager->GetLightManager().GetSkyLuminance();

		UniformUtil.SetValueVec4("gParam", LuminanceLow, LuminanceHigh, SkyLuminance, 0.0f);
		UniformUtil.EndUniformBlock();
	}

	uint32 InputTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
	APCache.SetTexture(LuminanceTarget, InputTexLocation);

	if (bDepthCheck)
	{
		uint32 DepthTexLocation = Program->GetTextureLocation("depth");

		APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
		APCache.SetTexture(PostManager->GetDownLinearDepthTarget(), DepthTexLocation);
	}

	OcclusionQuery->Begin();

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	OcclusionQuery->End();

	grlib::State::SetColorWrite(true);
}

void ml::DrPixelPostObjHistogram::Reset(float InMaxLuminance)
{
	float Log2LuminanceMin = mm::Math::Log2(1.0f / 256.0f);
	float Log2LuminanceRange = mm::Math::Log2(InMaxLuminance) - Log2LuminanceMin;

	for (uint32 i = 0; i < BIN_COUNT - 1; ++i)
	{
		LuminanceBins[i] = mm::Math::Exp2(Log2LuminanceMin + (Log2LuminanceRange * (i * 0.1f)));
	}

	LuminanceBins[BIN_COUNT - 1] = 100000.0f;

	mm::Mem::Zero(SamplePassedBins);
	mm::Mem::Zero(WeightBins);

	ResetFrameCounter = BIN_COUNT;
}

float ml::DrPixelPostObjHistogram::GetLuminanceByWeight(float InWeight, bool bInPrev)
{
	float Percentage = 0.0f;
	float PrevLuminance = 0.0f;

	for (uint32 i = 0; i < BIN_COUNT; ++i)
	{
		Percentage += WeightBins[i];

		float Luminance = LuminanceBins[i];

		if (InWeight <= Percentage)
		{
			if (bInPrev)
			{
				return PrevLuminance;
			}
			else
			{
				return Luminance;
			}
		}

		PrevLuminance = Luminance;
	}

	return 0.0f;
}
