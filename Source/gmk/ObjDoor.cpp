#include "ObjDoor.h"

#include "Util.h"

#include "bdat/Sheet.h"

#include "fw/SoundManager.h"

#include "gf/GfDataFlags.h"
#include "gf/GfFieldGimmick.h"
#include "gf/GfFieldParts.h"
#include "gf/GfFieldSound.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupGimmick.h"
#include "gf/GfObjUtil.h"
#include "gf/GfQuestTaskUtil.h"
#include "gf/GfSmallComQuestGimmick.h"
#include "gf/IGfObjListener.h"

gmk::ObjDoor::ObjDoor()
{
}

gmk::ObjDoor::~ObjDoor()
{
	gmk::ObjDoor::Dispose();
}

void gmk::ObjDoor::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	Response = (gmk::DoorResponse)Sheet->GetUInt8Check("response_type", InParams.Id);
	ResponseCharaFlags = (gmk::DoorResponseCharaFlags)Sheet->GetUInt8Check("response_CHR", InParams.Id);
	NameRadius = Sheet->GetUInt16Check("nameRadius", InParams.Id);
	MapPartId = Sheet->GetUInt16Check("LODmodel", InParams.Id);
	LockTextId = Sheet->GetUInt16Check("missMSG_ID", InParams.Id);
	bOpenAnimation = Sheet->GetFlagValue("flag", InParams.Id, "open_LODanime") != 0;
	bOpenSoundMapPack = Sheet->GetFlagValue("flag", InParams.Id, "open_SE_type") != 0;
	OpenSoundId = Sheet->GetUInt16Check("open_SE", InParams.Id);
	OpenSoundDistance = Sheet->GetUInt8Check("open_SE_size", InParams.Id);
	OpenCameraName = Sheet->GetStringCheck("open_camGim_ID", InParams.Id);
	OpenCameraPartyDisp = (gmk::CameraPartyDisp)Sheet->GetUInt8Check("open_camGim_ATR", InParams.Id);
	bCloseAnimation = Sheet->GetFlagValue("flag", InParams.Id, "close_LODanime") != 0;
	bCloseSoundMapPack = Sheet->GetFlagValue("flag", InParams.Id, "close_SE_type") != 0;
	CloseSoundId = Sheet->GetUInt16Check("close_SE", InParams.Id);
	CloseSoundDistance = Sheet->GetUInt8Check("close_SE_size", InParams.Id);
	CloseCameraName = Sheet->GetStringCheck("close_camGim_ID", InParams.Id);
	CloseCameraPartyDisp = (gmk::CameraPartyDisp)Sheet->GetUInt8Check("close_camGim_ATR", InParams.Id);
	SpCloseCameraName = Sheet->GetStringCheck("sp_close_camGim_ID", InParams.Id);
	SpCloseCameraPartyDisp = (gmk::CameraPartyDisp)Sheet->GetUInt8Check("sp_close_camGim_ATR", InParams.Id);
	WaitDuration = Sheet->GetFloatCheck("door_nextwait", InParams.Id);
	bCameraLocal = Sheet->GetFlagValue("flag", InParams.Id, "gmkCamPos");

	uint16 PopConditionId = Sheet->GetUInt16Check("Condition", InParams.Id);
	uint8 PopGimmickType = Sheet->GetUInt8Check("gimmickType", InParams.Id);
	uint16 PopGimmickId = Sheet->GetUInt16Check("gimmickID", InParams.Id);
	uint8 OpenGimmickType = Sheet->GetUInt8Check("OP_gimmickType", InParams.Id);
	uint16 OpenGimmickId = Sheet->GetUInt16Check("OP_gimmickID", InParams.Id);
	uint8 SpOpenGimmickType = Sheet->GetUInt8Check("SPOP_gimmickType", InParams.Id);
	uint16 SpOpenGimmickId = Sheet->GetUInt16Check("SPOP_gimmickID", InParams.Id);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitGimmickCond(PopGimmick, PopGimmickType, PopGimmickId);
	gmk::Util::InitGimmickCond(OpenGimmick, OpenGimmickType, OpenGimmickId);
	gmk::Util::InitGimmickCond(SpOpenGimmick, SpOpenGimmickType, SpOpenGimmickId);

	bool bLoaded = false;

	if (IsLoadSaveData())
	{
		switch (GetProgress())
		{
			case gmk::DoorProgress_Boot:
			{
				Boot(true, false);
				SetProgress(gmk::DoorProgress_Boot);

				bLoaded = true;

				break;
			}
			case gmk::DoorProgress_SpBoot:
			{
				SpBoot(true, false);
				SetProgress(gmk::DoorProgress_SpBoot);

				bLoaded = true;

				break;
			}
		}
	}

	if (not bLoaded)
	{
		if (GfFieldParts::IsInitAnimReverse(MapPartId))
		{
			CloseDoor(true);
		}
		else
		{
			OpenDoor(true);
		}

		SetProgress(gmk::DoorProgress_BeforeBoot);
	}

	ApplySwitch();
}

