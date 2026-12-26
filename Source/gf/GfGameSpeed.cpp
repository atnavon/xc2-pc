#include "GfGameSpeed.h"

#include "GfObjCommon.h"

#include "fw/Framework.h"

void GfGameSpeed::Clear()
{
	This->IntervalSpeed = 1.0f;
	This->IntervalRemaining = 0.0f;
}

void GfGameSpeed::Update(const fw::UpdateInfo& InUpdateInfo)
{
	This->UpdateLayerSpeeds(InUpdateInfo);
}

void GfGameSpeed::SetSpeed(GfGameSpeedType InType, float InSpeed)
{
	if (InSpeed < 0.0f)
	{
		InSpeed = 1.0f;
	}

	if (This->Speeds[InType].BaseSpeed != InSpeed)
	{
		This->Speeds[InType].BaseSpeed = InSpeed;
		This->Speeds[InType].bDirty = true;
	}
}

void GfGameSpeed::SetIntervalSpeed(float InSpeed, float InDuration)
{
	This->IntervalSpeed = InSpeed;
	This->IntervalRemaining = InDuration;
}

void GfGameSpeed::SetGlobalSpeed(float InSpeed)
{
	SetSpeed(GfGameSpeedType_Global, InSpeed);
}

void GfGameSpeed::SetPlaySpeed(float InSpeed)
{
	SetSpeed(GfGameSpeedType_Play, InSpeed);
}

void GfGameSpeed::SetSalvageSpeed(float InSpeed)
{
	This->Speeds[GfGameSpeedType_Game].SalvageSpeed = InSpeed;
	This->Speeds[GfGameSpeedType_Event].SalvageSpeed = InSpeed;
	This->Speeds[GfGameSpeedType_Game].bDirty = true;
	This->Speeds[GfGameSpeedType_Event].bDirty = true;
}

void GfGameSpeed::SetSalvageCharacterSpeed(float InSpeed)
{
	This->Speeds[GfGameSpeedType_Event].SalvageSpeed = InSpeed;
	This->Speeds[GfGameSpeedType_Event].bDirty = true;
}

void GfGameSpeed::SetLayerSpeed(GfObjLayer InLayer, float InSpeed)
{
	switch (InLayer)
	{
		case GfObjLayer_Field:
			SetSpeed(GfGameSpeedType_Field, InSpeed);
			break;
		case GfObjLayer_Stop1:
			SetSpeed(GfGameSpeedType_Stop, InSpeed);
			break;
		case GfObjLayer_Game1:
			SetSpeed(GfGameSpeedType_Game, InSpeed);
			break;
		case GfObjLayer_Event1:
			SetSpeed(GfGameSpeedType_Event, InSpeed);
			break;
		case GfObjLayer_UI1:
			SetSpeed(GfGameSpeedType_UI, InSpeed);
			break;
	}
}

float GfGameSpeed::GetSpeed(GfGameSpeedType InType)
{
	return This->Speeds[InType].Speed;
}

float GfGameSpeed::GetGlobalSpeed()
{
	return GetSpeed(GfGameSpeedType_Global);
}

float GfGameSpeed::GetPlaySpeed()
{
	return GetSpeed(GfGameSpeedType_Play);
}

float GfGameSpeed::GetLayerSpeed(GfObjLayer InLayer)
{
	switch (InLayer)
	{
		case GfObjLayer_Field:
			return GetSpeed(GfGameSpeedType_Field);
		case GfObjLayer_Stop1:
			return GetSpeed(GfGameSpeedType_Stop);
		case GfObjLayer_Game1:
			return GetSpeed(GfGameSpeedType_Game);
		case GfObjLayer_Event1:
			return GetSpeed(GfGameSpeedType_Event);
		case GfObjLayer_UI1:
			return GetSpeed(GfGameSpeedType_UI);
	}

	return 1.0f;
}

GfGameSpeed::GfGameSpeed()
{
}

GfGameSpeed::~GfGameSpeed()
{
}

