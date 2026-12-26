#include "GfGamePlayerPicker.h"

#include "GfComTransform.h"
#include "GfGamePlayerFormation.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjPropertyCharacter.h"
#include "GfObjUtil.h"

#include "fw/CameraManager.h"
#include "fw/ColiQuery.h"
#include "fw/PadManager.h"
#include "fw/ReferenceFrame.h"

static constexpr float MoveSpeeds[]
{
	0.5f,
	1.0f,
	2.0f,
	5.0f,
};

void GfGamePlayerPicker::Update(const fw::UpdateInfo& InUpdateInfo)
{
	const fw::PadData& PadData = fw::PadManager::GetControlPadData();

	if (This->bActive)
	{
		if (PadData.Down.TestAny(ml::PadButton_Right, ml::PadButton_Up))
		{
			This->SpeedIndex = mm::Math::Min(This->SpeedIndex + 1, mm::CountOf(MoveSpeeds) - 1);
		}
		else if (PadData.Down.TestAny(ml::PadButton_Left, ml::PadButton_Down))
		{
			This->SpeedIndex = mm::Math::Max(This->SpeedIndex - 1, 0);
		}

		if (GfObj* Obj = GfObjUtil::GetObj(GetPlayerObjHandle()))
		{
			if (GfComTransform* TransformComponent = Obj->GetTransformComponent())
			{
				UpdateWorldDir(TransformComponent);
				MovePlayer(TransformComponent);
			}
		}
	}
}

void GfGamePlayerPicker::UpdateWorldDir(GfComTransform* InTransformComponent)
{
	fw::ReferenceFrame* Frame = InTransformComponent->GetFrame();

	if (fw::CameraManager* CameraManager = fw::CameraManager::GetPtr())
	{
		mm::Mat44 InvViewMatrix = CameraManager->GetLayer(0).GetInvViewMatrix();

		This->UpDir = mm::Vec3::UnitY;
		This->ForwardDir = mm::Vec3::ProjectOnPlane(-mm::Mat44::GetForward(InvViewMatrix), This->UpDir);

		if (mm::Vec3::IsNearlyZero(This->ForwardDir))
		{
			This->ForwardDir = mm::Vec3::ProjectOnPlane(mm::Quat::Rotate(Frame->GetWorldRotation(), mm::Vec3::UnitZ), This->UpDir);
		}

		This->ForwardDir = mm::Vec3::Normalize(This->ForwardDir);
		This->SideDir = mm::Vec3::ProjectOnPlane(mm::Mat44::GetSide(InvViewMatrix), This->UpDir);

		if (mm::Vec3::IsNearlyZero(This->SideDir))
		{
			This->SideDir = mm::Vec3::ProjectOnPlane(-mm::Quat::Rotate(Frame->GetWorldRotation(), mm::Vec3::UnitX), This->UpDir);
		}

		This->SideDir = mm::Vec3::Normalize(This->SideDir);
	}
}

void GfGamePlayerPicker::MovePlayer(GfComTransform* InTransformComponent)
{
	const fw::PadData& PadData = fw::PadManager::GetControlPadData();
	fw::ReferenceFrame* RootFrame = InTransformComponent->GetRootFrame();

	if (PadData.Down.Test(ml::PadButton_A))
	{
		fw::ColiQueryResult QueryResult;
		fw::ColiQueryParams QueryParams;

		QueryParams.Type = fw::ColiQueryType_ResultOne;
		QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;

		fw::ColiQuery::TestLine(QueryResult, RootFrame->GetWorldPosition(), RootFrame->GetWorldPosition() - (This->UpDir * 100.0f), QueryParams);

		if (QueryResult.HitCount > 0)
		{
			RootFrame->SetWorldPosition(QueryResult.Hits[0].Position + (mm::Vec3::UnitY * 0.1f));
		}
	}
	else
	{
		if (PadData.Button.Test(ml::PadButton_R1))
		{
			RootFrame->SetWorldPosition(RootFrame->GetWorldPosition() + (This->UpDir * MoveSpeeds[This->SpeedIndex]));
		}
		else if (PadData.Button.Test(ml::PadButton_L1))
		{
			RootFrame->SetWorldPosition(RootFrame->GetWorldPosition() - (This->UpDir * MoveSpeeds[This->SpeedIndex]));
		}

		RootFrame->SetWorldPosition(RootFrame->GetWorldPosition() + (This->SideDir * MoveSpeeds[This->SpeedIndex] * PadData.ALX));
		RootFrame->SetWorldPosition(RootFrame->GetWorldPosition() + (This->ForwardDir * MoveSpeeds[This->SpeedIndex] * PadData.ALY));
	}

	RootFrame->SyncLocalTransform();

	if (fw::ReferenceFrame* ChildFrame = InTransformComponent->GetChildFrame())
	{
		ChildFrame->SyncWorldTransform();
	}
}

void GfGamePlayerPicker::SetPickEnable(bool bInEnable)
{
	if (This->bActive == bInEnable)
	{
		return;
	}

	if (not IsEnableChange())
	{
		return;
	}

	This->bActive = bInEnable;

	if (GfObj* Obj = GfObjUtil::GetObj(GetPlayerObjHandle()))
	{
		GfMsgPcResetState ResetStateMsg;

		Obj->ReceiveMessage(This, ResetStateMsg);
	}
}

GfObjHandle GfGamePlayerPicker::GetPlayerObjHandle()
{
	return GfGamePlayerFormation::GetObjHandle(0);
}

bool GfGamePlayerPicker::IsEnableChange()
{
	if (not This->bActive)
	{
		if (GfObjPropertyCharacter* PropertyCharacter = GfObjUtil::GetPropertyCharacter(GetPlayerObjHandle()))
		{
			if (PropertyCharacter->bBattle)
			{
				return false;
			}
		}
	}

	return true;
}

bool GfGamePlayerPicker::IsPick()
{
	return This->bActive;
}

GfGamePlayerPicker::GfGamePlayerPicker()
{
}

GfGamePlayerPicker::~GfGamePlayerPicker()
{
}
