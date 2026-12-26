#include "GfFieldMoveSpeed.h"

#include "GfComAsm.h"
#include "GfObj.h"
#include "GfObjAcc.h"

#include "anm/Util.h"

GfFieldMoveSpeed::GfFieldMoveSpeed()
{
}

GfFieldMoveSpeed::~GfFieldMoveSpeed()
{
}

void GfFieldMoveSpeed::Create(const GfFieldMoveSpeedParams& InParams)
{
	Dispose();

	Params = InParams;

	if (GfComAsm* AsmComponent = GetAsmComponent())
	{
		const anm::AsmData* AsmData = AsmComponent->GetResource();

		if (not AsmData)
		{
			Dispose();

			return;
		}

		anm::Util::GetAsmVariableMinMax(AsmData, STATE_NAME, VARIABLE_NAME, SpeedMin, SpeedMax);

		SpeedMin = mm::Math::Max(SpeedMin, MM_SMALL_FLOAT);
		SpeedMax = mm::Math::Max(SpeedMax, SpeedMin);
	}

	SetSpeedKmph(SpeedMin, 0.0f);
}

void GfFieldMoveSpeed::Dispose()
{
	Params = GfFieldMoveSpeedParams();
}

void GfFieldMoveSpeed::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	SpeedTween.Update(InDeltaTime);
	Speed = SpeedTween.GetValue();

	if (GfComAsm* AsmComponent = GetAsmComponent())
	{
		AsmComponent->SetVariableFloat(VARIABLE_NAME, Speed);

		float AnimSpeed;

		if (SpeedMin < MM_SMALL_FLOAT)
		{
			AnimSpeed = 0.0f;
		}
		else if (Speed < SpeedMin)
		{
			AnimSpeed = Speed / SpeedMin;
		}
		else if (Speed > SpeedMax)
		{
			AnimSpeed = Speed / SpeedMax;
		}
		else
		{
			AnimSpeed = 1.0f;
		}

		AsmComponent->SetSpeed(AnimSpeed);
	}
}

void GfFieldMoveSpeed::SetSpeedKmph(float InValue, float InTweenDuration)
{
	SpeedTween.Setup(Speed, InValue, InTweenDuration);
}

GfComAsm* GfFieldMoveSpeed::GetAsmComponent()
{
	GfObjAcc ObjAcc(Params.ObjHandle);

	if (GfObj* Obj = ObjAcc.GetObj())
	{
		return Obj->GetAsmComponent();
	}

	return nullptr;
}

float GfFieldMoveSpeed::GetSpeedMin() const
{
	return SpeedMin;
}

float GfFieldMoveSpeed::GetSpeedMax() const
{
	return SpeedMax;
}

float GfFieldMoveSpeed::GetSpeedKmph() const
{
	return Speed;
}

float GfFieldMoveSpeed::GetSpeedMps() const
{
	return mm::Math::KmphToMps(Speed);
}

bool GfFieldMoveSpeed::IsValid() const
{
	return Params.ObjHandle != GfObjHandle();
}
