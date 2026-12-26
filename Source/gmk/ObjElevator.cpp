#include "ObjElevator.h"

#include "Binary.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfDataUtil.h"
#include "gf/GfFieldGimmick.h"
#include "gf/GfFieldParts.h"
#include "gf/GfFieldSound.h"
#include "gf/GfGameManager.h"
#include "gf/GfGameObjManager.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupGimmick.h"
#include "gf/GfObjUtil.h"
#include "gf/GfPlayFactory.h"
#include "gf/GfSmallComQuestGimmick.h"

gmk::ObjElevator::ObjElevator()
{
}

gmk::ObjElevator::~ObjElevator()
{
	gmk::ObjElevator::Dispose();
}

void gmk::ObjElevator::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	CallNameRadius = Sheet->GetUInt16Check("callnameRadius", InParams.Id);
	LiftNameRadius = Sheet->GetUInt16Check("liftnameRadius", InParams.Id);
	LiftPartId = Sheet->GetUInt16Check("LIFTLOD", InParams.Id);
	ShutterDownPartId = Sheet->GetUInt16Check("shtALOD", InParams.Id);
	ShutterUpPartId = Sheet->GetUInt16Check("shtBLOD", InParams.Id);
	SwitchDownPartId = Sheet->GetUInt16Check("switchALOD", InParams.Id);
	SwitchUpPartId = Sheet->GetUInt16Check("switchBLOD", InParams.Id);
	SwitchSoundId = Sheet->GetUInt16Check("switchSE", InParams.Id);
	ShutterSoundId = Sheet->GetUInt16Check("shutterSE", InParams.Id);
	LifStartSoundId = Sheet->GetUInt16Check("LiftStartSE", InParams.Id);
	LifStopSoundId = Sheet->GetUInt16Check("LiftStopSE", InParams.Id);
	LiftLoopSoundId = Sheet->GetUInt16Check("LiftLoopSE", InParams.Id);
	LiftLoopSoundDistanceNear = Sheet->GetUInt8Check("LiftMinVolDist", InParams.Id);
	LiftLoopSoundDistanceFar = Sheet->GetUInt8Check("LiftMaxVolDist", InParams.Id);
	bReverse = Sheet->GetFlagValue("flag", InParams.Id, "lift_reverse") != 0;
	LiftCallSpeed = Sheet->GetFloatCheck("call_liftspeed", InParams.Id);
	LockTextId = Sheet->GetUInt16Check("missMSG_ID", InParams.Id);
	LiftDownMapJumpId = Sheet->GetUInt16Check("liftAMapJumpId", InParams.Id);
	LiftUpMapJumpId = Sheet->GetUInt16Check("liftBMapJumpId", InParams.Id);

	uint16 LockConditionId = Sheet->GetUInt16Check("Condition", InParams.Id);

	gmk::Util::InitGameCond(LockCondition, LockConditionId);

	if (CanCreateGameObj())
	{
		UpdateFunc = &gmk::ObjElevator::SeqSetupField;
	}
	else
	{
		UpdateFunc = &gmk::ObjElevator::SeqInit;
	}
}

void gmk::ObjElevator::Dispose()
{
	LiftGameObjHandle = GfObjHandle();
	UpdateFunc = nullptr;

	ClearGameObj();
	ClearSe();
	ClearRequests();

	if (GfFieldParts::IsValid() and not GfFieldGimmick::IsMapJumpWithSaveData())
	{
		if (LiftDownMapJumpId)
		{
			GfFieldParts::SetAnim(LiftPartId, true, true);
		}
		else if (LiftUpMapJumpId)
		{
			GfFieldParts::SetAnim(LiftPartId, false, true);
		}
	}

	gmk::Obj::Dispose();
}

void gmk::ObjElevator::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void gmk::ObjElevator::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		for (uint32 i = 0; i < gmk::ElevatorSwitchType_COUNT; ++i)
		{
			if (SwitchGameObjHandles[i] == InGameObjHandle)
			{
				SwitchGameObjHandles[i] = GfObjHandle();
			}
		}
	}
}

