#include "GfFieldEnemyMoveSpeed.h"

#include "GfComAsm.h"
#include "GfObj.h"
#include "GfObjAcc.h"

#include "anm/Util.h"

GfFieldEnemyMoveSpeed::GfFieldEnemyMoveSpeed()
{
}

GfFieldEnemyMoveSpeed::~GfFieldEnemyMoveSpeed()
{
}

void GfFieldEnemyMoveSpeed::Create(const GfEnemyFieldMoveSpeedParams& InParams)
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

	Reset();
}

void GfFieldEnemyMoveSpeed::Dispose()
{
	Params = GfEnemyFieldMoveSpeedParams();
}

void GfFieldEnemyMoveSpeed::Update(float InDeltaTime)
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
	}
}

void GfFieldEnemyMoveSpeed::Reset()
{
	SetSpeedKmph(SpeedMin, 0.0f);
}

void GfFieldEnemyMoveSpeed::SetSpeedKmph(float InValue, float InAcceleration)
{
	Speed = SpeedTween.GetValue();
	SpeedTween.Setup(Speed, InValue, InAcceleration);
}

GfComAsm* GfFieldEnemyMoveSpeed::GetAsmComponent()
{
	GfObjAcc ObjAcc(Params.ObjHandle);

	if (GfObj* Obj = ObjAcc.GetObj())
	{
		return Obj->GetAsmComponent();
	}

	return nullptr;
}

float GfFieldEnemyMoveSpeed::GetSpeedMin() const
{
	return SpeedMin;
}

float GfFieldEnemyMoveSpeed::GetSpeedMax() const
{
	return SpeedMax;
}

float GfFieldEnemyMoveSpeed::GetSpeedKmph() const
{
	return Speed;
}

float GfFieldEnemyMoveSpeed::GetSpeedMps() const
{
	return mm::Math::KmphToMps(Speed);
}

bool GfFieldEnemyMoveSpeed::IsValid() const
{
	return Params.ObjHandle != GfObjHandle();
}
