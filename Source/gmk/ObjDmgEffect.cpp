#include "ObjDmgEffect.h"

#include "fw/EffectManager.h"

gmk::ObjDmgEffect::ObjDmgEffect()
{
}

gmk::ObjDmgEffect::~ObjDmgEffect()
{
	gmk::ObjDmgEffect::Dispose();
}

void gmk::ObjDmgEffect::Dispose()
{
	DisposeEffect(false);

	gmk::Obj::Dispose();
}

void gmk::ObjDmgEffect::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::ObjDmgEffect::ApplyDisp()
{
	if (EffectHandle)
	{
		fw::EffectManager::Get().SetDisp(EffectHandle, bDisp);
	}
}

void gmk::ObjDmgEffect::CreateEffect(void* InBinData)
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeEffect(false);

	fw::EffectParams EffectParams;

	EffectParams.Matrix = mm::Mat44::YawPitchRollTranslation(GetRotation(), GetPosition());
	EffectParams.Scale = GetScale().X;
	EffectParams.bDisp = bDisp;
	EffectParams.Category = fw::EffectCategory_Field;

	EffectHandle = fw::EffectManager::Get().CreateEfb(InBinData, EffectParams);
}

void gmk::ObjDmgEffect::DisposeEffect(bool bInFadeOut)
{
	if (EffectHandle)
	{
		if (bInFadeOut)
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

bool gmk::ObjDmgEffect::IsEffectCreated() const
{
	return EffectHandle != fw::EffectHandle();
}
