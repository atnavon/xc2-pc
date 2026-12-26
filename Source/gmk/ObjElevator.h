#pragma once

#include "gmk.h"

#include "IPhantomEventListener.h"
#include "Obj.h"
#include "Phantom.h"
#include "Se.h"

#include "mm/Function.h"

MM_NAMESPACE(gmk)

enum ElevatorSwitchType : uint8
{
	ElevatorSwitchType_CallDown,
	ElevatorSwitchType_LiftDown,
	ElevatorSwitchType_CallUp,
	ElevatorSwitchType_LiftUp,
	ElevatorSwitchType_COUNT,
};

enum ElevatorSeType : uint8
{
	ElevatorSeType_Switch,
	ElevatorSeType_Shutter,
	ElevatorSeType_LiftStart,
	ElevatorSeType_LiftLoop,
	ElevatorSeType_LiftStop,
	ElevatorSeType_COUNT,
};

class ObjElevator : public gmk::Obj, public gmk::IPhantomEventListener
{
public:
	GMK_CHILD(gmk::Type_Elevator, gmk::bin::ObjElevator);
	MM_RTTI_CHILD(gmk::ObjElevator, gmk::Obj);

	ObjElevator();
	virtual ~ObjElevator() override;
	virtual void Create(const gmk::ObjParams& InParams) override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle) override;
	virtual void OnPlayerAccessed(GfObjHandle InGameObjHandle) override;
	virtual void IPhantomEventListener_OnEnter(const gmk::PhantomEnterInfo& InEnterInfo) override;
	virtual void IPhantomEventListener_OnLeave(const gmk::PhantomLeaveInfo& InLeaveInfo) override;
	void ClearGameObj();
	void ClearSe();
	void ClearRequests();
	void CreateSe(gmk::ElevatorSeType InType, const mm::Vec3& InPosition);
	void DisposeSe(gmk::ElevatorSeType InType);
	void SetTargetable(gmk::ElevatorSwitchType InSwitchType, bool bInEnable);
	void SetAllUntargetable();
	void StartLiftSe();
	void StopLiftSe();
	void IdleDown();
	void IdleUp();
	void ShutterSe(bool bInDown);
	void SeqSetupField(float InDeltaTime);
	void SeqInit(float InDeltaTime);
	void SeqIdleDown(float InDeltaTime);
	void SeqIdleUp(float InDeltaTime);
	void SeqWaitToCloseShutterDown(float InDeltaTime);
	void SeqWaitToCloseShutterUp(float InDeltaTime);
	void SeqWaitToArriveDown(float InDeltaTime);
	void SeqWaitToArriveUp(float InDeltaTime);
	gmk::Obj* GetLocator(gmk::ElevatorSwitchType InSwitchType);
	float GetCallNameRadius() const;
	float GetLiftNameRadius() const;
	bool IsMoveOk() const;
	bool IsLiftStateDown() const;
	bool IsCallSwitch(GfObjHandle InGameObjHandle) const;
	bool IsLiftSwitch(GfObjHandle InGameObjHandle) const;
	uint32 GetLiftPartId() const;
	bool GetLiftPosition(mm::Vec3& OutPosition) const;
	bool GetShutterDownPosition(mm::Vec3& OutPosition, bool bInDown) const;
	bool GetCompassPosition(mm::Vec3& OutPosition) const;

private:
	GfObjHandle LiftGameObjHandle;
	GfObjHandle SwitchGameObjHandles[gmk::ElevatorSwitchType_COUNT];
	gmk::Phantom SwitchPhantoms[gmk::ElevatorSwitchType_COUNT];
	bool bSwitchRequests[gmk::ElevatorSwitchType_COUNT];
	gmk::Se Se[gmk::ElevatorSeType_COUNT];
	gmk::GameCond LockCondition;
	uint16 LockTextId = 0;
	uint16 LiftPartId = 0;
	uint16 ShutterDownPartId = 0;
	uint16 ShutterUpPartId = 0;
	uint16 SwitchDownPartId = 0;
	uint16 SwitchUpPartId = 0;
	uint16 LiftDownMapJumpId = 0;
	uint16 LiftUpMapJumpId = 0;
	uint16 CallNameRadius = 0;
	uint16 LiftNameRadius = 0;
	uint16 SwitchSoundId = 0;
	uint16 ShutterSoundId = 0;
	uint16 LifStartSoundId = 0;
	uint16 LifStopSoundId = 0;
	uint16 LiftLoopSoundId = 0;
	uint8 LiftLoopSoundDistanceNear = 0;
	uint8 LiftLoopSoundDistanceFar = 0;
	float LiftCallSpeed = 0.0f;
	bool bReverse = false;
	mm::MemberFunction<void(gmk::ObjElevator::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
#pragma once
