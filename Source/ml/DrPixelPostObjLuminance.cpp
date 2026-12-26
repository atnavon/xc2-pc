#include "DrPixelPostObjLuminance.h"

#include "DrAPCache.h"
#include "DrLightManager.h"
#include "DrManager.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPostParams.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdManager.h"

#include "grlib/ColorTarget.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

#include "mm/InlineString.h"

#include <DirectXPackedVector.h>

ml::DrPixelPostObjLuminance::DrPixelPostObjLuminance(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
	LuminanceTextureReadBuffer_Dbl[0].Initialize(16);
	LuminanceTextureReadBuffer_Dbl[1].Initialize(16);
	LuminanceTextureReadBuffer_Dbl[0].SetDebugName("Luminance texture read");
	LuminanceTextureReadBuffer_Dbl[1].SetDebugName("Luminance texture read");

	LuminanceColorTarget_Dbl[0] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	LuminanceColorTarget_Dbl[1] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	LuminanceColorTarget_Dbl[0]->InitializeColorTarget(1, 1, grlib::Format_R16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Copy);
	LuminanceColorTarget_Dbl[1]->InitializeColorTarget(1, 1, grlib::Format_R16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Copy);
	LuminanceColorTarget_Dbl[0]->SetDebugName("Luminance");
	LuminanceColorTarget_Dbl[1]->SetDebugName("Luminance");

	uint32 Size = LUMINANCE_DOWN_INITIAL_SIZE;

	for (uint32 i = 0; i <= LUMINANCE_DOWN_PASS_COUNT; ++i)
	{
		LuminanceDownColorTargets[i] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
		LuminanceDownColorTargets[i]->InitializeColorTarget(Size, Size, grlib::Format_R16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		LuminanceDownColorTargets[i]->SetDebugName(mm::Str32::Format("Luminance down %d", i));

		Size /= 2;
	}
}

ml::DrPixelPostObjLuminance::~DrPixelPostObjLuminance()
{
	for (uint32 i = 0; i <= LUMINANCE_DOWN_PASS_COUNT; ++i)
	{
		mm::Delete(DrawManager->GetSysMem(), LuminanceDownColorTargets[i]);
	}

	mm::Delete(DrawManager->GetSysMem(), LuminanceColorTarget_Dbl[0]);
	mm::Delete(DrawManager->GetSysMem(), LuminanceColorTarget_Dbl[1]);
}

void ml::DrPixelPostObjLuminance::Update()
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	uint32 DblNow = Flags.Test(ml::DrPixelPostObjLuminanceFlag_BufferFlipFlop) ? 0 : 1;

	if (PostParams.bTonemap)
	{
		bool bValidReadAvgLuminance = false;
		float ReadAvgLuminance = 1.0f;

		if (not PostParams.bTonemapPause)
		{
			if (Flags.Test(ml::DrPixelPostObjLuminanceFlag_BufferValidEven + DblNow))
			{
				const void* Address = LuminanceTextureReadBuffer_Dbl[DblNow].GetBuffer();

				ReadAvgLuminance = DirectX::PackedVector::XMConvertHalfToFloat(*mm::Cast<DirectX::PackedVector::HALF>(Address));

				if (ReadAvgLuminance > 0.00001f)
				{
					bValidReadAvgLuminance = true;
				}
			}
		}

		float AvgLuminance = PixelManager->GetTonemapAvgLuminance();

		if (not PostParams.bTonemapPause and bValidReadAvgLuminance)
		{
			if (AvgLuminance == 0.0f)
			{
				AvgLuminance = ReadAvgLuminance;
			}
			else
			{
				float ChangeSpeed;

				if (ReadAvgLuminance < AvgLuminance)
				{
					ChangeSpeed = PostParams.TonemapFallSpeed;
				}
				else
				{
					ChangeSpeed = PostParams.TonemapRiseSpeed;
				}

				float LogAvgLuminance = mm::Math::Log(AvgLuminance);
				float LogReadAvgLuminance = mm::Math::Log(ReadAvgLuminance);

				AvgLuminance = mm::Math::Exp(mm::Math::Lerp(LogAvgLuminance, LogReadAvgLuminance, mm::Math::RateAlpha(ChangeSpeed, DrawManager->GetSpeed())));
			}
		}

		if (not PostParams.bTonemapPause)
		{
			float NewTonemapStrength = mm::Math::Clamp(AvgLuminance * PostParams.TonemapScale, PostParams.TonemapStrengthMin, PostParams.TonemapStrengthMax);
			float ChangeSpeed;

			if (NewTonemapStrength < TonemapStrength)
			{
				ChangeSpeed = PostParams.TonemapFallSpeed;
			}
			else
			{
				ChangeSpeed = PostParams.TonemapRiseSpeed;
			}

			float LogTonemapStrength = mm::Math::Log(TonemapStrength);
			float LogNewTonemapStrength = mm::Math::Log(NewTonemapStrength);

			TonemapStrength = mm::Math::Exp(mm::Math::Lerp(LogTonemapStrength, LogNewTonemapStrength, mm::Math::RateAlpha(ChangeSpeed, DrawManager->GetSpeed())));
		}

		if (PostParams.bTonemapReset)
		{
			ResetFrameCounter = 2;
		}

		if (ResetFrameCounter >= 0)
		{
			--ResetFrameCounter;
			TonemapStrength = PostParams.TonemapStrengthMax;

			AvgLuminance = PostParams.TonemapHistogramHigh * TonemapStrength;
		}

		if (PostParams.bFixedTonemapStrength)
		{
			TonemapStrength = PostParams.FixedTonemapStrength;

			AvgLuminance = TonemapStrength / PostParams.TonemapScale;
		}

		float TonemapBloomStrength = mm::Math::Clamp(TonemapStrength * PostParams.TonemapBloomScale, PostParams.TonemapBloomStrengthMin, PostParams.TonemapBloomStrengthMax);

		PixelManager->SetTonemapStrength(1.0f / TonemapStrength, TonemapBloomStrength, AvgLuminance);
	}
	else
	{
		PixelManager->SetTonemapStrength(1.0f, 1.0f, 0.0f);
	}
}

