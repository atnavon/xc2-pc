#include "GfFieldLookIk.h"

#include "GfComIk.h"
#include "GfGameManager.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "GfObjUtil.h"

#include "bdat/Sheet.h"

#include "fw/IkSolver.h"
#include "fw/LookAtIkSolver.h"
#include "fw/LookIkSolver.h"

#include "gmk/Common.h"
#include "gmk/Util.h"

GfFieldLookIk::GfFieldLookIk()
{
}

GfFieldLookIk::~GfFieldLookIk()
{
	Dispose();
}

void GfFieldLookIk::Create(const GfFieldLookIkParams& InParams)
{
	Dispose();

	Params = InParams;

	if (uint32 Type = InParams.Sheet->GetUInt8Check("LookAt", InParams.Id))
	{
		DistanceMax = InParams.Sheet->GetUInt16Check("LookAtRange", InParams.Id);

		switch (Type)
		{
			case 1:
				SolverSlot = GfIkSolverSlot_LookAt;
				bEnable = true;
				break;
			case 2:
				SolverSlot = GfIkSolverSlot_Look;
				bEnable = true;
				break;
			default:
				Dispose();
				break;
		}
	}
	else
	{
		bEnable = false;
	}
}

void GfFieldLookIk::Dispose()
{
	if (not Params.ObjHandle)
	{
		return;
	}

	GfObjAcc ObjAcc(Params.ObjHandle);

	if (not ObjAcc.IsDestroy() and not ObjAcc.TestFlag(GfObjFlag_Out))
	{
		if (GfObj* Obj = ObjAcc.GetObj())
		{
			if (GfComIk* IkComponent = Obj->GetIkComponent())
			{
				if (fw::LookIkSolver* Solver = IkComponent->GetSolver<fw::LookIkSolver>(SolverSlot))
				{
					Solver->FadeOut(FadeDuration);
				}
			}
		}
	}

	Params = GfFieldLookIkParams();
}

void GfFieldLookIk::Update(float InDeltaTime)
{
	if (not Params.ObjHandle or not bEnable)
	{
		return;
	}

	GfObjAcc ObjAcc(Params.ObjHandle);

	if (GfObj* Obj = ObjAcc.GetObj())
	{
		if (GfComIk* IkComponent = Obj->GetIkComponent())
		{
			if (SolverSlot == GfIkSolverSlot_LookAt)
			{
				if (fw::LookIkSolver* LookSolver = IkComponent->GetSolver<fw::LookIkSolver>(GfIkSolverSlot_Look))
				{
					if (fw::LookAtIkSolver* LookAtSolver = LookSolver->GetLookAtSolver())
					{
						UpdateSolver(LookAtSolver, InDeltaTime);
					}
				}
			}
			else if (SolverSlot == GfIkSolverSlot_Look)
			{
				if (fw::LookIkSolver* LookSolver = IkComponent->GetSolver<fw::LookIkSolver>(GfIkSolverSlot_Look))
				{
					UpdateSolver(LookSolver, InDeltaTime);
				}
			}
		}
	}
	else
	{
		Dispose();
	}
}

void GfFieldLookIk::UpdateSolver(fw::LookIkSolver* InSolver, float InDeltaTime)
{
	mm::Vec3 NewTargetPos;

	if (FindTargetPos(NewTargetPos))
	{
		if (not InSolver->IsFade())
		{
			bool bNewInRange = IsInRange(NewTargetPos);

			if (not bInRange and bNewInRange)
			{
				InSolver->FadeIn(FadeDuration);
			}
			else if (bInRange and not bNewInRange)
			{
				InSolver->FadeOut(FadeDuration);
			}

			bInRange = bNewInRange;
		}
	}

	TargetPos = mm::Vec3::Lerp(TargetPos, NewTargetPos, mm::Math::RateAlpha(0.2f, ml::TimeToFrame(InDeltaTime)));

	InSolver->SetTarget(TargetPos);
}