void gmk::ObjElevator::OnPlayerAccessed(GfObjHandle InGameObjHandle)
{
	if (gmk::Util::IsValidGameCond(LockCondition) and not gmk::Util::CheckGameCond(LockCondition))
	{
		gmk::Util::ReqDrawHelpMessage(LockTextId);

		return;
	}

	for (uint32 i = 0; i < gmk::ElevatorSwitchType_COUNT; ++i)
	{
		if (InGameObjHandle == SwitchGameObjHandles[i])
		{
			bSwitchRequests[i] = true;

			if (gmk::Obj* Locator = GetLocator((gmk::ElevatorSwitchType)i))
			{
				CreateSe(gmk::ElevatorSeType_Switch, Locator->GetPosition());
			}

			break;
		}
	}
}

void gmk::ObjElevator::IPhantomEventListener_OnEnter(const gmk::PhantomEnterInfo& InEnterInfo)
{
	if (gmk::Util::IsValidGameCond(LockCondition) and not gmk::Util::CheckGameCond(LockCondition))
	{
		gmk::Util::ReqDrawHelpMessage(LockTextId);

		return;
	}

	if (InEnterInfo.Phantom == &SwitchPhantoms[gmk::ElevatorSwitchType_CallDown])
	{
		bSwitchRequests[gmk::ElevatorSwitchType_CallDown] = true;
	}
	else if (InEnterInfo.Phantom == &SwitchPhantoms[gmk::ElevatorSwitchType_LiftDown])
	{
		if (LiftDownMapJumpId and UpdateFunc == &gmk::ObjElevator::SeqWaitToArriveDown)
		{
			GfSmallComQuestGimmick::Create(gmk::Type_Elevator, Params.Id);

			GfMapJumpParams MapJumpParams;

			MapJumpParams.MapJumpId = LiftDownMapJumpId;

			GfPlayFactory::CreateMapJump(MapJumpParams);
		}
		else
		{
			bSwitchRequests[gmk::ElevatorSwitchType_LiftDown] = true;
		}
	}
	else if (InEnterInfo.Phantom == &SwitchPhantoms[gmk::ElevatorSwitchType_CallUp])
	{
		bSwitchRequests[gmk::ElevatorSwitchType_CallUp] = true;
	}
	else if (InEnterInfo.Phantom == &SwitchPhantoms[gmk::ElevatorSwitchType_LiftUp])
	{
		if (LiftUpMapJumpId and UpdateFunc == &gmk::ObjElevator::SeqWaitToArriveUp)
		{
			GfSmallComQuestGimmick::Create(gmk::Type_Elevator, Params.Id);

			GfMapJumpParams MapJumpParams;

			MapJumpParams.MapJumpId = LiftUpMapJumpId;

			GfPlayFactory::CreateMapJump(MapJumpParams);
		}
		else
		{
			bSwitchRequests[gmk::ElevatorSwitchType_LiftUp] = true;
		}
	}
}

void gmk::ObjElevator::IPhantomEventListener_OnLeave(const gmk::PhantomLeaveInfo& InLeaveInfo)
{
}

void gmk::ObjElevator::ClearGameObj()
{
	for (uint32 i = 0; i < gmk::ElevatorSwitchType_COUNT; ++i)
	{
		gmk::Util::DestroyGameObj(SwitchGameObjHandles[i]);

		SwitchGameObjHandles[i] = GfObjHandle();
	}
}

void gmk::ObjElevator::ClearSe()
{
	for (uint32 i = 0; i < gmk::ElevatorSeType_COUNT; ++i)
	{
		Se[i].Dispose();
	}
}

