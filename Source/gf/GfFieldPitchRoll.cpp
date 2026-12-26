#include "GfFieldPitchRoll.h"

#include "GfComIk.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"

#include "fw/RotateIkSolver.h"

#include "gmk/RouteNavi.h"

GfFieldPitchRoll::GfFieldPitchRoll()
{
}

GfFieldPitchRoll::~GfFieldPitchRoll()
{
}

void GfFieldPitchRoll::Create(const GfFieldPitchRollParams& InParams)
{
	Dispose();

	Params = InParams;
	UpdateFunc = &GfFieldPitchRoll::SeqInit;
}

void GfFieldPitchRoll::Dispose()
{
	Params = GfFieldPitchRollParams();
	IkSolver = nullptr;
	UpdateFunc = nullptr;
}

void GfFieldPitchRoll::Update(gmk::RouteNavi* InGmkRouteNavi, float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	UpdateFunc.TryInvoke(this, InGmkRouteNavi, InDeltaTime);
}

void GfFieldPitchRoll::SeqInit(gmk::RouteNavi* InGmkRouteNavi, float InDeltaTime)
{
	if (GfObj* Obj = GfObjUtil::GetObj(Params.ObjHandle))
	{
		if (GfComIk* IkComponent = Obj->GetIkComponent())
		{
			IkSolver = mm::RTTI::Cast<fw::RotateIkSolver>(IkComponent->GetSolver(GfIkSolverSlot_Rotate));

			if (IkSolver)
			{
				IkSolver->FadeIn(0.0f);

				UpdateFunc = &GfFieldPitchRoll::SeqUpdate;
			}
		}
	}
	else
	{
		Dispose();
	}
}

void GfFieldPitchRoll::SeqUpdate(gmk::RouteNavi* InGmkRouteNavi, float InDeltaTime)
{
	float Alpha = mm::Math::RateAlpha(0.1f, ml::TimeToFrame(InDeltaTime));

	if (Params.bPitchUp or Params.bPitchDown)
	{
		GfObjAcc ObjAcc(Params.ObjHandle);

		if (not ObjAcc.GetObj())
		{
			Dispose();

			return;
		}

		if (bDisablePitch)
		{
			Pitch = mm::Math::Lerp(Pitch, 0.0f, Alpha);
		}
		else
		{
			mm::Vec3 MoveDir = mm::Vec3::Normalize(InGmkRouteNavi->GetGoalPosition() - ObjAcc.GetWorldTransform().Position);
			mm::Vec3 MoveDir2D = mm::Vec3::NormalizeXZ(MoveDir);
			float TargetPitch = mm::Vec3::Angle(MoveDir, MoveDir2D);

			if (MoveDir.Y > 0.0f)
			{
				if (Params.bPitchUp)
				{
					Pitch = mm::Math::Lerp(Pitch, -TargetPitch, Alpha);
				}
			}
			else
			{
				if (Params.bPitchDown)
				{
					Pitch = mm::Math::Lerp(Pitch, TargetPitch, Alpha);
				}
			}
		}
	}

	if (Params.bRoll)
	{
		if (bDisableRoll)
		{
			Roll = mm::Math::Lerp(Roll, 0.0f, Alpha);
		}
		else
		{
			float CurveAlpha = InGmkRouteNavi->GetCurveAlpha();

			if (CurveAlpha > 0.5f)
			{
				CurveAlpha = 1.0f - CurveAlpha;
			}

			float TargetRoll = -mm::Math::Clamp(CurveAlpha * InGmkRouteNavi->GetCurveAngle(), -MM_HALF_PI, MM_HALF_PI);

			Roll = mm::Math::Lerp(Roll, TargetRoll, Alpha);
		}
	}

	IkSolver->SetTarget(mm::Vec3(Pitch, 0.0f, Roll));
}

void GfFieldPitchRoll::SetEnablePitch(bool bInEnable)
{
	bDisablePitch = not bInEnable;
}

void GfFieldPitchRoll::SetEnableRoll(bool bInEnable)
{
	bDisableRoll = not bInEnable;
}

bool GfFieldPitchRoll::IsValid() const
{
	return Params.ObjHandle != GfObjHandle();
}

float GfFieldPitchRoll::GetPitch() const
{
	return Pitch;
}

float GfFieldPitchRoll::GetRoll() const
{
	return Roll;
}
