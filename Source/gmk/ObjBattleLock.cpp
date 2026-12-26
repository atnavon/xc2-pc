#include "ObjBattleLock.h"

#include "Binary.h"

#include "fw/EffectManager.h"

#include "gf/GfDataUtil.h"
#include "gf/GfGameManager.h"

gmk::ObjBattleLock::ObjBattleLock()
{
}

gmk::ObjBattleLock::~ObjBattleLock()
{
	gmk::ObjBattleLock::Dispose();
}

void gmk::ObjBattleLock::Dispose()
{
	DisposeEffect(false);
	DisposeCollision();

	gmk::Obj::Dispose();
}

void gmk::ObjBattleLock::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	if (not IsActive())
	{
		if (Collision.IsValid() and (GfDataUtil::GetScenario() != GF_SCENARIO(7, 39) or not GfGameManager::IsBattle()))
		{
			DisposeCollision();
			DisposeEffect(true);
		}
	}
	else if (not Collision.IsValid() and GfGameManager::IsEnableCreateBattleLock())
	{
		CreateCollision();
		CreateEffect();
	}

	if (EffectHandle)
	{
		fw::EffectManager::Get().SetDisp(EffectHandle, not GfGameManager::IsPlayEvent());
	}
}

void gmk::ObjBattleLock::CreateCollision()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	Collision.Create(this, true);
}

void gmk::ObjBattleLock::DisposeCollision()
{
	Collision.Dispose();
}

void gmk::ObjBattleLock::CreateEffect()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeEffect(false);

	const char* EffectName = nullptr;

	switch (GetShapeType())
	{
		case gmk::ShapeType_Capsule:
			EffectName = (GetBinData().Type != 0) ? "cmn_204_000" : "cmn_204_010";
			break;
		case gmk::ShapeType_Box:
			EffectName = (GetBinData().Type != 0) ? "cmn_204_001" : "cmn_204_011";
			break;
	}

	if (EffectName == nullptr)
	{
		return;
	}

	fw::EffectParams EffectParams;

	EffectParams.Matrix = GetMatrix(false);
	EffectParams.Category = fw::EffectCategory_Field;

	EffectHandle = fw::EffectManager::Get().Create(EffectName, EffectParams);
}

void gmk::ObjBattleLock::DisposeEffect(bool bInFadeOut)
{
	if (EffectHandle)
	{
		fw::EffectManager& EffectManager = fw::EffectManager::Get();

		if (bInFadeOut)
		{
			if (EffectManager.GetDeadType(EffectHandle))
			{
				EffectManager.Dead(EffectHandle);
			}
			else
			{
				EffectManager.FadeOut(EffectHandle, 5);
			}
		}
		else
		{
			fw::EffectManager::Get().Remove(EffectHandle);
		}

		EffectHandle = fw::EffectHandle();
	}
}

void gmk::ObjBattleLock::IncActiveCount()
{
	ActiveCount++;
}

void gmk::ObjBattleLock::DecActiveCount()
{
	MM_ASSERT(ActiveCount > 0);

	ActiveCount--;
}

bool gmk::ObjBattleLock::IsActive() const
{
	return ActiveCount != 0;
}
