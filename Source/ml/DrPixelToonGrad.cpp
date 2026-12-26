#include "DrPixelToonGrad.h"

#include "DrAPCache.h"
#include "DrIniManager.h"
#include "DrLightManager.h"
#include "DrManager.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdManager.h"

#include "grlib/ColorTarget.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

ml::DrPixelToonGrad::DrPixelToonGrad(ml::DrManager* InDrawManager)
{
	DrawManager = InDrawManager;

	LightGradTarget_Dbl[0] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	LightGradTarget_Dbl[1] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));

	DarkGradTarget_Dbl[0] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	DarkGradTarget_Dbl[1] = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));

	LightGradTarget_Dbl[0]->InitializeColorTarget(512, 256, grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
	LightGradTarget_Dbl[1]->InitializeColorTarget(512, 256, grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
	LightGradTarget_Dbl[0]->SetDebugName("Toon grad light");
	LightGradTarget_Dbl[1]->SetDebugName("Toon grad light");

	DarkGradTarget_Dbl[0]->InitializeColorTarget(512, 256, grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
	DarkGradTarget_Dbl[1]->InitializeColorTarget(512, 256, grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
	DarkGradTarget_Dbl[0]->SetDebugName("Toon grad dark");
	DarkGradTarget_Dbl[1]->SetDebugName("Toon grad dark");
}

ml::DrPixelToonGrad::~DrPixelToonGrad()
{
	mm::Delete(DrawManager->GetSysMem(), LightGradTarget_Dbl[0]);
	mm::Delete(DrawManager->GetSysMem(), LightGradTarget_Dbl[1]);

	mm::Delete(DrawManager->GetSysMem(), DarkGradTarget_Dbl[0]);
	mm::Delete(DrawManager->GetSysMem(), DarkGradTarget_Dbl[1]);
}

void ml::DrPixelToonGrad::Render()
{
	GRL_DRAW_SCOPE("Toon grad");

	grlib::State::SetBlendStateOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetCullModeOff();

	grlib::ColorTarget* ColorTargets[] =
	{
		LightGradTarget_Dbl[ml::DrDblNow],
		DarkGradTarget_Dbl[ml::DrDblNow],
	};

	grlib::State::SetTargets(ColorTargets, mm::CountOf(ColorTargets), nullptr, true);

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_toon_grad);

	Shader.SetDeclarationByName("DECL_CLEAR", bFirstRender ? 1 : 2);
	Shader.SetDeclarationByName("DECL_AMBIENT_TYPE", PostParams.ToonAmbientType + 1);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();

	uint32 LightTexLocation = Program->GetTextureLocation("gTGradA");
	uint32 DarkTexLocation = Program->GetTextureLocation("gTGradB");

	mm::Col3 AmbientColor;
	float AmbientIntensity;

	if (PostParams.ToonAmbientType == 0)
	{
		AmbientColor = mm::Col3::White;
		AmbientIntensity = 1.0f;
	}
	else
	{
		AmbientColor = DrawManager->GetLightManager().GetAmbientColor();
		AmbientIntensity = 1.0f - PostParams.ToonAmbientShadowStrength;

		if (mm::OneOf(PostParams.ToonAmbientType, 2, 3))
		{
			float AmbientMin = mm::Math::Min(AmbientColor.R, mm::Math::Min(AmbientColor.G, AmbientColor.B));
			float AmbientMax = mm::Math::Max(AmbientColor.R, mm::Math::Max(AmbientColor.G, AmbientColor.B));
			float ComplementaryBandScaled = 0.0;

			if (AmbientMax > MM_SMALL_FLOAT)
			{
				float Range = AmbientMax - AmbientMin;

				if (Range > MM_SMALL_FLOAT)
				{
					float Scale = (1.0f / Range) / 6.0f;
					float OffsetSize = 1.0f / 3.0f;

					if (AmbientColor.R == AmbientMax)
					{
						ComplementaryBandScaled = ((AmbientColor.G - AmbientColor.B) * Scale) + OffsetSize * 0.0f;
					}
					else if (AmbientColor.G == AmbientMax)
					{
						ComplementaryBandScaled = ((AmbientColor.B - AmbientColor.R) * Scale) + OffsetSize * 1.0f;
					}
					else
					{
						ComplementaryBandScaled = ((AmbientColor.R - AmbientColor.G) * Scale) + OffsetSize * 2.0f;
					}

					if (ComplementaryBandScaled < 0.0f)
					{
						ComplementaryBandScaled = ComplementaryBandScaled + 1.0f;
					}
				}
			}

			float ComplementaryBand = mm::Math::Clamp(ComplementaryBandScaled * 6.0f, 0.0f, 5.9861f);
			uint32 ComplementaryType = mm::Math::Floor(ComplementaryBand);
			float ComplementaryStrength = 1.0f - (ComplementaryBand - ComplementaryType);

			if (ComplementaryType == 0)
			{
				AmbientColor.R = 1.0f;
				AmbientColor.G = 1.0f - ComplementaryStrength;
				AmbientColor.B = 0.0f;
			}
			else if (ComplementaryType == 1)
			{
				AmbientColor.R = ComplementaryStrength;
				AmbientColor.G = 1.0f;
				AmbientColor.B = 0.0f;
			}
			else if (ComplementaryType == 2)
			{
				AmbientColor.R = 0.0f;
				AmbientColor.G = 1.0f;
				AmbientColor.B = 1.0f - ComplementaryStrength;
			}
			else if (ComplementaryType == 3)
			{
				AmbientColor.R = 0.0f;
				AmbientColor.G = ComplementaryStrength;
				AmbientColor.B = 1.0f;
			}
			else if (ComplementaryType == 4)
			{
				AmbientColor.R = 1.0f - ComplementaryStrength;
				AmbientColor.G = 0.0f;
				AmbientColor.B = 1.0f;
			}
			else
			{
				AmbientColor.R = 1.0f;
				AmbientColor.G = 0.0f;
				AmbientColor.B = ComplementaryStrength;
			}
		}

		AmbientIntensity = mm::Math::Min(AmbientIntensity, 1.0f);

		if (PostParams.ToonAmbientType == 1)
		{
			AmbientColor = mm::Col3::LerpStable(AmbientColor, mm::Col3::White, AmbientIntensity);
		}
	}

	float Params[8];

	Params[0] = 0.0f;
	Params[1] = 0.1f;
	Params[2] = 2.0f / ColorTargets[0]->GetWidth();
	Params[3] = 0.0f;
	Params[4] = AmbientColor.R;
	Params[5] = AmbientColor.G;
	Params[6] = AmbientColor.B;
	Params[7] = 1.0f - AmbientIntensity;

	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		UniformUtil.SetValueFloatArray("gParm[0]", Params);
		UniformUtil.EndUniformBlock();
	}

	APCache.SetTexture(DrawManager->GetIniManager().GetToonLightGradTexture(), LightTexLocation);
	APCache.SetTexture(DrawManager->GetIniManager().GetToonDarkGradTexture(), DarkTexLocation);

	if (not bFirstRender)
	{
		uint32 CurLightTexLocation = Program->GetTextureLocation("gTCurGradA");
		uint32 CurDarkTexLocation = Program->GetTextureLocation("gTCurGradB");

		APCache.SetTexture(LightGradTarget_Dbl[ml::DrDblNext], CurLightTexLocation);
		APCache.SetTexture(DarkGradTarget_Dbl[ml::DrDblNext], CurDarkTexLocation);
	}

	ShaderDataManager.BindScreenTriangle();
	ShaderDataManager.DrawScreenTriangle();

	grlib::State::BarrierColorRead(ColorTargets, mm::CountOf(ColorTargets));

	bFirstRender = false;
}

grlib::Texture* ml::DrPixelToonGrad::GetLightGradTexture()
{
	return LightGradTarget_Dbl[ml::DrDblNow];
}

grlib::Texture* ml::DrPixelToonGrad::GetDarkGradTexture()
{
	return DarkGradTarget_Dbl[ml::DrDblNow];
}
