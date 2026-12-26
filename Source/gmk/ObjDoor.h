#pragma once

#include "gmk.h"

#include "Camera.h"
#include "IPhantomEventListener.h"
#include "Obj.h"
#include "Phantom.h"
#include "PhantomSimple.h"
#include "Se.h"

#include "mm/Function.h"

MM_NAMESPACE(gmk)

enum DoorResponse : uint8
{
	DoorResponse_None,
	DoorResponse_ManualOpen,
	DoorResponse_ManualOpenSave,
	DoorResponse_AutoOpen,
	DoorResponse_AutoOpenSave,
	DoorResponse_OneSidedSave,
	DoorResponse_ManualOpenAutoClose,
	DoorResponse_AutoOpenAutoClose,
};

enum DoorResponseCharaFlags : uint8
{
	DoorResponseCharaFlag_None = 0x0,
	DoorResponseCharaFlag_Pc = 0x1,
	DoorResponseCharaFlag_Enemy = 0x2,
};

enum DoorProgress : uint8
{
	DoorProgress_BeforeBoot,
	DoorProgress_Boot,
	DoorProgress_Shutdown,
	DoorProgress_SpBoot,
};

class ObjDoor : public gmk::Obj, public gmk::IPhantomEventListener, public fw::ColiUserData
{
public:
	GMK_CHILD(gmk::Type_Door, gmk::bin::Obj);
	MM_RTTI_CHILD2(gmk::ObjDoor, gmk::Obj, fw::ColiUserData);

	ObjDoor();
	virtual ~ObjDoor() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle) override;
	virtual void OnPlayerAccessed(GfObjHandle InGameObjHandle) override;
	virtual void IPhantomEventListener_OnEnter(const gmk::PhantomEnterInfo& InEnterInfo) override;
	virtual void IPhantomEventListener_OnLeave(const gmk::PhantomLeaveInfo& InLeaveInfo) override;
	virtual uint32 GetGameObjCount() const override;
	virtual GfObjHandle GetGameObjHandle(uint32 InIndex) const override;
	void CreateGameObj();
	void DisposeGameObj();
	void CreatePhantom();
	void DisposePhantom();
	void CreateCamera(const char* InName, gmk::CameraPartyDisp InPartyDisp, bool bInGameSequence);
	void DisposeCamera();
	void CreateSe(bool bInMapPack, uint16 InSoundId, uint8 InDistance);
	void DisposeSe();
	void NotifyPhantomSimpleEnter();
	void SeqBeforeBoot(float InDeltaTime);
	void SeqBoot(float InDeltaTime);
	void SeqShutdown(float InDeltaTime);
	void SeqSpBoot(float InDeltaTime);
	void Boot(bool bInReset, bool bInGameSequence);
	void Shutdown(bool bInReset, bool bInGameSequence);
	void SpBoot(bool bInReset, bool bInGameSequence);
	void PollBoot();
	void OpenDoor(bool bInReset);
	void CloseDoor(bool bInReset);
	void ApplySwitch();
	void SetPartSwitch(bool bInOpen);
	void SetProgress(gmk::DoorProgress InProgress);
	gmk::DoorProgress GetProgress() const;
	bool IsSeLoop(bool bInMapPack, uint16 InSoundId) const;
	bool IsPopCondMatched() const;
	bool IsOpen() const;
	bool IsLocked() const;
	bool IsSpLocked() const;
	bool IsFinished() const;
	bool IsAutoOpen() const;
	bool IsAutoClose() const;
	bool IsLoadSaveData() const;
	bool IsCreatePhantom() const;
	bool IsCreateGameObj() const;
	bool IsOpenToPc() const;
	bool IsOpenToEnemy() const;
	float GetNameRadius() const;

private:
	GfObjHandle GameObjHandle;
	gmk::GameCond PopCondition;
	gmk::GimmickCond PopGimmick;
	gmk::GimmickCond OpenGimmick;
	gmk::GimmickCond SpOpenGimmick;
	gmk::DoorResponse Response = {};
	gmk::DoorResponseCharaFlags ResponseCharaFlags = {};
	uint16 NameRadius = 0;
	uint16 MapPartId = 0;
	uint16 LockTextId = 0;
	bool bOpenAnimation = false;
	bool bCloseAnimation = false;
	bool bOpenSoundMapPack = false;
	bool bCloseSoundMapPack = false;
	uint16 OpenSoundId = 0;
	uint16 CloseSoundId = 0;
	uint8 OpenSoundDistance = 0;
	uint8 CloseSoundDistance = 0;
	gmk::CameraPartyDisp OpenCameraPartyDisp = {};
	gmk::CameraPartyDisp CloseCameraPartyDisp = {};
	gmk::CameraPartyDisp SpCloseCameraPartyDisp = {};
	const char* OpenCameraName = nullptr;
	const char* CloseCameraName = nullptr;
	const char* SpCloseCameraName = nullptr;
	bool bCameraLocal = false;
	bool bPhantomSimpleEnterNow = false;
	bool bPhantomSimpleEnter = false;
	float WaitElapsed = 0.0f;
	float WaitDuration = 0.0f;
	gmk::Camera Camera;
	gmk::Phantom Phantom;
	gmk::PhantomSimple PhantomSimple;
	gmk::Se Se;
	mm::MemberFunction<void(gmk::ObjDoor::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