void ml::DrPixelPostObjLuminance::Render()
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (PostParams.bTonemap)
	{
		GRL_DRAW_SCOPE("Luminance");

		grlib::State::SetBlendStateOff();
		grlib::State::SetDepthStateOff();
		grlib::State::SetStencilStateOff();
		grlib::State::SetCullModeOff();

		RenderReference();
		RenderCalc();

		Flags.Toggle(ml::DrPixelPostObjLuminanceFlag_BufferFlipFlop);
	}
	else
	{
		Flags.Clear(ml::DrPixelPostObjLuminanceFlag_BufferValidEven);
		Flags.Clear(ml::DrPixelPostObjLuminanceFlag_BufferValidOdd);
	}
}

void ml::DrPixelPostObjLuminance::RenderReference()
{
	GRL_DRAW_SCOPE("Reference");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_toneCalc);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();

	grlib::State::SetColorTargetOnly(LuminanceDownColorTargets[0], true);

	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		float SkyLuminance = DrawManager->GetLightManager().GetSkyLuminance();

		UniformUtil.SetValueVec4("gParam", SkyLuminance, 0.0f, 0.0f, 0.0f);
		UniformUtil.EndUniformBlock();
	}

	uint32 InputTexLocation = Program->GetTextureLocation("s0");
	uint32 DownDepthTexLocation = Program->GetTextureLocation("gTDownDepth");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);

	APCache.SetTexture(PixelManager->GetActiveColorBufferTarget(), InputTexLocation);
	APCache.SetTexture(PostManager->GetDownLinearDepthTarget(), DownDepthTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

	grlib::State::BarrierColorRead(LuminanceDownColorTargets[0]);
}