void gmk::ObjElevator::CreateSe(gmk::ElevatorSeType InType, const mm::Vec3& InPosition)
{
	DisposeSe(InType);

	gmk::SeParams SeParams;

	SeParams.SoundPack = GfFieldSound::GetCommonPack();

	switch (InType)
	{
		case gmk::ElevatorSeType_Switch:
			SeParams.SoundId = SwitchSoundId;
			break;
		case gmk::ElevatorSeType_Shutter:
			SeParams.SoundId = ShutterSoundId;
			break;
		case gmk::ElevatorSeType_LiftStart:
			SeParams.SoundId = LifStartSoundId;
			break;
		case gmk::ElevatorSeType_LiftStop:
			SeParams.SoundId = LifStopSoundId;
			break;
		case gmk::ElevatorSeType_LiftLoop:
			SeParams.SoundId = LiftLoopSoundId;
			SeParams.DistanceNear = LiftLoopSoundDistanceNear;
			SeParams.DistanceFar = LiftLoopSoundDistanceFar;
			SeParams.GameObjHandle = LiftGameObjHandle;
			break;
	}

	SeParams.Position = InPosition;

	Se[InType].Create(SeParams);
}

void gmk::ObjElevator::DisposeSe(gmk::ElevatorSeType InType)
{
	Se[InType].Dispose();
}

void gmk::ObjElevator::ClearRequests()
{
	mm::Mem::Set(bSwitchRequests, false);
}

void gmk::ObjElevator::SetTargetable(gmk::ElevatorSwitchType InSwitchType, bool bInEnable)
{
	GfObjHandle GameObjHandle = SwitchGameObjHandles[InSwitchType];

	if (not GameObjHandle)
	{
		return;
	}

	if (CanCreateGameObj())
	{
		bool bSwitch = bInEnable;

		if (gmk::Util::IsValidGameCond(LockCondition) and not gmk::Util::CheckGameCond(LockCondition))
		{
			bSwitch = false;
		}

		if (InSwitchType == gmk::ElevatorSwitchType_CallDown)
		{
			if (SwitchDownPartId)
			{
				GfFieldParts::SetSwitch(SwitchDownPartId, bSwitch ? 1 : 2);
			}
		}
		else if (InSwitchType == gmk::ElevatorSwitchType_CallUp)
		{
			if (SwitchUpPartId)
			{
				GfFieldParts::SetSwitch(SwitchUpPartId, bSwitch ? 1 : 2);
			}
		}
	}

	gmk::Util::SetGameObjAccess(GameObjHandle, bInEnable);
}

void gmk::ObjElevator::SetAllUntargetable()
{
	for (uint32 i = 0; i < gmk::ElevatorSwitchType_COUNT; ++i)
	{
		SetTargetable((gmk::ElevatorSwitchType)i, false);
	}
}

void gmk::ObjElevator::StartLiftSe()
{
	mm::Vec3 Position;

	if (GetLiftPosition(Position))
	{
		CreateSe(gmk::ElevatorSeType_LiftStart, Position);
		CreateSe(gmk::ElevatorSeType_LiftLoop, Position);
	}
}

void gmk::ObjElevator::StopLiftSe()
{
	mm::Vec3 Position;

	if (GetLiftPosition(Position))
	{
		CreateSe(gmk::ElevatorSeType_LiftStop, Position);
	}

	DisposeSe(gmk::ElevatorSeType_LiftLoop);
}

void gmk::ObjElevator::IdleDown()
{
	SetTargetable(gmk::ElevatorSwitchType_CallDown, false);
	SetTargetable(gmk::ElevatorSwitchType_LiftDown, true);
	SetTargetable(gmk::ElevatorSwitchType_CallUp, true);
	SetTargetable(gmk::ElevatorSwitchType_LiftUp, false);
	ClearRequests();

	UpdateFunc = &gmk::ObjElevator::SeqIdleDown;
}

void gmk::ObjElevator::IdleUp()
{
	SetTargetable(gmk::ElevatorSwitchType_CallDown, true);
	SetTargetable(gmk::ElevatorSwitchType_LiftDown, false);
	SetTargetable(gmk::ElevatorSwitchType_CallUp, false);
	SetTargetable(gmk::ElevatorSwitchType_LiftUp, true);
	ClearRequests();

	UpdateFunc = &gmk::ObjElevator::SeqIdleUp;
}