void GfGameSpeed::UpdateLayerSpeeds(const fw::UpdateInfo& InUpdateInfo)
{
	bool bInterval = false;

	if (IntervalRemaining > 0.0f)
	{
		IntervalRemaining -= InUpdateInfo.ElapsedGameTime;

		if (IntervalRemaining <= 0.0f)
		{
			IntervalSpeed = Speeds[GfGameSpeedType_Game].BaseSpeed;
			IntervalRemaining = 0.0f;
		}

		bInterval = true;
	}

	if (bInterval or Speeds[GfGameSpeedType_Play].bDirty or Speeds[GfGameSpeedType_Game].bDirty or Speeds[GfGameSpeedType_Stop].bDirty)
	{
		Speeds[GfGameSpeedType_Play].bDirty = false;
		Speeds[GfGameSpeedType_Game].bDirty = false;
		Speeds[GfGameSpeedType_Stop].bDirty = false;
		Speeds[GfGameSpeedType_Play].Speed = Speeds[GfGameSpeedType_Play].BaseSpeed;
		Speeds[GfGameSpeedType_Game].Speed = mm::Math::Max((bInterval ? IntervalSpeed : Speeds[GfGameSpeedType_Game].BaseSpeed) * Speeds[GfGameSpeedType_Game].SalvageSpeed * Speeds[GfGameSpeedType_Play].BaseSpeed, MM_SMALL_FLOAT);
		Speeds[GfGameSpeedType_Stop].Speed = mm::Math::Max((bInterval ? IntervalSpeed : Speeds[GfGameSpeedType_Stop].BaseSpeed) * Speeds[GfGameSpeedType_Stop].SalvageSpeed * Speeds[GfGameSpeedType_Play].SalvageSpeed, MM_SMALL_FLOAT);
		Speeds[GfGameSpeedType_Field].Speed = Speeds[GfGameSpeedType_Game].Speed;

		fw::Framework::Get().SetLayerUpdateSpeed(GfObjLayer_Field, Speeds[GfGameSpeedType_Field].Speed);
		fw::Framework::Get().SetLayerUpdateSpeed(GfObjLayer_Game1, Speeds[GfGameSpeedType_Game].Speed);
		fw::Framework::Get().SetLayerUpdateSpeed(GfObjLayer_Game2, Speeds[GfGameSpeedType_Game].Speed);
		fw::Framework::Get().SetLayerUpdateSpeed(GfObjLayer_Game3, Speeds[GfGameSpeedType_Game].Speed);
		fw::Framework::Get().SetLayerUpdateSpeed(GfObjLayer_Stop1, Speeds[GfGameSpeedType_Stop].Speed);
		fw::Framework::Get().SetLayerUpdateSpeed(GfObjLayer_Stop2, Speeds[GfGameSpeedType_Stop].Speed);
		fw::Framework::Get().SetLayerUpdateSpeed(GfObjLayer_Stop3, Speeds[GfGameSpeedType_Stop].Speed);
	}

	if (Speeds[GfGameSpeedType_Event].bDirty)
	{
		Speeds[GfGameSpeedType_Event].bDirty = false;
		Speeds[GfGameSpeedType_Event].Speed = Speeds[GfGameSpeedType_Event].BaseSpeed * Speeds[GfGameSpeedType_Event].SalvageSpeed;

		fw::Framework::Get().SetLayerUpdateSpeed(GfObjLayer_Event1, Speeds[GfGameSpeedType_Event].Speed);
		fw::Framework::Get().SetLayerUpdateSpeed(GfObjLayer_Event2, Speeds[GfGameSpeedType_Event].Speed);
		fw::Framework::Get().SetLayerUpdateSpeed(GfObjLayer_Event3, Speeds[GfGameSpeedType_Event].Speed);
	}

	if (Speeds[GfGameSpeedType_UI].bDirty)
	{
		Speeds[GfGameSpeedType_UI].bDirty = false;
		Speeds[GfGameSpeedType_UI].Speed = mm::Math::Max(Speeds[GfGameSpeedType_UI].BaseSpeed * Speeds[GfGameSpeedType_UI].SalvageSpeed, MM_SMALL_FLOAT);

		fw::Framework::Get().SetLayerUpdateSpeed(GfObjLayer_UI1, Speeds[GfGameSpeedType_UI].Speed);
		fw::Framework::Get().SetLayerUpdateSpeed(GfObjLayer_UI2, Speeds[GfGameSpeedType_UI].Speed);
		fw::Framework::Get().SetLayerUpdateSpeed(GfObjLayer_UI3, Speeds[GfGameSpeedType_UI].Speed);
	}

	if (Speeds[GfGameSpeedType_Field].bDirty)
	{
		Speeds[GfGameSpeedType_Field].bDirty = false;
		Speeds[GfGameSpeedType_Field].Speed = mm::Math::Max(Speeds[GfGameSpeedType_Play].BaseSpeed * Speeds[GfGameSpeedType_Field].BaseSpeed * Speeds[GfGameSpeedType_Field].SalvageSpeed, MM_SMALL_FLOAT);

		fw::Framework::Get().SetLayerUpdateSpeed(GfObjLayer_Field, Speeds[GfGameSpeedType_Field].Speed);
	}

	if (Speeds[GfGameSpeedType_Global].bDirty)
	{
		Speeds[GfGameSpeedType_Global].bDirty = false;
		Speeds[GfGameSpeedType_Global].Speed = Speeds[GfGameSpeedType_Global].BaseSpeed;

		fw::Framework::Get().SetUpdateSpeed(mm::Math::Max(Speeds[GfGameSpeedType_Global].Speed, MM_SMALL_FLOAT));
	}
}