void GfFieldLookIk::UpdateSolver(fw::LookAtIkSolver* InSolver, float InDeltaTime)
{
	mm::Vec3 NewTargetPos;

	if (FindTargetPos(NewTargetPos))
	{
		if (not InSolver->IsFade())
		{
			bool bNewInRange = IsInRange(NewTargetPos);

			if (not bInRange and bNewInRange)
			{
				InSolver->FadeIn(FadeDuration);
			}
			else if (bInRange and not bNewInRange)
			{
				InSolver->FadeOut(FadeDuration);
			}

			bInRange = bNewInRange;
		}
	}

	TargetPos = mm::Vec3::Lerp(TargetPos, NewTargetPos, mm::Math::RateAlpha(0.2f, ml::TimeToFrame(InDeltaTime)));

	InSolver->SetTarget(TargetPos);
}

bool GfFieldLookIk::FindTargetPos(mm::Vec3& OutTargetPos)
{
	GfObjAcc ObjAcc(Params.ObjHandle);

	if (GfObj* Obj = ObjAcc.GetObj())
	{
		if (gmk::Util::GetInterestPosType() == gmk::InterestPosType_Camera)
		{
			if (gmk::Util::IsInterestPosExist())
			{
				OutTargetPos = gmk::Util::GetInterestPos();

				return true;
			}
		}
		else
		{
			if (GfObj* PartyLeaderObj = GfObjUtil::GetObj(GfGameManager::GetPartyLeader()))
			{
				GfMsgPcGetLookPoint GetLookPointMsg;

				if (PartyLeaderObj->ReceiveMessage(Obj, GetLookPointMsg) and GetLookPointMsg.bValid)
				{
					OutTargetPos = GetLookPointMsg.Point;

					return true;
				}
			}
		}
	}

	return false;
}

bool GfFieldLookIk::FindPos(mm::Vec3& OutPos)
{
	GfObjAcc ObjAcc(Params.ObjHandle);

	if (GfObj* Obj = ObjAcc.GetObj())
	{
		GfMsgPcGetLookPoint GetLookPointMsg;

		if (Obj->ReceiveMessage(GetLookPointMsg) and GetLookPointMsg.bValid)
		{
			OutPos = GetLookPointMsg.Point;

			return true;
		}
		else if (ObjAcc.IsValidTransform())
		{
			OutPos = ObjAcc.GetWorldTransform().Position;

			return true;
		}
	}

	return false;
}

bool GfFieldLookIk::IsInRange(const mm::Vec3& InTargetPos)
{
	mm::Vec3 Pos;

	if (not FindPos(Pos))
	{
		return false;
	}

	mm::Vec3 LookVector = InTargetPos - Pos;

	if (mm::Vec3::IsNearlyZero(LookVector))
	{
		return false;
	}

	float LookDistance = mm::Vec3::Length(LookVector);

	if (LookDistance > DistanceMax)
	{
		return false;
	}

	mm::Vec3 LookDir = LookVector / LookDistance;
	mm::Vec3 LocalLookDir = mm::Quat::InverseRotate(GfObjAcc(Params.ObjHandle).GetWorldTransformNoSync().Rotation, LookDir);

	float LookPitch = mm::Math::NormalizeRotation(mm::Math::Abs(mm::Math::ATan2(LocalLookDir.Y, mm::Vec3::LengthXZ(LocalLookDir))));

	if (LookPitch > PitchMax)
	{
		return false;
	}

	if (mm::Vec3::IsNearlyZero(LocalLookDir))
	{
		return false;
	}

	mm::Vec3 LocalLookDir2D = mm::Vec3::NormalizeXZ(LocalLookDir);
	float LookYaw = mm::Math::NormalizeRotation(mm::Math::Abs(mm::Math::ATan2(LocalLookDir2D.X, LocalLookDir2D.Z)));

	if (LookYaw > YawMax)
	{
		return false;
	}

	return true;
}
