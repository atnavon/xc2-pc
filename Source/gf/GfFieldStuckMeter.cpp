#include "GfFieldStuckMeter.h"

#include "fw/ColiMoveObj.h"

GfFieldStuckMeter::GfFieldStuckMeter()
{
}

GfFieldStuckMeter::~GfFieldStuckMeter()
{
	Dispose();
}

void GfFieldStuckMeter::Create(const GfFieldStuckMeterParams& InParams)
{
	Params = InParams;

	const fw::ColiShape& ColiShape = Params.ColiObj->GetShape();

	if (ColiShape.Type == fw::ColiShapeType_Char)
	{
		DefaultCharRadius = ColiShape.Char.Radius;
		DefaultCharHeight = ColiShape.Char.Height;
	}
	else
	{
		DefaultScale = InParams.ColiObj->GetScale();
	}

	Position = mm::Mat44::GetTranslation(InParams.ColiObj->GetMatrix());
	MovePosition = Position;
	StuckElapsed = 0.0f;
	UnstuckElapsed = 0.0f;
}

void GfFieldStuckMeter::Dispose()
{
	Params = GfFieldStuckMeterParams();
}

void GfFieldStuckMeter::Update(float InDeltaTime)
{
	if (InDeltaTime <= 0.0f or not Params.ColiObj)
	{
		return;
	}

	bool bUnstuck = false;

	if (CheckStuck(InDeltaTime))
	{
		StuckElapsed += InDeltaTime;
		UnstuckElapsed = 0.0f;
	}
	else
	{
		UnstuckElapsed += InDeltaTime;

		if (UnstuckElapsed > 3.0f)
		{
			bUnstuck = true;

			StuckElapsed = 0.0f;
		}
	}

	if (Params.ColiObj->GetType() == fw::ColiObjType_Movable)
	{
		if (IsStuck())
		{
			const fw::ColiShape& ColiShape = Params.ColiObj->GetShape();
			float ScaleRate = mm::Math::Pow(0.99f, ml::TimeToFrame(InDeltaTime));

			if (ColiShape.Type == fw::ColiShapeType_Char)
			{
				Params.ColiObj->ResetCharacter(mm::Math::Max(ColiShape.Char.Height * ScaleRate, 0.05f), mm::Math::Max(ColiShape.Char.Radius * ScaleRate, 0.05f));
			}
			else
			{
				Params.ColiObj->SetScale(mm::Math::Max(Params.ColiObj->GetScale() * ScaleRate, 0.05f));
			}
		}
		else if (bUnstuck)
		{
			const fw::ColiShape& ColiShape = Params.ColiObj->GetShape();
			float ScaleRate = mm::Math::Pow(1.1f, ml::TimeToFrame(InDeltaTime));

			if (ColiShape.Type == fw::ColiShapeType_Char)
			{
				Params.ColiObj->ResetCharacter(mm::Math::Min(ColiShape.Char.Height * ScaleRate, DefaultCharHeight), mm::Math::Min(ColiShape.Char.Radius * ScaleRate, DefaultCharRadius));
			}
			else
			{
				Params.ColiObj->SetScale(mm::Math::Min(Params.ColiObj->GetScale() * ScaleRate, DefaultScale));
			}
		}
	}
}

bool GfFieldStuckMeter::CheckStuck(float InDeltaTime)
{
	if (Params.ColiObj->GetType() != fw::ColiObjType_Movable)
	{
		return false;
	}

	if (mm::Math::IsNearlyZero(mm::Vec3::LengthXZ(Params.ColiObj->GetMoveVector())))
	{
		return false;
	}

	mm::Vec3 PrevPosition = Position;
	mm::Vec3 PrevMovePosition = MovePosition;

	Position = mm::Mat44::GetTranslation(Params.ColiObj->GetMatrix());
	MovePosition = (PrevPosition + Position) * 0.5f;

	return mm::Vec3::DistanceSqr(PrevMovePosition, MovePosition) < mm::Math::Sqr(Params.StuckDistance * InDeltaTime);
}

bool GfFieldStuckMeter::IsStuck() const
{
	return StuckElapsed >= Params.StuckTime;
}