void ml::DrPixelPostObjLuminance::RenderCalc()
{
	GRL_DRAW_SCOPE("Calc");

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& DownShader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_tone1Pixel);

	DownShader.BindShader(0);

	grlib::ShaderProgram* DownProgram = DownShader.GetActiveProgram();
	grlib::UniformUtility DownUniformUtil(DownProgram, "U_POST");

	ShaderDataManager.BindScreenQuadTex();

	float AvgLuminanceMin = PixelManager->GetTonemapAvgLuminanceMin();
	float AvgLuminanceMax = PixelManager->GetTonemapAvgLuminanceMax();
	uint32 Size = LUMINANCE_DOWN_INITIAL_SIZE;

	for (uint32 i = 0; i < LUMINANCE_DOWN_PASS_COUNT; ++i)
	{
		grlib::State::SetColorTargetOnly(LuminanceDownColorTargets[i + 1], true);

		if (DownUniformUtil.BeginUniformBlock())
		{
			DownUniformUtil.SetValueVec4("range", AvgLuminanceMin, AvgLuminanceMax, 0.0f, 0.0f);
			DownUniformUtil.EndUniformBlock();
		}

		uint32 InputTexLocation = DownProgram->GetTextureLocation("s0");

		APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
		APCache.SetTexture(LuminanceDownColorTargets[i], InputTexLocation);

		ShaderDataManager.DrawScreenQuad();

		grlib::State::BarrierColorRead(LuminanceDownColorTargets[i + 1]);

		Size /= 2;
	}

	float PixelSize = 1.0f / Size;
	float InvPixelSize = 1.0f - PixelSize;
	float HalfPixelSize = PixelSize * 0.5f;

	static constexpr uint32 OffsetMatrix[] =
	{
		1, 1, 1, 3, 1, 5, 1, 7,
		3, 1, 3, 3, 3, 5, 3, 7,
		5, 1, 5, 3, 5, 5, 5, 7,
		7, 1, 7, 3, 7, 5, 7, 7,
	};

	float Offsets[32];

	for (uint32 i = 0; i < mm::CountOf(Offsets); ++i)
	{
		Offsets[i] = HalfPixelSize + (InvPixelSize * PixelSize * OffsetMatrix[i]);
	}

	uint32 DblNow = Flags.Test(ml::DrPixelPostObjLuminanceFlag_BufferFlipFlop) ? 0 : 1;

	grlib::ShaderProgram* CalcProgram;

	ml::DrShdDataShader& CalcShader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_toneExp);

	CalcShader.BindShader(0);

	CalcProgram = CalcShader.GetActiveProgram();

	grlib::UniformUtility CalcUniformUtil(CalcProgram, "U_POST");

	if (CalcUniformUtil.BeginUniformBlock())
	{
		CalcUniformUtil.SetValueFloatArray("ofs[0]", Offsets);
		CalcUniformUtil.SetValueVec4("range", AvgLuminanceMin, AvgLuminanceMax, 0.0f, 0.0f);
		CalcUniformUtil.EndUniformBlock();
	}

	uint32 InputTexLocation = CalcProgram->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(LuminanceDownColorTargets[LUMINANCE_DOWN_PASS_COUNT], InputTexLocation);

	grlib::State::SetColorTargetOnly(LuminanceColorTarget_Dbl[DblNow], true);

	ShaderDataManager.DrawScreenQuad();

	LuminanceTextureReadBuffer_Dbl[DblNow].Read(LuminanceColorTarget_Dbl[DblNow], 0, 0);

	Flags.Set(ml::DrPixelPostObjLuminanceFlag_BufferValidEven + DblNow);
}

grlib::ColorTarget* ml::DrPixelPostObjLuminance::GetLuminanceReferenceTarget()
{
	return LuminanceDownColorTargets[0];
}