void gmk::ObjElevator::ShutterSe(bool bInDown)
{
	mm::Vec3 SePosition;

	if (GetShutterDownPosition(SePosition, bInDown))
	{
		CreateSe(gmk::ElevatorSeType_Shutter, SePosition);
	}
}

void gmk::ObjElevator::SeqSetupField(float InDeltaTime)
{
	if (not GfFieldParts::IsValid())
	{
		return;
	}

	LiftGameObjHandle = GfFieldParts::FindPartObjHandle(LiftPartId);

	bool bDown = IsLiftStateDown();

	GfFieldParts::SetAnim(LiftPartId, bDown, true);
	GfFieldParts::SetPlaySpeed(LiftPartId, 1.0f);

	if (ShutterDownPartId)
	{
		GfFieldParts::SetAnim(ShutterDownPartId, not bDown, true);
	}

	if (ShutterUpPartId)
	{
		GfFieldParts::SetAnim(ShutterUpPartId, bDown, true);
	}

	UpdateFunc = &gmk::ObjElevator::SeqInit;
}

void gmk::ObjElevator::SeqInit(float InDeltaTime)
{
	if (not GetSet()->GetList(gmk::Type_ElevatorLocator)->IsValid())
	{
		return;
	}

	if (CanCreateGameObj())
	{
		for (uint32 i = 0; i < gmk::ElevatorSwitchType_COUNT; ++i)
		{
			gmk::Obj* Locator = GetLocator((gmk::ElevatorSwitchType)i);

			if (Locator->IsAreaShape())
			{
				SwitchPhantoms[i].Create(Locator, this, false);
			}
			else
			{
				GfObjHandle GameObjHandle = GfObjFactory::CreateGmkEvent(GetSheet(), Params.Id);

				gmk::Util::BindGameObj(GameObjHandle, this);

				GfObjSetupGimmick* GameObjSetup = GfObjUtil::GetSetupGimmick(GameObjHandle);

				GameObjSetup->Position = Locator->GetPosition();
				GameObjSetup->Rotation = Locator->GetRotation();

				gmk::Util::SetGameObjAccess(GameObjHandle, true);

				SwitchGameObjHandles[i] = GameObjHandle;
			}
		}
	}

	if (IsLiftStateDown())
	{
		IdleDown();
	}
	else
	{
		IdleUp();
	}
}

void gmk::ObjElevator::SeqIdleDown(float InDeltaTime)
{
	if (bSwitchRequests[gmk::ElevatorSwitchType_CallUp])
	{
		GfFieldParts::SetPlaySpeed(LiftPartId, LiftCallSpeed);
	}
	else if (bSwitchRequests[gmk::ElevatorSwitchType_LiftDown])
	{
		if (not IsMoveOk())
		{
			return;
		}
	}
	else
	{
		return;
	}

	bSwitchRequests[gmk::ElevatorSwitchType_CallUp] = false;
	bSwitchRequests[gmk::ElevatorSwitchType_LiftDown] = false;

	SetAllUntargetable();

	if (ShutterDownPartId)
	{
		GfFieldParts::SetAnim(ShutterDownPartId, true, false);

		ShutterSe(true);

		UpdateFunc = &gmk::ObjElevator::SeqWaitToCloseShutterDown;
	}
	else
	{
		GfFieldParts::SetAnim(LiftPartId, false, false);

		StartLiftSe();

		UpdateFunc = &gmk::ObjElevator::SeqWaitToArriveUp;
	}
}

