#include "DrMdoRimBloomData.h"

#include "DrMdoShaderParamData.h"

#include "grlib/Buffer2.h"
#include "grlib/BufferWriter.h"

#include "mm/PackedBufferBuilder.h"

void ml::DrMdoRimBloomData::Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	InBuilder.Reserve<ml::DrMdoRimBloomData>();
}

ml::DrMdoRimBloomData* ml::DrMdoRimBloomData::Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData, ml::DrMdoShaderParamData* InShaderParamData)
{
	ml::DrMdoRimBloomData* RimBloomData = InBuilder.Add<ml::DrMdoRimBloomData>();

	RimBloomData->ShaderParamIndex = InShaderParamData->GetParamIndex("DECL_RIM_BLOOM_CALC");

	return RimBloomData;
}

void ml::DrMdoRimBloomData::Update()
{
	if (PendingDirtyFlags_Dbl[ml::DrDblNow].Test(ml::DrMdoRimBloomDirtyFlag_Color))
	{
		Color = PendingColor_Dbl[ml::DrDblNow];
	}

	if (PendingDirtyFlags_Dbl[ml::DrDblNow].Test(ml::DrMdoRimBloomDirtyFlag_Power))
	{
		Power = PendingPower_Dbl[ml::DrDblNow];
	}

	if (PendingDirtyFlags_Dbl[ml::DrDblNow].Test(ml::DrMdoRimBloomDirtyFlag_BlackRatio))
	{
		BlackRatio = PendingBlackRatio_Dbl[ml::DrDblNow];
	}

	if (PendingDirtyFlags_Dbl[ml::DrDblNow].Test(ml::DrMdoRimBloomDirtyFlag_Emissive))
	{
		Emissive = PendingEmissive_Dbl[ml::DrDblNow];
	}

	PendingDirtyFlags_Dbl[ml::DrDblNow].Clear();
}

void ml::DrMdoRimBloomData::UpdateUniformBlock(ml::DrMdoShaderParamData* InShaderParamData, grlib::Buffer2* InUniformBlock, bool bInCameraOverlapFade, float InCameraOverlapFadeFactor)
{
	bool bActive = Emissive > 0.0f or BlackRatio > 0.0f;

	grlib::BufferWriter Writer(InUniformBlock->GetBuffer());

	mm::Col3 ActiveColor;
	float ActivePower;
	float ActiveBlackRatio;
	float ActiveEmissive;

	if (bInCameraOverlapFade)
	{
		float Alpha = mm::Math::Sat(InCameraOverlapFadeFactor + InCameraOverlapFadeFactor);

		if (bActive)
		{
			ActiveColor = mm::Col3::LerpStable(Color, mm::Col3(0.1f), Alpha);
			ActivePower = mm::Math::LerpStable(Power, 2.0f, Alpha);
			ActiveBlackRatio = mm::Math::LerpStable(BlackRatio, 1.0f, Alpha);
			ActiveEmissive = mm::Math::LerpStable(Emissive, 1.0f, Alpha);
		}
		else
		{
			ActiveColor = mm::Col3::LerpStable(mm::Col3(0.0f), mm::Col3(0.1f), Alpha);
			ActivePower = mm::Math::LerpStable(1.0f, 2.0f, Alpha);
			ActiveBlackRatio = mm::Math::LerpStable(0.0f, 1.0f, Alpha);
			ActiveEmissive = mm::Math::LerpStable(0.0f, 1.0f, Alpha);
		}

		bActive = true;
	}
	else
	{
		ActiveColor = Color;
		ActivePower = Power;
		ActiveBlackRatio = BlackRatio;
		ActiveEmissive = Emissive;
	}

	Writer.Vec3(ActiveColor);
	Writer.Float(0.0f);
	Writer.Float(ActivePower);
	Writer.Float(ActiveBlackRatio);
	Writer.Float(ActiveEmissive);
	Writer.Float(0.0f);

	InUniformBlock->Flush();

	InShaderParamData->SetParam(ShaderParamIndex, bActive ? 1 : 2);
}