void gmk::ObjDoor::Dispose()
{
	DisposePhantom();
	DisposeCamera();
	DisposeGameObj();
	DisposeSe();

	gmk::Obj::Dispose();
}

void gmk::ObjDoor::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	if (bPhantomSimpleEnter != bPhantomSimpleEnterNow)
	{
		if (bPhantomSimpleEnter and not bPhantomSimpleEnterNow)
		{
			if (IsAutoClose())
			{
				Shutdown(false, true);
			}
		}

		bPhantomSimpleEnter = bPhantomSimpleEnterNow;
	}

	bPhantomSimpleEnterNow = false;

	if (IsPopCondMatched())
	{
		if (not GameObjHandle)
		{
			if (IsCreateGameObj())
			{
				CreateGameObj();
			}
		}

		if (not Phantom.IsValid() and not PhantomSimple.IsValid())
		{
			if (IsCreatePhantom())
			{
				CreatePhantom();
			}
		}
	}
	else
	{
		if (GameObjHandle)
		{
			DisposeGameObj();
		}

		if (Phantom.IsValid() or PhantomSimple.IsValid())
		{
			DisposePhantom();
		}
	}

	if (Camera.IsValid())
	{
		Camera.Update(InDeltaTime);
	}

	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void gmk::ObjDoor::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		DisposeGameObj();
	}
}

void gmk::ObjDoor::OnPlayerAccessed(GfObjHandle InGameObjHandle)
{
	if (Response == gmk::DoorResponse_OneSidedSave)
	{
		if (gmk::Util::IsPlayerExist() and mm::Vec3::Dot(gmk::Util::GetPlayerPos() - GetPosition(), mm::Mat44::GetForward(mm::Mat44::YawPitchRoll(GetRotation()))) < 0.0f)
		{
			Boot(false, false);
			SetPartSwitch(true);
		}
		else
		{
			gmk::Util::ReqDrawHelpMessage(LockTextId);
		}
	}
	else
	{
		if (IsLocked())
		{
			gmk::Util::ReqDrawHelpMessage(LockTextId);
		}
		else
		{
			Boot(false, false);
		}
	}
}

void gmk::ObjDoor::IPhantomEventListener_OnEnter(const gmk::PhantomEnterInfo& InEnterInfo)
{
	if (UpdateFunc != &gmk::ObjDoor::SeqSpBoot)
	{
		PollBoot();
	}
}

void gmk::ObjDoor::IPhantomEventListener_OnLeave(const gmk::PhantomLeaveInfo& InLeaveInfo)
{
	if (IsAutoClose())
	{
		Shutdown(false, true);
	}
}

uint32 gmk::ObjDoor::GetGameObjCount() const
{
	return 1;
}

GfObjHandle gmk::ObjDoor::GetGameObjHandle(uint32 InIndex) const
{
	return GameObjHandle;
}

void gmk::ObjDoor::CreateGameObj()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeGameObj();

	GameObjHandle = GfObjFactory::CreateGmkEvent(GetSheet(), Params.Id);

	gmk::Util::BindGameObj(GameObjHandle, this);

	GfObjSetupGimmick* GameObjSetup = GfObjUtil::GetSetupGimmick(GameObjHandle);

	GameObjSetup->Position = GetPosition();
	GameObjSetup->Rotation = GetRotation();

	gmk::Util::SetGameObjAccess(GameObjHandle, not IsOpen());
}

void gmk::ObjDoor::DisposeGameObj()
{
	if (GameObjHandle)
	{
		gmk::Util::DestroyGameObj(GameObjHandle);

		GameObjHandle = GfObjHandle();
	}
}

