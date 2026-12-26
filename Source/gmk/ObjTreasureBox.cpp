#include "ObjTreasureBox.h"

#include "Binary.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfBdat_RSC_TboxList.h"
#include "gf/GfDataFlags.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupGimmick.h"
#include "gf/GfObjUtil.h"
#include "gf/IGfObjListener.h"

gmk::ObjTreasureBox::ObjTreasureBox()
{
}

gmk::ObjTreasureBox::~ObjTreasureBox()
{
	gmk::ObjTreasureBox::Dispose();
}

void gmk::ObjTreasureBox::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	uint32 ResourceId = Sheet->GetUInt16Check("RSC_ID", InParams.Id);

	bRemoveAfterOpen = RSC_TboxList_TBOX_category(ResourceId);
	bDig = Sheet->GetFlagValue("flag", InParams.Id, "Digflg");
	NameRadius = Sheet->GetUInt8Check("msgVisible", InParams.Id);
	DigNameRadius = Sheet->GetUInt8Check("msgdigVisible", InParams.Id);

	uint16 PopConditionId = Sheet->GetUInt16Check("Condition", InParams.Id);
	float PopRadius = RSC_TboxList_visible_Radius(ResourceId);
	float DepopRadius = RSC_TboxList_invisible_Radius(ResourceId);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitDistCond(PopDistance, PopRadius);
	gmk::Util::InitDistCond(DepopDistance, DepopRadius);
}

void gmk::ObjTreasureBox::Dispose()
{
	DisposeGameObj(false);

	gmk::Obj::Dispose();
}

void gmk::ObjTreasureBox::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	if (not gmk::Util::IsValidDistCond(PopDistance) or not gmk::Util::IsValidDistCond(DepopDistance))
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

	if (bRemoveAfterOpen and GameObjHandle and (RemoveElapsed < RemoveDuration) and GetProgress() == gmk::TreasureBoxProgress_Open)
	{
		RemoveElapsed += InDeltaTime;

		if (RemoveElapsed >= RemoveDuration)
		{
			gmk::Util::DisposeGameObj(GameObjHandle, 1.0f);
		}
	}
}

void gmk::ObjTreasureBox::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		GameObjHandle = GfObjHandle();
	}
}

void gmk::ObjTreasureBox::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::ObjTreasureBox::ApplyDisp()
{
	gmk::Util::SetGameObjDisp(GameObjHandle, bDisp);
}

bool gmk::ObjTreasureBox::IsValidView() const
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

uint32 gmk::ObjTreasureBox::GetGameObjCount() const
{
	return 1;
}

GfObjHandle gmk::ObjTreasureBox::GetGameObjHandle(uint32 InIndex) const
{
	return GameObjHandle;
}

void gmk::ObjTreasureBox::SuccessToAccess()
{
	if (IsNeedDig())
	{
		GfDataFlags::Set(GfFlag2_TreasureBox_Start, Params.Id, gmk::TreasureBoxProgress_DigOut);
	}
	else
	{
		SetTargetable(false);

		GfDataFlags::Set(GfFlag2_TreasureBox_Start, Params.Id, gmk::TreasureBoxProgress_Open);
	}
}

void gmk::ObjTreasureBox::SetTargetable(bool bInEnable)
{
	gmk::Util::SetGameObjAccess(GameObjHandle, bInEnable);
}

void gmk::ObjTreasureBox::SetRemove(float InDuration)
{
	RemoveDuration = InDuration;
	RemoveElapsed = 0.0f;
}

void gmk::ObjTreasureBox::CreateGameObj()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeGameObj(false);

	GameObjHandle = GfObjFactory::CreateGmkTreasureBox(GetSheet(), Params.Id);

	gmk::Util::BindGameObj(GameObjHandle, this);
	gmk::Util::SetGameObjDisp(GameObjHandle, bDisp);

	gmk::TreasureBoxProgress Progress = GetProgress();
	GfObjSetupGimmick* GameObjSetup = GfObjUtil::GetSetupGimmick(GameObjHandle);

	if (Progress == gmk::TreasureBoxProgress_Open)
	{
		GameObjSetup->AsmState = "S_open_02";
	}
	else
	{
		GameObjSetup->AsmState = "S_open_00";
	}

	GameObjSetup->Position = GetPosition();
	GameObjSetup->Rotation = GetRotation();
	GameObjSetup->Scale = mm::Vec3(GetBinData().Scale / 10.0f);

	if (IsNeedDig())
	{
		GameObjSetup->Alpha = 0.0f;
	}

	GameObjSetup->bTargetInfo = Progress != gmk::TreasureBoxProgress_Open;

	SetTargetable(Progress != gmk::TreasureBoxProgress_Open);
}

void gmk::ObjTreasureBox::DisposeGameObj(bool bInFadeOut)
{
	if (not GameObjHandle)
	{
		return;
	}

	if (bInFadeOut)
	{
		gmk::Util::DisposeGameObj(GameObjHandle, 1.0f);
	}
	else
	{
		gmk::Util::DestroyGameObj(GameObjHandle);

		GameObjHandle = GfObjHandle();
	}
}

bool gmk::ObjTreasureBox::CanPopGameObj() const
{
	if (GameObjHandle)
	{
		return false;
	}

	if (bRemoveAfterOpen and GetProgress() == gmk::TreasureBoxProgress_Open)
	{
		return false;
	}

	if (not IsPopCondMatchedExceptDist())
	{
		return false;
	}

	if (not gmk::Util::CheckDistCond(PopDistance, GetPosition()))
	{
		return false;
	}

	return true;
}

bool gmk::ObjTreasureBox::CanDepopGameObj() const
{
	if (not GameObjHandle)
	{
		return false;
	}

	if (not IsPopCondMatchedExceptDist())
	{
		return true;
	}

	if (not gmk::Util::CheckDistCond(DepopDistance, GetPosition()))
	{
		return true;
	}

	return false;
}

bool gmk::ObjTreasureBox::IsPopCondMatchedExceptDist() const
{
	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	return true;
}

bool gmk::ObjTreasureBox::IsDig() const
{
	return bDig;
}

bool gmk::ObjTreasureBox::IsNeedDig() const
{
	return bDig and GetProgress() == gmk::TreasureBoxProgress_Closed;
}

bool gmk::ObjTreasureBox::IsRemoveAfterOpen() const
{
	return bRemoveAfterOpen;
}

gmk::TreasureBoxProgress gmk::ObjTreasureBox::GetProgress() const
{
	return (gmk::TreasureBoxProgress)GfDataFlags::Get(GfFlag2_TreasureBox_Start, Params.Id);
}

float gmk::ObjTreasureBox::GetNameRadius() const
{
	return NameRadius;
}

float gmk::ObjTreasureBox::GetDigNameRadius() const
{
	return DigNameRadius;
}
