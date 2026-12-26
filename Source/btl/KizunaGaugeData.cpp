#include "KizunaGaugeData.h"

#include "DataManager.h"
#include "Utility.h"

#include "gf/GfBdat_BTL_Bl_KizunaBase.h"
#include "gf/GfBdat_BTL_Kizuna.h"

btl::KizunaGaugeData::KizunaGaugeData()
{
}

btl::KizunaGaugeData::~KizunaGaugeData()
{
}

void btl::KizunaGaugeData::Initialize(uint32 InKizunaBaseId)
{
	BaseId = InKizunaBaseId;
}

void btl::KizunaGaugeData::UpdateBuddy(float InDeltaTime, uint32 InTrustRank, bool bInKizunaLink)
{
	bool bNoFluctuateUp = Flags.Test(btl::KizunaGaugeFlag_NoFluctuateUp);
	bool bNoFluctuateDown = Flags.Test(btl::KizunaGaugeFlag_NoFluctuateDown);

	Update();

	btl::KizunaGaugeFluctuateType NewGaugeFluctuateType = btl::KizunaGaugeFluctuateType_None;

	if (bInKizunaLink)
	{
		if (not bNoFluctuateUp)
		{
			NewGaugeFluctuateType = btl::KizunaGaugeFluctuateType_Up;
		}
	}
	else if (GetKizunaStage() != 0)
	{
		if (not bNoFluctuateDown)
		{
			NewGaugeFluctuateType = btl::KizunaGaugeFluctuateType_Down;
		}
	}
	else
	{
		NewGaugeFluctuateType = btl::KizunaGaugeFluctuateType_Recover;
	}

	Update();

	if (GaugeFluctuateType != NewGaugeFluctuateType)
	{
		GaugeFluctuateType = NewGaugeFluctuateType;
		ElapsedTime = 0.0f;
	}

	if (GaugeFluctuateType != btl::KizunaGaugeFluctuateType_None)
	{
		ElapsedTime += InDeltaTime;

		if (ElapsedTime >= 1.0f)
		{
			ElapsedTime -= 1.0f;

			btl::KizunaFluctuateType FluctuateType = btl::KizunaFluctuateType_None;

			if (GaugeFluctuateType == btl::KizunaGaugeFluctuateType_Up)
			{
				FluctuateType = btl::KizunaFluctuateType_Link;
			}
			else if (GaugeFluctuateType == btl::KizunaGaugeFluctuateType_Down)
			{
				FluctuateType = btl::KizunaFluctuateType_LinkLoss;
			}
			else if (GaugeFluctuateType == btl::KizunaGaugeFluctuateType_Recover)
			{
				FluctuateType = btl::KizunaFluctuateType_LinkRecover;
			}

			AddGauge(btl::Utility::GetKizunaFluctuateValue(FluctuateType, InTrustRank), false);
		}
	}
}

void btl::KizunaGaugeData::UpdateReserve(float InDeltaTime)
{
	Update();

	if (GaugeValue >= 400.0f)
	{
		ElapsedTime = 0.0f;
	}
	else
	{
		ElapsedTime += InDeltaTime;

		if (ElapsedTime >= 1.0f)
		{
			ElapsedTime -= 1.0f;

			float GaugeAdd;

			if (GaugeValue > 0.0f)
			{
				GaugeAdd = 5.0f;
			}
			else
			{
				GaugeAdd = 10.0f;
			}

			if (GaugeValue + GaugeAdd > 400.0f)
			{
				GaugeAdd = 400.0f - GaugeValue;
			}

			AddGauge(GaugeAdd, false);
		}
	}
}

void btl::KizunaGaugeData::Update()
{
	if (GaugeMax != btl::KIZUNA_GAUGE_MAX)
	{
		SetGauge(GaugeValue);
	}

	Stage = NO_INDEX;

	if (GaugeValue < btl::KIZUNA_GAUGE_MAX)
	{
		Flags.Clear(btl::KizunaGaugeFlag_Max);
	}

	Flags.Clear(btl::KizunaGaugeFlag_NoFluctuateUp);
	Flags.Clear(btl::KizunaGaugeFlag_NoFluctuateDown);
}

void btl::KizunaGaugeData::SetLockAdd(bool bInEnable)
{
	Flags.Set(btl::KizunaGaugeFlag_LockAdd, bInEnable);
}

void btl::KizunaGaugeData::SetLock(bool bInEnable)
{
	Flags.Set(btl::KizunaGaugeFlag_Lock, bInEnable);
}

void btl::KizunaGaugeData::SetNoFluctuateUp()
{
	Flags.Set(btl::KizunaGaugeFlag_NoFluctuateUp);
}

void btl::KizunaGaugeData::SetNoFluctuateDown()
{
	Flags.Set(btl::KizunaGaugeFlag_NoFluctuateDown);
}

void btl::KizunaGaugeData::ResetElapsed()
{
	ElapsedTime = 0.0f;
}

void btl::KizunaGaugeData::ResetGauge(uint32 InGroupIndex, bool bInPouchBuff)
{
	float DefaultValue = BTL_Bl_KizunaBase_KizunaDef(BaseId);

	if (InGroupIndex < btl::PLAYER_GROUP_MAX and bInPouchBuff)
	{
		DefaultValue += btl::DataManager::GetPouchBuffParam(btl::PouchBuffType_BaseKizunaUp, InGroupIndex);
	}

	Flags.Clear(btl::KizunaGaugeFlag_Lock);

	SetGauge(DefaultValue);
}

