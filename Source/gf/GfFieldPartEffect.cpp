#include "GfFieldPartEffect.h"

#include "GfBdat_FLD_LODList.h"
#include "GfFieldManager.h"

#include "fw/EffectManager.h"
#include "fw/EffectPack.h"

#include "ml/SceneAccSeamPart.h"

GfFieldPartEffect::GfFieldPartEffect()
{
}

GfFieldPartEffect::~GfFieldPartEffect()
{
	Dispose();
}

void GfFieldPartEffect::Create(uint32 InPartId)
{
	Dispose();

	if (fw::EffectPack* EffectPack = GfFieldManager::GetEffectPack())
	{
		if (const char* EffectName = FLD_LODList_effect_anime_normal(InPartId))
		{
			if (not mm::String::IsEmpty(EffectName))
			{
				EffectBinData[GfFieldPartEffectState_Anim] = fw::EffectManager::Get().SearchBinData(EffectName, EffectPack);
			}
		}

		if (const char* EffectName = FLD_LODList_effect_anime_reverse(InPartId))
		{
			if (not mm::String::IsEmpty(EffectName))
			{
				EffectBinData[GfFieldPartEffectState_AnimReverse] = fw::EffectManager::Get().SearchBinData(EffectName, EffectPack);
			}
		}

		if (const char* EffectName = FLD_LODList_effect_visibleON(InPartId))
		{
			if (not mm::String::IsEmpty(EffectName))
			{
				EffectBinData[GfFieldPartEffectState_Disp] = fw::EffectManager::Get().SearchBinData(EffectName, EffectPack);
			}
		}

		if (const char* EffectName = FLD_LODList_effect_visibleOFF(InPartId))
		{
			if (not mm::String::IsEmpty(EffectName))
			{
				EffectBinData[GfFieldPartEffectState_Hide] = fw::EffectManager::Get().SearchBinData(EffectName, EffectPack);
			}
		}

		if (const char* EffectName = FLD_LODList_effect_fadeOUT(InPartId))
		{
			if (not mm::String::IsEmpty(EffectName))
			{
				EffectBinData[GfFieldPartEffectState_FadeOut] = fw::EffectManager::Get().SearchBinData(EffectName, EffectPack);
			}
		}

		SkipFrame = FLD_LODList_effect_skipframe(InPartId);
	}

	bCreated = true;
}

void GfFieldPartEffect::Dispose()
{
	Stop(false);

	for (uint32 i = 0; i < GfFieldPartEffectState_COUNT; ++i)
	{
		EffectBinData[i] = nullptr;
	}

	bCreated = false;
}

void GfFieldPartEffect::Update(ml::SceneAccSeamPart& InPartAcc)
{
	if (EffectHandle)
	{
		if (InPartAcc.IsInstanceAnim())
		{
			mm::Mat44 Matrix;

			InPartAcc.GetInstanceAnimMatrix(Matrix);

			fw::EffectManager::Get().SetMatrix(EffectHandle, Matrix);
		}
	}
}

void GfFieldPartEffect::Play(GfFieldPartEffectState InState, ml::SceneAccSeamPart& InPartAcc, bool bInLoop)
{
	if (IsAssetLoop(State))
	{
		Stop(true);
	}

	State = InState;

	if (not EffectBinData[InState])
	{
		return;
	}

	if (bInLoop and not IsAssetLoop(InState))
	{
		return;
	}

	fw::EffectParams Params;

	InPartAcc.GetMatrix(Params.Matrix);

	Params.Category = fw::EffectCategory_Field;

	if (fw::EffectHandle NewEffectHandle = fw::EffectManager::Get().CreateEfb(EffectBinData[InState], Params))
	{
		if (SkipFrame)
		{
			fw::EffectManager::Get().Skip(NewEffectHandle, SkipFrame);
		}

		EffectHandle = NewEffectHandle;
	}
}

void GfFieldPartEffect::Stop(bool bInFade)
{
	if (EffectHandle)
	{
		if (bInFade)
		{
			fw::EffectManager::Get().Dead(EffectHandle);
		}
		else
		{
			fw::EffectManager::Get().Remove(EffectHandle);
		}

		EffectHandle = fw::EffectHandle();
	}
}

bool GfFieldPartEffect::IsCreated() const
{
	return bCreated;
}

bool GfFieldPartEffect::IsPlay() const
{
	return EffectHandle != fw::EffectHandle();
}

bool GfFieldPartEffect::IsAssetValid(GfFieldPartEffectState InState) const
{
	return EffectBinData[InState];
}

bool GfFieldPartEffect::IsAssetLoop() const
{
	for (uint32 i = 0; i < GfFieldPartEffectState_COUNT; ++i)
	{
		if (IsAssetLoop(GfFieldPartEffectState(i)))
		{
			return true;
		}
	}

	return false;
}

bool GfFieldPartEffect::IsAssetLoop(GfFieldPartEffectState InState) const
{
	if (InState == GfFieldPartEffectState_COUNT)
	{
		return false;
	}

	if (not EffectBinData[InState])
	{
		return false;
	}

	return fw::EffectManager::Get().IsLoop(EffectBinData[InState]);
}

GfFieldPartEffectState GfFieldPartEffect::GetState() const
{
	return State;
}