void gmk::ObjDoor::CreatePhantom()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	if (IsAreaShape())
	{
		if (IsOpenToEnemy())
		{
			PhantomSimple.Create(this);
			PhantomSimple.SetUserData(this);
		}
		else
		{
			Phantom.Create(this, this, true);
		}
	}
}

void gmk::ObjDoor::DisposePhantom()
{
	PhantomSimple.Dispose();
	Phantom.Dispose();
}

void gmk::ObjDoor::CreateCamera(const char* InName, gmk::CameraPartyDisp InPartyDisp, bool bInGameSequence)
{
	DisposeCamera();

	if (not mm::String::IsNullOrEmpty(InName))
	{
		gmk::CameraParams CameraParams;

		CameraParams.Name = InName;
		CameraParams.PartyDisp = InPartyDisp;
		CameraParams.bGameSequence = bInGameSequence;

		if (bCameraLocal)
		{
			mm::Mat44 Matrix;

			if (GfFieldParts::FindTransform(Matrix, MapPartId))
			{
				CameraParams.Position = mm::Mat44::GetTranslation(Matrix);
				CameraParams.Rotation = mm::Math::ATan2(Matrix.F.X, Matrix.F.Z);
				CameraParams.bLocal = true;
			}
		}

		Camera.Create(CameraParams);
	}
}

void gmk::ObjDoor::DisposeCamera()
{
	Camera.Dispose();
}

void gmk::ObjDoor::CreateSe(bool bInMapPack, uint16 InSoundId, uint8 InDistance)
{
	DisposeSe();

	if (InSoundId)
	{
		gmk::SeParams SeParams;

		if (bInMapPack)
		{
			SeParams.SoundPack = GfFieldSound::GetMapPack();
		}
		else
		{
			SeParams.SoundPack = GfFieldSound::GetCommonPack();
		}

		SeParams.SoundId = InSoundId;
		SeParams.DistanceFar = InDistance;
		SeParams.DistanceNear = InDistance;
		SeParams.Position = GetPosition();

		Se.Create(SeParams);
	}
}

void gmk::ObjDoor::DisposeSe()
{
	Se.Dispose();
}

void gmk::ObjDoor::NotifyPhantomSimpleEnter()
{
	bPhantomSimpleEnterNow = true;
}

void gmk::ObjDoor::SeqBeforeBoot(float InDeltaTime)
{
	PollBoot();
}

void gmk::ObjDoor::SeqBoot(float InDeltaTime)
{
	if (WaitElapsed < WaitDuration)
	{
		WaitElapsed += InDeltaTime;
	}

	if (gmk::Util::IsValidGimmickCond(SpOpenGimmick) and gmk::Util::CheckGimmickCond(SpOpenGimmick))
	{
		SpBoot(false, false);
	}

	PollBoot();
}

void gmk::ObjDoor::SeqShutdown(float InDeltaTime)
{
	UpdateFunc = &gmk::ObjDoor::SeqBoot;
}

void gmk::ObjDoor::SeqSpBoot(float InDeltaTime)
{
	if (WaitElapsed < WaitDuration)
	{
		WaitElapsed += InDeltaTime;
	}
}

void gmk::ObjDoor::Boot(bool bInReset, bool bInGameSequence)
{
	if (GetProgress() == gmk::DoorProgress_Boot)
	{
		return;
	}

	if (bOpenAnimation)
	{
		CloseDoor(bInReset);
	}
	else
	{
		OpenDoor(bInReset);
	}

	gmk::Util::ApplyMapPartFade(MapPartId, bInReset);

	CreateCamera(OpenCameraName, OpenCameraPartyDisp, bInGameSequence);

	if (not gmk::Util::IsValidGimmickCond(SpOpenGimmick))
	{
		if (bInReset)
		{
			WaitElapsed = WaitDuration;
		}
		else
		{
			WaitElapsed = 0.0f;
		}
	}

	SetProgress(gmk::DoorProgress_Boot);
}

void gmk::ObjDoor::Shutdown(bool bInReset, bool bInGameSequence)
{
	if (GetProgress() == gmk::DoorProgress_Shutdown)
	{
		return;
	}

	if (bCloseAnimation)
	{
		CloseDoor(bInReset);
	}
	else
	{
		OpenDoor(bInReset);
	}

	CreateCamera(CloseCameraName, CloseCameraPartyDisp, bInGameSequence);
	SetProgress(gmk::DoorProgress_Shutdown);
}