void btl::KizunaGaugeData::ResetTimingFlag()
{
	Flags.Clear(btl::KizunaGaugeFlag_NowMax);
	Flags.Clear(btl::KizunaGaugeFlag_NowMin);
}

void btl::KizunaGaugeData::SetKizunaMax(uint32 InMax)
{
	GaugeMax = mm::Math::Clamp(InMax, 0, btl::KIZUNA_GAUGE_MAX);

	if (GaugeValue > GaugeMax)
	{
		bool bWasLock = Flags.Test(btl::KizunaGaugeFlag_Lock);

		Flags.Clear(btl::KizunaGaugeFlag_Lock);

		SetGauge(GaugeMax);

		Flags.Set(btl::KizunaGaugeFlag_Lock, bWasLock);
	}
}

void btl::KizunaGaugeData::SetGauge(float InValue)
{
	if (Flags.Test(btl::KizunaGaugeFlag_Lock))
	{
		return;
	}

	if (Flags.Test(btl::KizunaGaugeFlag_LockAdd) and InValue > GaugeValue)
	{
		return;
	}

	InValue = mm::Math::Min(InValue, GaugeMax);

	if (InValue <= 0.0f)
	{
		if (GaugeValue > 0.0f)
		{
			Flags.Set(btl::KizunaGaugeFlag_NowMin);
		}

		GaugeValue = 0.0f;
		GaugeAccum = 0.0f;
		Flags.Clear(btl::KizunaGaugeFlag_Max);
	}
	else if (InValue >= btl::KIZUNA_GAUGE_MAX)
	{
		if (Flags.Test(btl::KizunaGaugeFlag_Max))
		{
			if (GaugeValue < btl::KIZUNA_GAUGE_MAX)
			{
				Flags.Set(btl::KizunaGaugeFlag_NowMax);
			}

			GaugeValue = btl::KIZUNA_GAUGE_MAX;
			GaugeAccum = btl::KIZUNA_GAUGE_MAX;
		}
		else
		{
			GaugeValue = btl::KIZUNA_GAUGE_MAX - 1;
			GaugeAccum = -1.0f;
		}
	}
	else
	{
		GaugeAccum = -1.0f;
		GaugeValue = InValue;
		Flags.Clear(btl::KizunaGaugeFlag_Max);
	}

	Stage = NO_INDEX;
}

void btl::KizunaGaugeData::AddGauge(float InValue, bool bInRev)
{
	if (Flags.Test(btl::KizunaGaugeFlag_LockAdd) and InValue > 0.0f)
	{
		return;
	}

	if (bInRev)
	{
		uint8 RevValue;

		if (InValue >= 0.0f)
		{
			RevValue = BTL_Bl_KizunaBase_KizunaUpRev(BaseId);
		}
		else
		{
			RevValue = BTL_Bl_KizunaBase_KizunaDownRev(BaseId);
		}

		InValue *= (RevValue + 100) / 100.0f;
	}

	if (GaugeValue >= btl::KIZUNA_GAUGE_MAX)
	{
		GaugeAccum += InValue;

		if (InValue >= 0.0f)
		{
			GaugeAccum = mm::Math::Min(GaugeAccum, btl::KIZUNA_GAUGE_MAX);
		}
		else if (GaugeAccum <= 800.0f)
		{
			SetGauge(GaugeAccum);
		}
	}
	else if (GaugeValue <= 0.0f)
	{
		GaugeAccum += InValue;

		if (InValue < 0.0f)
		{
			GaugeAccum = mm::Math::Max(GaugeAccum, 0.0f);
		}
		else if (GaugeAccum >= btl::KIZUNA_GAUGE_MIN)
		{
			SetGauge(GaugeAccum);
		}
	}
	else
	{
		SetGauge(GaugeValue + InValue);
	}
}

void btl::KizunaGaugeData::SetGaugeMax()
{
	Flags.Set(btl::KizunaGaugeFlag_Max);

	SetGauge(btl::KIZUNA_GAUGE_MAX);
}

void btl::KizunaGaugeData::SetStage(uint32 InStage, float InRate)
{
	float Rate = mm::Math::Sat(InRate);
	uint32 KizunaId = btl::Utility::KizunaStageToId(InStage);
	float StageMin = BTL_Kizuna_KizunaMin(KizunaId);
	float StageMax = BTL_Kizuna_KizunaMax(KizunaId);

	SetGauge(mm::Math::Min(mm::Math::Lerp(StageMax, StageMin, Rate), StageMax));
}

uint32 btl::KizunaGaugeData::GetKizunaStage(float* OutAlpha)
{
	if (Stage == NO_INDEX)
	{
		Stage = btl::Utility::GetKizunaStage(mm::Math::Trunc(GaugeValue), &StageAlpha);
	}

	if (OutAlpha)
	{
		*OutAlpha = StageAlpha;
	}

	return Stage;
}

float btl::KizunaGaugeData::GetGauge() const
{
	return GaugeValue;
}

bool btl::KizunaGaugeData::IsNowMax() const
{
	return Flags.Test(btl::KizunaGaugeFlag_NowMax);
}

bool btl::KizunaGaugeData::IsNowMin() const
{
	return Flags.Test(btl::KizunaGaugeFlag_NowMin);
}

bool btl::KizunaGaugeData::IsMax() const
{
	return Flags.Test(btl::KizunaGaugeFlag_Max);
}
