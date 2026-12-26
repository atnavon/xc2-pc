#include "GfFieldSkillChallenge.h"

#include "GfComBehaviorGmk.h"
#include "GfGameUtil.h"
#include "GfMenuFieldSkill.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjUtil.h"
#include "IGfEvent.h"

#include "bdat/Sheet.h"

#include "gmk/Obj.h"
#include "gmk/Util.h"

GfFieldSkillChallenge::GfFieldSkillChallenge()
{
}

GfFieldSkillChallenge::~GfFieldSkillChallenge()
{
}

void GfFieldSkillChallenge::Start(GfObjHandle InObjHandle)
{
	End();

	ObjHandle = InObjHandle;
	UpdateFunc = &GfFieldSkillChallenge::SeqCheckSkill;
}

void GfFieldSkillChallenge::End()
{
	bEnd = false;
	bPass = false;
	ObjHandle = GfObjHandle();
	UpdateFunc = nullptr;
}

bool GfFieldSkillChallenge::Cancel()
{
	End();

	return true;
}

bool GfFieldSkillChallenge::IsEnd()
{
	return bEnd;
}

void GfFieldSkillChallenge::OnFieldSkillSuccess()
{
}

void GfFieldSkillChallenge::OnFieldSkillFail()
{
}

void GfFieldSkillChallenge::Update(float InDeltaTime)
{
	if (ObjHandle)
	{
		UpdateFunc.TryInvoke(this, InDeltaTime);
	}
}

void GfFieldSkillChallenge::SetTargetable(bool bInEnable)
{
	if (GfObj* Obj = GfObjUtil::GetObj(ObjHandle))
	{
		Obj->SetAttributeFlag(GfObjAttributeFlag_Access, bInEnable);
		Obj->SetAttributeFlag(GfObjAttributeFlag_LookAt, bInEnable);
		Obj->SetAttributeFlag(GfObjAttributeFlag_Target, bInEnable);
	}
}

void GfFieldSkillChallenge::SeqCheckSkill(float InDeltaTime)
{
	gmk::Obj* GmkObj = gmk::Util::GetBoundGameObj(ObjHandle);

	if (not GmkObj)
	{
		End();

		return;
	}

	uint32 FieldSkillSettingId = GmkObj->GetSheet()->GetUInt16Check("FSID", GmkObj->GetId());

	if (FieldSkillSettingId)
	{
		bPass = GfGameUtil::EvalFieldSkillSum(FieldSkillSettingId);
	}
	else
	{
		bPass = true;
	}

	if (bPass)
	{
		SetTargetable(false);
	}

	UpdateFunc = &GfFieldSkillChallenge::SeqWaitUIEnd;
}

void GfFieldSkillChallenge::SeqWaitUIEnd(float InDeltaTime)
{
	if (GfMenuFieldSkill::IsRunning())
	{
		return;
	}

	if (bPass)
	{
		GfObjAcc ObjAcc(ObjHandle);

		if (GfObj* Obj = ObjAcc.GetObj())
		{
			if (GfComBehaviorGmk* BehaviorComponent = Obj->GetBehaviorGmkComponent())
			{
				BehaviorComponent->DisposeMenuObj();
			}
		}

		OnFieldSkillSuccess();
	}
	else
	{
		OnFieldSkillFail();
	}

	UpdateFunc = nullptr;
	bEnd = true;
}

void GfFieldSkillChallenge::Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	if (InType == GfEventType_MapJumpStart)
	{
		End();
	}
}