void gmk::ObjDoor::SpBoot(bool bInReset, bool bInGameSequence)
{
	if (GetProgress() == gmk::DoorProgress_SpBoot)
	{
		return;
	}

	if (bOpenAnimation)
	{
		OpenDoor(bInReset);
	}
	else
	{
		CloseDoor(bInReset);
	}

	CreateCamera(SpCloseCameraName, SpCloseCameraPartyDisp, bInGameSequence);

	if (bInReset)
	{
		WaitElapsed = WaitDuration;
	}
	else
	{
		WaitElapsed = 0.0f;
	}

	SetProgress(gmk::DoorProgress_SpBoot);
}

void gmk::ObjDoor::PollBoot()
{
	if (bPhantomSimpleEnter or Phantom.IsEnter())
	{
		if (IsAutoOpen() and not IsLocked())
		{
			Boot(false, true);
		}
	}
}

void gmk::ObjDoor::OpenDoor(bool bInReset)
{
	if (not CanCreateGameObj())
	{
		return;
	}

	GfFieldParts::SetAnim(MapPartId, false, bInReset);

	if (GameObjHandle)
	{
		gmk::Util::SetGameObjAccess(GameObjHandle, false);
	}

	if (OpenSoundId)
	{
		if (not bInReset or IsSeLoop(bOpenSoundMapPack, OpenSoundId))
		{
			CreateSe(bOpenSoundMapPack, OpenSoundId, OpenSoundDistance);
		}
	}

	if (not bInReset)
	{
		float Delay = 0.0f;

		if (GfQuestTaskUtil::GetGimmickTaskEndCheck(gmk::Type_Door, Params.Id) == 1)
		{
			Delay = WaitDuration + GfFieldParts::GetPlayDuration(MapPartId);
		}

		GfSmallComQuestGimmick::Create(gmk::Type_Door, Params.Id, Delay);
	}
}

void gmk::ObjDoor::CloseDoor(bool bInReset)
{
	if (not CanCreateGameObj())
	{
		return;
	}

	GfFieldParts::SetAnim(MapPartId, true, bInReset);

	if (GameObjHandle)
	{
		gmk::Util::SetGameObjAccess(GameObjHandle, true);
	}

	if (CloseSoundId)
	{
		if (not bInReset or IsSeLoop(bCloseSoundMapPack, CloseSoundId))
		{
			CreateSe(bCloseSoundMapPack, CloseSoundId, CloseSoundDistance);
		}
	}
}

void gmk::ObjDoor::ApplySwitch()
{
	bool bOpen = false;

	switch (GetProgress())
	{
		case gmk::DoorProgress_BeforeBoot:
		case gmk::DoorProgress_Shutdown:
			bOpen = not IsLocked();
			break;
		case gmk::DoorProgress_Boot:
			bOpen = not IsSpLocked();
			break;
		case gmk::DoorProgress_SpBoot:
			bOpen = true;
			break;
	}

	SetPartSwitch(bOpen);
}

void gmk::ObjDoor::SetPartSwitch(bool bInOpen)
{
	if (not CanCreateGameObj())
	{
		return;
	}

	GfFieldParts::SetSwitch(MapPartId, bInOpen ? 1 : 2);
}

void gmk::ObjDoor::SetProgress(gmk::DoorProgress InProgress)
{
	GfDataFlags::Set(GfFlag2_Door_Start, Params.Id, InProgress);

	switch (InProgress)
	{
		case gmk::DoorProgress_BeforeBoot:
			UpdateFunc = &gmk::ObjDoor::SeqBeforeBoot;
			break;
		case gmk::DoorProgress_Boot:
			UpdateFunc = &gmk::ObjDoor::SeqBoot;
			break;
		case gmk::DoorProgress_Shutdown:
			UpdateFunc = &gmk::ObjDoor::SeqShutdown;
			break;
		case gmk::DoorProgress_SpBoot:
			UpdateFunc = &gmk::ObjDoor::SeqSpBoot;
			break;
	}

	ApplySwitch();
}

gmk::DoorProgress gmk::ObjDoor::GetProgress() const
{
	return (gmk::DoorProgress)GfDataFlags::Get(GfFlag2_Door_Start, Params.Id);
}