void ml::DrMdoRimBloomData::SetColor(const mm::Col3& InColor, bool bInDoubleBuffer)
{
	if (bInDoubleBuffer)
	{
		PendingColor_Dbl[ml::DrDblNext] = InColor;
		PendingDirtyFlags_Dbl[ml::DrDblNext].Set(ml::DrMdoRimBloomDirtyFlag_Color);
	}
	else
	{
		Color = InColor;
	}
}

void ml::DrMdoRimBloomData::SetPower(float InPower, bool bInDoubleBuffer)
{
	if (bInDoubleBuffer)
	{
		PendingPower_Dbl[ml::DrDblNext] = InPower;
		PendingDirtyFlags_Dbl[ml::DrDblNext].Set(ml::DrMdoRimBloomDirtyFlag_Power);
	}
	else
	{
		Power = InPower;
	}
}

void ml::DrMdoRimBloomData::SetBlackRatio(float InRatio, bool bInDoubleBuffer)
{
	if (bInDoubleBuffer)
	{
		PendingBlackRatio_Dbl[ml::DrDblNext] = InRatio;
		PendingDirtyFlags_Dbl[ml::DrDblNext].Set(ml::DrMdoRimBloomDirtyFlag_BlackRatio);
	}
	else
	{
		BlackRatio = InRatio;
	}
}

void ml::DrMdoRimBloomData::SetEmissive(float InEmissive, bool bInDoubleBuffer)
{
	if (bInDoubleBuffer)
	{
		PendingEmissive_Dbl[ml::DrDblNext] = InEmissive;
		PendingDirtyFlags_Dbl[ml::DrDblNext].Set(ml::DrMdoRimBloomDirtyFlag_Emissive);
	}
	else
	{
		Emissive = InEmissive;
	}
}

mm::Col3 ml::DrMdoRimBloomData::GetColor(bool bInPending) const
{
	if (bInPending)
	{
		if (PendingDirtyFlags_Dbl[ml::DrDblNext].Test(ml::DrMdoRimBloomDirtyFlag_Color))
		{
			return PendingColor_Dbl[ml::DrDblNext];
		}

		if (PendingDirtyFlags_Dbl[ml::DrDblNow].Test(ml::DrMdoRimBloomDirtyFlag_Color))
		{
			return PendingColor_Dbl[ml::DrDblNow];
		}
	}

	return Color;
}

float ml::DrMdoRimBloomData::GetPower(bool bInPending) const
{
	if (bInPending)
	{
		if (PendingDirtyFlags_Dbl[ml::DrDblNext].Test(ml::DrMdoRimBloomDirtyFlag_Power))
		{
			return PendingPower_Dbl[ml::DrDblNext];
		}

		if (PendingDirtyFlags_Dbl[ml::DrDblNow].Test(ml::DrMdoRimBloomDirtyFlag_Power))
		{
			return PendingPower_Dbl[ml::DrDblNow];
		}
	}

	return Power;
}

float ml::DrMdoRimBloomData::GetBlackRatio(bool bInPending) const
{
	if (bInPending)
	{
		if (PendingDirtyFlags_Dbl[ml::DrDblNext].Test(ml::DrMdoRimBloomDirtyFlag_BlackRatio))
		{
			return PendingBlackRatio_Dbl[ml::DrDblNext];
		}

		if (PendingDirtyFlags_Dbl[ml::DrDblNow].Test(ml::DrMdoRimBloomDirtyFlag_BlackRatio))
		{
			return PendingBlackRatio_Dbl[ml::DrDblNow];
		}
	}

	return BlackRatio;
}

float ml::DrMdoRimBloomData::GetEmissive(bool bInPending) const
{
	if (bInPending)
	{
		if (PendingDirtyFlags_Dbl[ml::DrDblNext].Test(ml::DrMdoRimBloomDirtyFlag_Emissive))
		{
			return PendingEmissive_Dbl[ml::DrDblNext];
		}

		if (PendingDirtyFlags_Dbl[ml::DrDblNow].Test(ml::DrMdoRimBloomDirtyFlag_Emissive))
		{
			return PendingEmissive_Dbl[ml::DrDblNow];
		}
	}

	return Emissive;
}