void gmk::ObjElevator::SeqIdleUp(float InDeltaTime)
{
	if (bSwitchRequests[gmk::ElevatorSwitchType_CallDown])
	{
		GfFieldParts::SetPlaySpeed(LiftPartId, LiftCallSpeed);
	}
	else if (bSwitchRequests[gmk::ElevatorSwitchType_LiftUp])
	{
		if (not IsMoveOk())
		{
			return;
		}
	}
	else
	{
		return;
	}

	bSwitchRequests[gmk::ElevatorSwitchType_CallDown] = false;
	bSwitchRequests[gmk::ElevatorSwitchType_LiftUp] = false;

	SetAllUntargetable();

	if (ShutterUpPartId)
	{
		GfFieldParts::SetAnim(ShutterUpPartId, true, false);

		ShutterSe(false);

		UpdateFunc = &gmk::ObjElevator::SeqWaitToCloseShutterUp;
	}
	else
	{
		GfFieldParts::SetAnim(LiftPartId, true, false);

		StartLiftSe();

		UpdateFunc = &gmk::ObjElevator::SeqWaitToArriveDown;
	}
}

void gmk::ObjElevator::SeqWaitToCloseShutterDown(float InDeltaTime)
{
	if (not GfFieldParts::IsPlayEnd(ShutterDownPartId))
	{
		return;
	}

	GfFieldParts::SetAnim(LiftPartId, false, false);

	StartLiftSe();

	UpdateFunc = &gmk::ObjElevator::SeqWaitToArriveUp;
}

void gmk::ObjElevator::SeqWaitToCloseShutterUp(float InDeltaTime)
{
	if (not GfFieldParts::IsPlayEnd(ShutterUpPartId))
	{
		return;
	}

	GfFieldParts::SetAnim(LiftPartId, true, false);

	StartLiftSe();

	UpdateFunc = &gmk::ObjElevator::SeqWaitToArriveDown;
}

void gmk::ObjElevator::SeqWaitToArriveDown(float InDeltaTime)
{
	if (not GfFieldParts::IsPlayEnd(LiftPartId))
	{
		return;
	}

	StopLiftSe();

	GfFieldParts::SetPlaySpeed(LiftPartId, 1.0f);

	if (ShutterDownPartId)
	{
		GfFieldParts::SetAnim(ShutterDownPartId, false, false);

		ShutterSe(true);
	}

	IdleDown();

	if (not LiftDownMapJumpId)
	{
		GfSmallComQuestGimmick::Create(gmk::Type_Elevator, Params.Id);
	}
}

void gmk::ObjElevator::SeqWaitToArriveUp(float InDeltaTime)
{
	if (not GfFieldParts::IsPlayEnd(LiftPartId))
	{
		return;
	}

	StopLiftSe();

	GfFieldParts::SetPlaySpeed(LiftPartId, 1.0f);

	if (ShutterUpPartId)
	{
		GfFieldParts::SetAnim(ShutterUpPartId, false, false);

		ShutterSe(false);
	}

	IdleUp();

	if (not LiftUpMapJumpId)
	{
		GfSmallComQuestGimmick::Create(gmk::Type_Elevator, Params.Id);
	}
}

gmk::Obj* gmk::ObjElevator::GetLocator(gmk::ElevatorSwitchType InSwitchType)
{
	if (InSwitchType == gmk::ElevatorSwitchType_CallDown)
	{
		return this;
	}
	else
	{
		if (gmk::IObjList* LocatorList = GetSet()->GetList(gmk::Type_ElevatorLocator))
		{
			if (LocatorList->IsValid())
			{
				return LocatorList->GetObj(GetBinData().LocatorIndexStart + InSwitchType - 1);
			}
		}
	}

	return nullptr;
}

float gmk::ObjElevator::GetCallNameRadius() const
{
	return CallNameRadius;
}

float gmk::ObjElevator::GetLiftNameRadius() const
{
	return LiftNameRadius;
}

bool gmk::ObjElevator::IsMoveOk() const
{
	if (not IsValid())
	{
		return false;
	}

	return GfGameManager::IsElevatorMoveOk(LiftPartId);
}