bool gmk::ObjDoor::IsSeLoop(bool bInMapPack, uint16 InSoundId) const
{
	fw::SoundPack* SoundPack;

	if (bInMapPack)
	{
		SoundPack = GfFieldSound::GetMapPack();
	}
	else
	{
		SoundPack = GfFieldSound::GetCommonPack();
	}

	return fw::SoundManager::Get().IsLoop(InSoundId, SoundPack);
}

bool gmk::ObjDoor::IsPopCondMatched() const
{
	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	if (gmk::Util::IsValidGimmickCond(PopGimmick) and not gmk::Util::CheckGimmickCond(PopGimmick))
	{
		return false;
	}

	return true;
}

bool gmk::ObjDoor::IsOpen() const
{
	return not GfFieldParts::IsAnimReverse(MapPartId);
}

bool gmk::ObjDoor::IsLocked() const
{
	if (Response == gmk::DoorResponse_OneSidedSave)
	{
		return true;
	}

	if (gmk::Util::IsValidGimmickCond(OpenGimmick) and not gmk::Util::CheckGimmickCond(OpenGimmick))
	{
		return true;
	}

	return false;
}

bool gmk::ObjDoor::IsSpLocked() const
{
	if (gmk::Util::IsValidGimmickCond(SpOpenGimmick) and not gmk::Util::CheckGimmickCond(SpOpenGimmick))
	{
		return true;
	}

	return false;
}

bool gmk::ObjDoor::IsFinished() const
{
	gmk::DoorProgress Progress = GetProgress();

	if (Progress == gmk::DoorProgress_BeforeBoot)
	{
		return false;
	}

	if (WaitElapsed < WaitDuration)
	{
		return false;
	}

	if (gmk::Util::IsValidGimmickCond(SpOpenGimmick))
	{
		if (Progress != gmk::DoorProgress_SpBoot)
		{
			return false;
		}
	}
	else
	{
		if (Progress != gmk::DoorProgress_Boot)
		{
			return false;
		}
	}

	return true;
}

bool gmk::ObjDoor::IsAutoOpen() const
{
	switch (Response)
	{
		case gmk::DoorResponse_AutoOpen:
		case gmk::DoorResponse_AutoOpenSave:
		case gmk::DoorResponse_AutoOpenAutoClose:
			return true;
	}

	return false;
}

bool gmk::ObjDoor::IsAutoClose() const
{
	switch (Response)
	{
		case gmk::DoorResponse_ManualOpenAutoClose:
		case gmk::DoorResponse_AutoOpenAutoClose:
			return true;
	}

	return false;
}

bool gmk::ObjDoor::IsLoadSaveData() const
{
	if (GfFieldGimmick::IsMapJumpWithSaveData())
	{
		return true;
	}

	if (not MapPartId)
	{
		return false;
	}

	switch (Response)
	{
		case gmk::DoorResponse_ManualOpenSave:
		case gmk::DoorResponse_AutoOpenSave:
		case gmk::DoorResponse_OneSidedSave:
			return true;
	}

	return false;
}

bool gmk::ObjDoor::IsCreatePhantom() const
{
	if (not MapPartId)
	{
		return false;
	}

	switch (Response)
	{
		case gmk::DoorResponse_AutoOpen:
		case gmk::DoorResponse_AutoOpenSave:
		case gmk::DoorResponse_ManualOpenAutoClose:
		case gmk::DoorResponse_AutoOpenAutoClose:
			return true;
	}

	return false;
}

bool gmk::ObjDoor::IsCreateGameObj() const
{
	if (not MapPartId)
	{
		return false;
	}

	switch (Response)
	{
		case gmk::DoorResponse_ManualOpen:
		case gmk::DoorResponse_ManualOpenSave:
		case gmk::DoorResponse_OneSidedSave:
		case gmk::DoorResponse_ManualOpenAutoClose:
			return true;
	}

	return false;
}

bool gmk::ObjDoor::IsOpenToPc() const
{
	return ResponseCharaFlags & gmk::DoorResponseCharaFlag_Pc;
}

bool gmk::ObjDoor::IsOpenToEnemy() const
{
	return ResponseCharaFlags & gmk::DoorResponseCharaFlag_Enemy;
}

float gmk::ObjDoor::GetNameRadius() const
{
	return NameRadius;
}
