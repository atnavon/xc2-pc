#include "ObjMapObj.h"

#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfObjAcc.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupGimmick.h"
#include "gf/GfObjUtil.h"
#include "gf/IGfObjListener.h"

gmk::ObjMapObj::ObjMapObj()
{
}

gmk::ObjMapObj::~ObjMapObj()
{
	gmk::ObjMapObj::Dispose();
}

void gmk::ObjMapObj::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	Priority = Sheet->GetUInt8Check("Priority", InParams.Id);

	uint16 PopConditionId = Sheet->GetUInt16Check("Condition", InParams.Id);
	float PopRadius = Sheet->GetUInt16Check("Visible_XZ", InParams.Id);
	float PopHeight = Sheet->GetUInt16Check("Visible_Y", InParams.Id);
	float DepopRadius = mm::Math::Max(Sheet->GetUInt16Check("Invisible_XZ", InParams.Id), PopRadius + 1.0f);
	float DepopHeight = mm::Math::Max(Sheet->GetUInt16Check("Invisible_Y", InParams.Id), PopHeight + 1.0f);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitDistCond(PopDistance, PopRadius, PopHeight);
	gmk::Util::InitDistCond(DepopDistance, DepopRadius, DepopHeight);
}

void gmk::ObjMapObj::Dispose()
{
	DisposeGameObj(false);

	gmk::Obj::Dispose();
}

void gmk::ObjMapObj::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	if (CanPopGameObj())
	{
		CreateGameObj();
	}
	else if (CanDepopGameObj())
	{
		DisposeGameObj(true);
	}
}

void gmk::ObjMapObj::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		GameObjHandle = GfObjHandle();
	}
}

void gmk::ObjMapObj::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::ObjMapObj::ApplyDisp()
{
	gmk::Util::SetGameObjDisp(GameObjHandle, bDisp);
}

bool gmk::ObjMapObj::IsValidView() const
{
	if (GameObjHandle)
	{
		if (not GfObjUtil::IsSearchEmptyResource(GameObjHandle))
		{
			if (not gmk::Util::IsValidView(GameObjHandle))
			{
				return false;
			}
		}
	}

	return true;
}

uint32 gmk::ObjMapObj::GetGameObjCount() const
{
	return 1;
}

GfObjHandle gmk::ObjMapObj::GetGameObjHandle(uint32 InIndex) const
{
	return GameObjHandle;
}

void gmk::ObjMapObj::SetGimmickPopControl(bool bInPop)
{
	bGimmickPopControl = true;
	bGimmickPop = bInPop;
}

void gmk::ObjMapObj::SetFadeOutEffect(float InDuration, GfAttribute InAttribute)
{
	FadeOutDuration = InDuration;
	FadeOutAttribute = InAttribute;
}

void gmk::ObjMapObj::CreateGameObj()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeGameObj(false);

	GameObjHandle = GfObjFactory::CreateGmkMapObj(GetSheet(), Params.Id);

	gmk::Util::BindGameObj(GameObjHandle, this);
	gmk::Util::SetGameObjDisp(GameObjHandle, bDisp);

	GfObjSetupGimmick* GameObjSetup = GfObjUtil::GetSetupGimmick(GameObjHandle);

	GameObjSetup->Position = GetPosition();
	GameObjSetup->Rotation = GetRotation();
	GameObjSetup->Scale = mm::Vec3(GetScale().X);
}

void gmk::ObjMapObj::DisposeGameObj(bool bInFadeOut)
{
	if (not GameObjHandle)
	{
		return;
	}

	if (bInFadeOut and FadeOutDuration > 0.0f)
	{
		gmk::Util::DisposeGameObjWithAttribute(GameObjHandle, FadeOutAttribute, FadeOutDuration);
	}
	else
	{
		gmk::Util::UnbindGameObj(GameObjHandle);
		gmk::Util::DisposeGameObj(GameObjHandle, 0.0f);

		GameObjHandle = GfObjHandle();
	}
}

bool gmk::ObjMapObj::CanPopGameObj() const
{
	if (GameObjHandle)
	{
		return false;
	}

	if (not gmk::Util::CheckDistCond(PopDistance, GetPosition()))
	{
		return false;
	}

	if (bGimmickPopControl and not bGimmickPop)
	{
		return false;
	}

	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	return true;
}

bool gmk::ObjMapObj::CanDepopGameObj() const
{
	if (not GameObjHandle)
	{
		return false;
	}

	if (not gmk::Util::CheckDistCond(DepopDistance, GetPosition()))
	{
		return true;
	}

	if (bGimmickPopControl and not bGimmickPop)
	{
		return true;
	}

	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return true;
	}

	return false;
}