bool gmk::ObjElevator::IsLiftStateDown() const
{
	bool bDown = false;

	if (GfFieldGimmick::IsMapJumpWithSaveData())
	{
		bDown = GfFieldParts::IsAnimReverse(LiftPartId);
	}
	else
	{
		bDown = not bReverse;
	}

	if (GfDataUtil::GetScenario() == GF_SCENARIO(8, 30))
	{
		if (mm::String::Equals(GetName(), "ma18a_elv_01"))
		{
			bDown = true;
		}
	}

	return bDown;
}

bool gmk::ObjElevator::IsCallSwitch(GfObjHandle InGameObjHandle) const
{
	return SwitchGameObjHandles[gmk::ElevatorSwitchType_CallDown] == InGameObjHandle or SwitchGameObjHandles[gmk::ElevatorSwitchType_CallUp] == InGameObjHandle;
}

bool gmk::ObjElevator::IsLiftSwitch(GfObjHandle InGameObjHandle) const
{
	return SwitchGameObjHandles[gmk::ElevatorSwitchType_LiftDown] == InGameObjHandle or SwitchGameObjHandles[gmk::ElevatorSwitchType_LiftUp] == InGameObjHandle;
}

uint32 gmk::ObjElevator::GetLiftPartId() const
{
	return LiftPartId;
}

bool gmk::ObjElevator::GetLiftPosition(mm::Vec3& OutPosition) const
{
	mm::Mat44 Matrix;

	if (GfFieldParts::FindTransform(Matrix, LiftPartId))
	{
		OutPosition = mm::Mat44::GetTranslation(Matrix);

		return true;
	}

	return false;
}

bool gmk::ObjElevator::GetShutterDownPosition(mm::Vec3& OutPosition, bool bInDown) const
{
	mm::Mat44 Matrix;

	if (GfFieldParts::FindTransform(Matrix, bInDown ? ShutterDownPartId : ShutterUpPartId))
	{
		OutPosition = mm::Mat44::GetTranslation(Matrix);

		return true;
	}

	return false;
}

bool gmk::ObjElevator::GetCompassPosition(mm::Vec3& OutPosition) const
{
	gmk::IObjList* LocatorList = GetSet()->GetList(gmk::Type_ElevatorLocator);
	uint32 LocatorIndex = GetBinData().LocatorIndexStart;
	gmk::Obj* LocatorObj = nullptr;

	if (LiftDownMapJumpId)
	{
		if (UpdateFunc == &gmk::ObjElevator::SeqIdleDown)
		{
			if (not LocatorList->IsValid())
			{
				return false;
			}

			LocatorObj = LocatorList->GetObj(LocatorIndex + 1);
		}
		else if (UpdateFunc == &gmk::ObjElevator::SeqIdleUp)
		{
			if (not LocatorList->IsValid())
			{
				return false;
			}

			LocatorObj = LocatorList->GetObj(LocatorIndex + 2);
		}
		else if (UpdateFunc == &gmk::ObjElevator::SeqWaitToArriveDown)
		{
			LocatorObj = LocatorList->GetObj(LocatorIndex);
		}
	}
	else if (LiftUpMapJumpId)
	{
		if (UpdateFunc == &gmk::ObjElevator::SeqIdleUp)
		{
			OutPosition = GetPosition();

			return true;
		}
		else if (UpdateFunc == &gmk::ObjElevator::SeqIdleDown)
		{
			if (not LocatorList->IsValid())
			{
				return false;
			}

			LocatorObj = LocatorList->GetObj(LocatorIndex);
		}
		else if (UpdateFunc == &gmk::ObjElevator::SeqWaitToArriveUp)
		{
			LocatorObj = LocatorList->GetObj(LocatorIndex + 2);
		}
	}
	else
	{
		LocatorObj = LocatorList->GetObj(bReverse ? LocatorIndex + 2 : LocatorIndex);
	}

	if (not LocatorObj)
	{
		return false;
	}

	OutPosition = LocatorObj->GetPosition();

	return true;
}
